# Installing ds4-translator from the pacman repository

Every tagged release publishes `ds4-translator`, `ds4-translator-ui` and `ds4-translator-dkms` as a
pacman repository, so on Arch Linux (and derivatives such as CachyOS or
Manjaro) you can install and update them with pacman instead of building from
source. The Debian/Ubuntu and Fedora repositories are described in
[`../README.md`](../README.md).

The packages are `x86_64` only. The packages and the repository database are signed with the project's release key (fingerprint `14B1 8F80 91C2 FC4A A6D9  5D3D 38DD 1B46 397B 1836`).

## Add the repository

1. Import the signing key and trust it for this machine. Check that the
   fingerprint pacman prints matches the one above before signing it:

   ```bash
   curl -fsSL https://stefanomerinoderui.github.io/ds4-translator/ds4-translator.pub.asc \
     | sudo pacman-key --add -
   sudo pacman-key --finger 14B18F8091C2FC4AA6D95D3D38DD1B46397B1836
   sudo pacman-key --lsign-key 14B18F8091C2FC4AA6D95D3D38DD1B46397B1836
   ```

2. Append this to `/etc/pacman.conf`, below the official repositories (so a
   same-named package there would win):

   ```ini
   [ds4-translator]
   SigLevel = Required
   Server = https://stefanomerinoderui.github.io/ds4-translator/pacman-repo
   ```

3. Sync:

   ```bash
   sudo pacman -Sy
   ```

The same key is also in the repository as
[`ds4-translator.pub.asc`](../ds4-translator.pub.asc).

**If a release was published unsigned** (a fork without the signing secret,
see [`../README.md`](../README.md#signing)), use `SigLevel = Optional` instead
of `Required` and skip step 1.

### Moved repository

Releases before the apt and dnf repositories were added served this
repository from the site root, `https://stefanomerinoderui.github.io/ds4-translator`.
It now lives under `/pacman-repo`. If `pacman -Sy` fails with a 404 for
`ds4-translator.db`, change the `Server =` line in `/etc/pacman.conf` to the
one above. The key did not change.

## Install

```bash
sudo pacman -S ds4-translator
sudo pacman -S ds4-translator-ui     # optional: Qt settings window and tray applet
sudo pacman -S ds4-translator-dkms   # optional: kernel module for the "driver" hide method (needs your kernel's headers)
sudo systemctl enable --now ds4-translator.service
```

Packages never enable the service on their own, so the last command is
needed once. After that, `sudo pacman -Syu` upgrades it with the rest of the
system, and an upgrade restarts a running daemon.

Check that it works:

```bash
ds4-ctl status
```

## Remove

```bash
sudo pacman -Rns ds4-translator-ui ds4-translator
```

Then delete the `[ds4-translator]` section from `/etc/pacman.conf` if you no
longer want the repository. Removing the package stops and disables the
service.

## Notes

- **Only the latest version is available.** The repository holds one build at
  a time and is replaced by each release, so you cannot downgrade from it. To
  pin an older version, use the copy pacman keeps in `/var/cache/pacman/pkg/`
  (`sudo pacman -U <file>`) or build that tag yourself (`make arch-pkg`).
- **New releases can take a few minutes to show up.** GitHub Pages caches
  files for a short while after a deploy, so `pacman -Sy` right after a release
  may still see the old database.
- **The 32-bit spoof shim** is optional. Install `lib32-glibc` if you play
  32-bit games that need it.

## How it is built (for maintainers)

The `arch` job in `.github/workflows/packages.yml` builds this repository;
[`../README.md`](../README.md) describes the whole pipeline, the one-time
GitHub Pages setup and signing. For this repository:

1. It starts an `archlinux:base-devel` container, enables `[multilib]`, and
   installs the build dependencies.
2. It runs `make arch-pkg arch-repo` as an unprivileged user:
   - `arch-pkg` builds all three packages with `makepkg` from `packaging/arch/PKGBUILD.in`
     (`ds4-translator-dkms` only ships sources, which DKMS compiles on the user's machine);
   - `arch-repo` runs `repo-add` to create the `ds4-translator` database.
   With the signing key, it signs each package and passes the fingerprint as
   `ARCH_SIGN_KEY`, so `repo-add --sign` signs the database too.
3. The packages, the database and their signatures go to `/pacman-repo/` on the
   site, with this directory's `index.html`.

pacman asks for `ds4-translator.db` and `ds4-translator.files`, so those are
published as plain copies: static hosting cannot serve the symlinks that
`repo-add` normally leaves behind.

The dependency list in the workflow mirrors `makedepends` and `depends` in
`packaging/arch/PKGBUILD.in`. Update both together.

Build the same repository locally (as a regular user, on an Arch-based
system):

```bash
make arch-pkg arch-repo
ls build/arch/        # packages, ds4-translator.db, ds4-translator.files
```

To test it before publishing, serve that directory and point a repository
section at it:

```bash
python3 -m http.server -d build/arch 8000
# in /etc/pacman.conf:  Server = http://localhost:8000
```
