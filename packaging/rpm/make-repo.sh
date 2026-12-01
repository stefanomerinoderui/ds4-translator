#!/bin/sh
# Turns the packages `make rpm-pkg` built (<rpm-dir>/RPMS/*/*.rpm) into a dnf
# repository in <out-dir>: the packages plus repodata/. With a GPG key
# (fingerprint or ID, in the caller's keyring), the packages are signed
# (rpmsign) and repodata/repomd.xml gets a detached repomd.xml.asc, so both
# gpgcheck and repo_gpgcheck can be on. Without one everything is unsigned.
#
# Usage: make-repo.sh <rpm-dir> <out-dir> [gpg-key]
# Needs createrepo_c, and rpmsign (rpm-sign) and gpg when signing.
set -eu

die() { echo "make-repo.sh: $*" >&2; exit 1; }

[ $# -ge 2 ] && [ $# -le 3 ] || die "usage: make-repo.sh <rpm-dir> <out-dir> [gpg-key]"
rpm_dir=$1
out=$2
key=${3:-}

command -v createrepo_c >/dev/null || die "createrepo_c not found"
if [ -n "$key" ]; then
    command -v rpmsign >/dev/null || die "rpmsign not found (install rpm-sign), needed to sign with $key"
    command -v gpg >/dev/null || die "gpg not found, needed to sign with $key"
fi
ls "$rpm_dir"/RPMS/*/*.rpm >/dev/null 2>&1 || die "no packages in $rpm_dir/RPMS -- run 'make rpm-pkg' first"

rm -rf "$out"
mkdir -p "$out"
cp -- "$rpm_dir"/RPMS/*/*.rpm "$out/"

if [ -n "$key" ]; then
    rpmsign --addsign --define "_gpg_name $key" "$out"/*.rpm
fi

createrepo_c --quiet "$out"

if [ -n "$key" ]; then
    gpg --batch --yes --local-user "$key" --armor --detach-sign \
        --output "$out/repodata/repomd.xml.asc" "$out/repodata/repomd.xml"
fi
echo "make-repo.sh: repository in $out${key:+ (signed)}"
