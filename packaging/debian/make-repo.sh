#!/bin/sh
# Turns <repo-dir>/pool/<suite>/*.deb into an apt repository:
#   <repo-dir>/dists/<suite>/{Release,InRelease,Release.gpg}
#   <repo-dir>/dists/<suite>/main/binary-amd64/Packages{,.gz}
# one suite per directory under pool/. With a GPG key (fingerprint or ID, in
# the caller's keyring), Release is signed; without one the repository is
# unsigned and apt needs [trusted=yes] for it.
#
# Usage: make-repo.sh <repo-dir> [gpg-key]
# Needs apt-ftparchive (apt-utils), and gpg when signing.
set -eu

die() { echo "make-repo.sh: $*" >&2; exit 1; }

[ $# -ge 1 ] && [ $# -le 2 ] || die "usage: make-repo.sh <repo-dir> [gpg-key]"
repo=$1
key=${2:-}

command -v apt-ftparchive >/dev/null || die "apt-ftparchive not found (install apt-utils)"
[ -z "$key" ] || command -v gpg >/dev/null || die "gpg not found, needed to sign with $key"
[ -d "$repo/pool" ] || die "$repo/pool not found -- run 'make deb-pkg' first"

cd "$repo"
found=
for suite_dir in pool/*/; do
    [ -d "$suite_dir" ] || continue
    suite=$(basename "$suite_dir")
    ls "$suite_dir"*.deb >/dev/null 2>&1 || die "no packages in $suite_dir"
    found=1

    dist=dists/$suite
    rm -rf "$dist"
    mkdir -p "$dist/main/binary-amd64"
    # Paths in Packages are relative to the repository root, which is what
    # apt prefixes with the URI.
    apt-ftparchive packages "pool/$suite" > "$dist/main/binary-amd64/Packages"
    gzip -9 -n -k "$dist/main/binary-amd64/Packages"

    # Written outside dists/ first: apt-ftparchive release hashes every file
    # in the directory, and must not see a half-written Release of its own.
    apt-ftparchive \
        -o APT::FTPArchive::Release::Origin=ds4-translator \
        -o APT::FTPArchive::Release::Label=ds4-translator \
        -o "APT::FTPArchive::Release::Suite=$suite" \
        -o "APT::FTPArchive::Release::Codename=$suite" \
        -o APT::FTPArchive::Release::Architectures=amd64 \
        -o APT::FTPArchive::Release::Components=main \
        -o "APT::FTPArchive::Release::Description=ds4-translator packages for $suite" \
        release "$dist" > Release.tmp
    mv Release.tmp "$dist/Release"

    if [ -n "$key" ]; then
        gpg --batch --yes --local-user "$key" --clearsign \
            --output "$dist/InRelease" "$dist/Release"
        gpg --batch --yes --local-user "$key" --armor --detach-sign \
            --output "$dist/Release.gpg" "$dist/Release"
    fi
    echo "make-repo.sh: suite $suite done${key:+ (signed)}"
done
[ -n "$found" ] || die "no suites under $repo/pool"
