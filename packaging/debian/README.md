# Installing ds4-translator from the apt repository

Every tagged release publishes `ds4-translator`, `ds4-translator-ui` and
`ds4-translator-dkms` as an apt repository for:

| Release      | Suite      | Packages                                    |
| :----------- | :--------- | :------------------------------------------ |
| Debian 13    | `trixie`   | all three                                   |
| Ubuntu 26.04 | `resolute` | all three                                   |
| Ubuntu 24.04 | `noble`    | no `ds4-translator-ui`: its Qt 6.4 is older than the 6.5 the UI needs |

Derivatives (Linux Mint, Pop!_OS, ...) can use the suite of the release they
are based on. The packages are `amd64` only. The repository is signed with the
project's release key (fingerprint
`14B1 8F80 91C2 FC4A A6D9  5D3D 38DD 1B46 397B 1836`); see
[`../README.md`](../README.md) for the other repositories and how it is all
built.

## Add the repository

1. Download the signing key, and check that the fingerprint `gpg` prints
   matches the one above:

   ```bash
   sudo mkdir -p /etc/apt/keyrings
   curl -fsSL https://stefanomerinoderui.github.io/ds4-translator/ds4-translator.pub.asc \
     | sudo tee /etc/apt/keyrings/ds4-translator.asc >/dev/null
   gpg --show-keys /etc/apt/keyrings/ds4-translator.asc
   ```

2. Add the repository for your release. The suite is your release's codename,
   which the command fills in:

   ```bash
   sudo tee /etc/apt/sources.list.d/ds4-translator.sources >/dev/null <<EOF
   Types: deb
   URIs: https://stefanomerinoderui.github.io/ds4-translator/apt-repo
   Suites: $(. /etc/os-release && echo "$VERSION_CODENAME")
   Components: main
   Signed-By: /etc/apt/keyrings/ds4-translator.asc
   EOF
   sudo apt update
   ```

   The key only applies to this repository (`Signed-By`), not to the rest of
   the system.

**If a release was published unsigned** (a fork without the signing secret,
see [`../README.md`](../README.md#signing)), replace the `Signed-By:` line with
`Trusted: yes` and skip step 1.

## Install

```bash
sudo apt install ds4-translator
sudo apt install ds4-translator-ui     # optional: Qt settings window and tray applet (not on Ubuntu 24.04)
sudo apt install ds4-translator-dkms   # optional: kernel module for the "driver" hide method
sudo systemctl enable --now ds4-translator.service
```

The packages never enable the service on their own, so the last command is
needed once. After that, `sudo apt upgrade` upgrades it with the rest of the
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
sudo apt remove ds4-translator-ui ds4-translator-dkms ds4-translator
```

Removing `ds4-translator` stops and disables the service. Then delete
`/etc/apt/sources.list.d/ds4-translator.sources` and
`/etc/apt/keyrings/ds4-translator.asc` if you no longer want the repository.

## Notes

- **Only the latest version is available**, and new releases can take a few
  minutes to show up (see [`../README.md`](../README.md)).
- **`ds4-translator-dkms`** builds the module for every installed kernel that
  has headers, and pulls in the headers for the default kernel
  (`linux-headers-amd64` on Debian, `linux-headers-generic` on Ubuntu). With
  Secure Boot on, DKMS signs the module with a machine owner key (MOK) that you
  enroll once at the next boot; see
  [`kernel/README.md`](../../kernel/README.md#secure-boot).
- **The HID-BPF transport** (the `unbind` hide method over Bluetooth) needs
  `udev-hid-bpf`, which the package recommends. Ubuntu 26.04 has it; on Debian
  13 and Ubuntu 24.04 it isn't packaged, so that one transport isn't available
  there.
- **The 32-bit spoof shim** is optional. Install `libc6-i386` if you play
  32-bit games that need it.

## How it is built (for maintainers)

The `deb` and `deb-repo` jobs of `.github/workflows/packages.yml` build this
repository (overview in [`../README.md`](../README.md)):

1. For each release, in a container of it, `apt-get build-dep` installs the
   build dependencies listed in `control`. Then `make deb-pkg` builds the
   packages from a snapshot of the tree, with this directory as `debian/`.
   `rules` reuses the Makefile's `stage-*` targets, like the Arch PKGBUILD.
   The version is the tag plus a per-release suffix, e.g. `0.7.0-1~debian13`,
   so every release has its own file names in the pool.
2. `make-repo.sh` writes `dists/<suite>/` for every release: the `Packages`
   index and a `Release` file, signed as `InRelease` and `Release.gpg`.

Packaging choices that differ from Debian's defaults, to match the Arch
package:

- the service is not enabled or started on install;
- upgrades restart it only if it was running;
- removal stops and disables it (`ds4-translator.prerm`).

There are no `-dbgsym` packages; the 32-bit shim's libc dependency is left
out.

Build locally on a Debian or Ubuntu system (any user):

```bash
mkdir -p /tmp/deps/debian
cp packaging/debian/control /tmp/deps/debian/
sed -e 's/@VERSION@/0-1/' -e 's/@SUITE@/unstable/' -e "s/@DATE@/$(date -R)/" \
  packaging/debian/changelog.in > /tmp/deps/debian/changelog
sudo apt-get build-dep /tmp/deps          # add -P noui on Ubuntu 24.04
make deb-pkg                              # DEB_BUILD_PROFILES=noui make deb-pkg on Ubuntu 24.04
make deb-repo                             # apt repository in build/deb (REPO_SIGN_KEY=<key> to sign)
```

`bpftool` isn't in the build dependencies, because Ubuntu 24.04 has no usable
package for it. Install it from your distribution where it works, or with
`sudo tools/ci/install-bpftool.sh`, as CI does.
