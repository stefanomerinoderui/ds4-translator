# Installing ds4-translator from the dnf repository

Every tagged release publishes `ds4-translator`, `ds4-translator-ui` and
`ds4-translator-dkms` as a dnf repository for Fedora 44 and 45 (`x86_64`). The
packages and the repository metadata are signed with the project's release key
(fingerprint `14B1 8F80 91C2 FC4A A6D9  5D3D 38DD 1B46 397B 1836`); see
[`../README.md`](../README.md) for the other repositories and how it is all
built.

## Add the repository

```bash
sudo dnf config-manager addrepo \
  --from-repofile=https://stefanomerinoderui.github.io/ds4-translator/rpm-repo/ds4-translator.repo
```

The repository picks your Fedora release on its own (`$releasever`). The first
install asks you to import the signing key: check that the fingerprint dnf
shows matches the one above.

**If a release was published unsigned** (a fork without the signing secret,
see [`../README.md`](../README.md#signing)), set `gpgcheck=0` and
`repo_gpgcheck=0` in `/etc/yum.repos.d/ds4-translator.repo`.

## Install

```bash
sudo dnf install ds4-translator
sudo dnf install ds4-translator-ui     # optional: Qt settings window and tray applet
sudo dnf install ds4-translator-dkms   # optional: kernel module for the "driver" hide method
sudo systemctl enable --now ds4-translator.service
```

The packages never enable the service on their own, so the last command is
needed once. After that, `sudo dnf upgrade` upgrades it with the rest of the
system, and an upgrade restarts a running daemon.

Changing settings needs the `ds4-translator` group, which the package creates:

```bash
sudo usermod -aG ds4-translator "$USER"   # then log in again
```

Check that it works:

```bash
ds4-ctl status
```

## Remove

```bash
sudo dnf remove ds4-translator-ui ds4-translator-dkms ds4-translator
sudo rm /etc/yum.repos.d/ds4-translator.repo   # if you no longer want the repository
```

Removing `ds4-translator` stops and disables the service.

## Notes

- **Only the latest version is available**, and new releases can take a few
  minutes to show up (see [`../README.md`](../README.md)).
- **`ds4-translator-dkms`** builds the module for every installed kernel that
  has headers (`kernel-devel`, which it recommends). With Secure Boot on, the
  module must be signed with a key the firmware trusts; see
  [`kernel/README.md`](../../kernel/README.md#secure-boot).
- **`ds4-translator-ui` is built against the Qt of its Fedora release**, and
  uses Qt's private API (generated QML code does), so it requires that exact Qt
  version. If Fedora updates Qt between ds4-translator releases, dnf holds the
  UI back until the next release is built.
- **The HID-BPF transport** (the `unbind` hide method over Bluetooth) needs
  `udev-hid-bpf`, which the package recommends.
- **The 32-bit spoof shim** is optional. Install `glibc.i686` if you play
  32-bit games that need it. On Fedora the shims are
  `/usr/lib64/libudev-sony-spoof.so` and `/usr/lib/libudev-sony-spoof32.so`.

## How it is built (for maintainers)

The `rpm` job of `.github/workflows/packages.yml` builds this repository, once
per Fedora release in a container of it (overview in
[`../README.md`](../README.md)):

1. `dnf builddep` installs the `BuildRequires` of `ds4-translator.spec.in`.
   Then `make rpm-pkg` builds the packages with `rpmbuild` from a snapshot of
   the tree. The spec reuses the Makefile's `stage-*` targets, like the Arch
   PKGBUILD.
2. In a separate step that has the key, `make-repo.sh`:
   - signs the RPMs;
   - runs `createrepo_c`;
   - signs `repodata/repomd.xml`.

   The result goes to `rpm-repo/fedora/<release>/x86_64/` on the site.
   `ds4-translator.repo.in` becomes `rpm-repo/ds4-translator.repo`, with the site's
   URL filled in.

Build locally on Fedora:

```bash
sudo dnf install rpm-build createrepo_c 'dnf5-command(builddep)'
sed -e 's/@PKGVER@/0/g' -e 's/@DATE@/Thu Jan 01 1970/' \
  packaging/rpm/ds4-translator.spec.in > /tmp/builddep.spec
sudo dnf builddep /tmp/builddep.spec
make rpm-pkg            # packages in build/rpm/RPMS/
make rpm-repo           # dnf repository in build/rpm/repo (REPO_SIGN_KEY=<key> to sign)
```
