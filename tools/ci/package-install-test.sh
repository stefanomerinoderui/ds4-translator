#!/bin/sh
# Installs ds4-translator from an assembled Pages site (the `pages-site`
# artifact of packages.yml) the way the packaging READMEs tell users to, then
# checks the installed result. Runs as root in a clean container of the
# target release; the site is read through file:// URLs instead of HTTP.
#
# Usage: package-install-test.sh <arch|deb|rpm> <site-dir> <pages-url>
#   <pages-url>: the site's public URL, which the published .repo file uses and
#   which is pointed at <site-dir> here.
#
# Signature checks are on whenever the site is signed (InRelease,
# repomd.xml.asc, ds4-translator.db.sig present), against the public key at
# the site root.
set -eu

die() { echo "package-install-test.sh: $*" >&2; exit 1; }

[ $# -eq 3 ] || die "usage: package-install-test.sh <arch|deb|rpm> <site-dir> <pages-url>"
kind=$1
site=$(cd "$2" && pwd)
pages_url=${3%/}
key="$site/ds4-translator.pub.asc"
[ -f "$key" ] || die "$key not found"

install_deb() {
    # shellcheck disable=SC1091 # os-release exists only on the target system
    suite=$(. /etc/os-release && echo "$VERSION_CODENAME")
    [ -d "$site/apt-repo/dists/$suite" ] || die "no apt suite $suite in the site"
    if [ -f "$site/apt-repo/dists/$suite/InRelease" ]; then
        mkdir -p /etc/apt/keyrings
        cp "$key" /etc/apt/keyrings/ds4-translator.asc
        trust="Signed-By: /etc/apt/keyrings/ds4-translator.asc"
    else
        echo "::warning::apt suite $suite is unsigned; testing with Trusted: yes"
        trust="Trusted: yes"
    fi
    cat > /etc/apt/sources.list.d/ds4-translator.sources <<EOF
Types: deb
URIs: file://$site/apt-repo
Suites: $suite
Components: main
$trust
EOF
    export DEBIAN_FRONTEND=noninteractive
    apt-get update
    pkgs="ds4-translator ds4-translator-dkms"
    # Ubuntu 24.04 has no UI package (Qt older than 6.5). `apt-cache show`
    # can't tell: it also succeeds for a name another package only refers to.
    if [ -n "$(apt-cache madison ds4-translator-ui)" ]; then
        pkgs="$pkgs ds4-translator-ui"
    fi
    # shellcheck disable=SC2086 # word splitting of the package list is intended
    apt-get install -y $pkgs
}

install_rpm() {
    repo_file="$site/rpm-repo/ds4-translator.repo"
    [ -f "$repo_file" ] || die "$repo_file not found"
    sed "s|$pages_url|file://$site|g" "$repo_file" > /etc/yum.repos.d/ds4-translator.repo
    release=$(rpm -E %fedora)
    if [ ! -f "$site/rpm-repo/fedora/$release/x86_64/repodata/repomd.xml.asc" ]; then
        echo "::warning::dnf repository for Fedora $release is unsigned; testing with gpgcheck=0"
        sed -i -e 's/^gpgcheck=1/gpgcheck=0/' -e 's/^repo_gpgcheck=1/repo_gpgcheck=0/' \
            /etc/yum.repos.d/ds4-translator.repo
    fi
    dnf install -y ds4-translator ds4-translator-ui ds4-translator-dkms
}

install_arch() {
    if [ -f "$site/pacman-repo/ds4-translator.db.sig" ]; then
        pacman-key --init
        pacman-key --add "$key"
        fpr=$(gpg --with-colons --show-keys "$key" | awk -F: '/^fpr/ {print $10; exit}')
        pacman-key --lsign-key "$fpr"
        siglevel=Required
    else
        echo "::warning::pacman repository is unsigned; testing with SigLevel = Optional"
        siglevel=Optional
    fi
    printf '\n[ds4-translator]\nSigLevel = %s\nServer = file://%s/pacman-repo\n' "$siglevel" "$site" >> /etc/pacman.conf
    pacman -Syu --noconfirm ds4-translator ds4-translator-ui ds4-translator-dkms
}

case $kind in
    deb) install_deb ;;
    rpm) install_rpm ;;
    arch) install_arch ;;
    *) die "unknown kind '$kind'" ;;
esac

echo "--- checks"
ds4-ctl version

[ -f /usr/lib/systemd/system/ds4-translator.service ] || die "service unit not installed"
# Never enabled by the package (is-enabled exits non-zero for "disabled").
state=$(systemctl is-enabled ds4-translator.service 2>/dev/null || true)
[ "$state" = disabled ] || die "ds4-translator.service is '$state', expected 'disabled'"

getent group ds4-translator >/dev/null || die "the ds4-translator group was not created"

# libbpf needs the BTF sections at load time; a stripping step must not lose them.
LC_ALL=C grep -aq '\.BTF\.ext' /usr/lib/ds4-translator/hid-bpf-transport.bpf.o ||
    die "hid-bpf-transport.bpf.o has no BTF (stripped?)"

ls /usr/src/ds4-translator-*/dkms.conf >/dev/null 2>&1 || die "the DKMS source tree is missing"
# The deb and rpm scripts register the module with DKMS themselves. Arch's DKMS
# hook only does it per installed kernel, and a container has none.
if [ "$kind" != arch ]; then
    dkms status 2>/dev/null | grep -q '^ds4-translator/' || die "dkms does not know the module"
fi

if command -v ds4-translator-ui >/dev/null; then
    # Headless start: a missing QML module or plugin shows up on stderr within
    # a second; a healthy UI keeps running until the timeout ends it (124).
    rc=0
    QT_QPA_PLATFORM=offscreen timeout 5 ds4-translator-ui 2>/tmp/ui.err || rc=$?
    cat /tmp/ui.err
    if grep -Eiq 'is not installed|module .* not found|failed to load|cannot load library' /tmp/ui.err; then
        die "ds4-translator-ui is missing a runtime dependency"
    fi
    [ "$rc" -eq 124 ] || [ "$rc" -eq 0 ] || die "ds4-translator-ui exited with $rc"
fi

echo "package-install-test.sh: $kind OK"
