#!/bin/sh
# Installs the pinned upstream static bpftool into <dest-dir> (default
# /usr/local/bin). Used by CI wherever the distribution's bpftool doesn't work:
# Ubuntu's is a wrapper that refuses to run unless it matches `uname -r`
# exactly, which a runner or container never does, and Ubuntu 24.04 has no
# standalone package. The static binary only needs /sys/kernel/btf/vmlinux.
#
# Usage: install-bpftool.sh [dest-dir]   (needs curl, tar, sha256sum; run as
# a user that can write to dest-dir)
set -eu

version=v7.7.0
# Digest of the $version amd64 release asset: a changed or tampered download
# fails here instead of being installed.
sha256=09150596f09356b0ff632dd7f9856e0ea86bf96b269e9bc94278d9a9432a268c
dest=${1:-/usr/local/bin}

tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

curl -fsSL -o "$tmp/bpftool.tar.gz" \
    "https://github.com/libbpf/bpftool/releases/download/$version/bpftool-$version-amd64.tar.gz"
echo "$sha256  $tmp/bpftool.tar.gz" | sha256sum -c -
tar -xzf "$tmp/bpftool.tar.gz" -C "$tmp" bpftool
install -D -m 755 "$tmp/bpftool" "$dest/bpftool"
"$dest/bpftool" version
