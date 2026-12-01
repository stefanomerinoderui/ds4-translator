# Packages and repositories

Every tagged release (`v*`) publishes `ds4-translator`, `ds4-translator-ui` and
`ds4-translator-dkms` as package repositories on the project's GitHub Pages
site, `https://stefanomerinoderui.github.io/ds4-translator/`:

| Path                      | What                                              | Setup                                |
| :------------------------ | :------------------------------------------------ | :----------------------------------- |
| `/`                       | The README, rendered (`index.html`)               |                                      |
| `/pacman-repo/`           | pacman repository (Arch, CachyOS, Manjaro, ...)   | [arch/README.md](arch/README.md)     |
| `/apt-repo/`              | apt repository: Debian 13, Ubuntu 24.04 and 26.04 | [debian/README.md](debian/README.md) |
| `/rpm-repo/`              | dnf repository: Fedora 44 and 45                  | [rpm/README.md](rpm/README.md)       |
| `/ds4-translator.pub.asc` | The signing key, shared by all three repositories |                                      |

All packages are `x86_64` only. The packages (pacman, RPM) and repository
metadata (all three) are signed with the project's release key, fingerprint
`14B1 8F80 91C2 FC4A A6D9  5D3D 38DD 1B46 397B 1836`. The key is also in this
directory as [`ds4-translator.pub.asc`](ds4-translator.pub.asc).

**Only the latest version is available.** Each release replaces the whole
site, so the repositories hold exactly one build and you cannot downgrade from
them. **New releases can take a few minutes to show up**: GitHub Pages caches
files for a short while after a deploy.

The site layout can still change before v1.0. In particular, the pacman
repository moved from the site root to `/pacman-repo/`; see
[arch/README.md](arch/README.md#moved-repository) if your `pacman -Sy` started
failing.

## How it is built (for maintainers)

`.github/workflows/packages.yml` builds everything and assembles the site.
`release.yml` calls it with signing on when a `v*` tag is pushed, after the
tarball release succeeded, and then deploys the result (`deploy-pages`). On
pull requests that touch the packaging, `packages.yml` runs on its own,
unsigned, as a check. It can also be started by hand (`workflow_dispatch`).

1. Build, one job per target, in a container of that release:
   - `arch`: `make arch-pkg arch-repo` in `archlinux:base-devel`;
   - `deb`: `make deb-pkg` in `debian:trixie`, `ubuntu:26.04` and
     `ubuntu:24.04`. Ubuntu 24.04 builds with the `noui` profile, because its
     Qt 6.4 is older than the 6.5 the UI needs;
   - `rpm`: `make rpm-pkg` in `fedora:44` and `fedora:45`.

   No build step has access to the signing key: they run the project's own
   build scripts.
2. Sign and index, in separate steps or jobs that get the key:
   - `make arch-repo` for pacman;
   - `packaging/debian/make-repo.sh` for apt (one `dists/<suite>` per release);
   - `packaging/rpm/make-repo.sh` for dnf (one `fedora/<release>/x86_64` per release).
3. `site` merges the three trees and adds the shared files:
   - the public key;
   - the dnf `.repo` file, generated from `rpm/ds4-translator.repo.in` with the
     site's URL;
   - the README, rendered by `tools/ci/render-readme.sh`, which points its
     relative links at GitHub.
4. `install-test` installs from that site in a clean container of every
   release, following the setup instructions, with signature checks on when
   the site is signed. It then checks the installed result
   (`tools/ci/package-install-test.sh`): the service is installed but not
   enabled, the group exists, the HID-BPF object kept its BTF, DKMS knows the
   module, and the UI starts headless.

If any job fails, nothing is deployed. Since Pages replaces the whole site,
deploying a partial build would make the missing repositories disappear.

The build dependency lists live in `arch/PKGBUILD.in` (mirrored in the
workflow's `pacman -S` line), `debian/control` and `rpm/ds4-translator.spec.in`.
The workflow reads the last two directly.

### One-time GitHub Pages setup

1. **Settings → Pages → Build and deployment → Source: GitHub Actions.**
2. **Settings → Environments → `github-pages`** (created by step 1, or on the
   first deploy). Under *Deployment branches and tags*, the default only
   allows the default branch, but releases deploy from tags: add a rule of
   type **Tag** with pattern `v*`.

The site is then at `https://<owner>.github.io/<repo>/`. If the repository is
renamed or moved to another owner, update the URLs in these READMEs: Pages
addresses do not redirect. The workflow derives the URL in the published dnf
`.repo` file on its own.

### Signing

The workflow signs when the repository secret `REPO_GPG_PRIVATE_KEY` is set.
The older name `ARCH_GPG_PRIVATE_KEY` is still accepted. When neither is set,
for example on a fork, it publishes unsigned and logs a warning. Users then
need the unsigned settings described in each README.

The key is imported only in the signing steps
(`tools/ci/import-signing-key.sh`). What gets signed:

- pacman: each package (detached `.sig`) and the database (`repo-add --sign`);
- apt: each suite's `Release` file (`InRelease` and `Release.gpg`). apt checks
  the packages through the hashes in it;
- dnf: each RPM (`rpmsign`) and `repodata/repomd.xml` (detached
  `repomd.xml.asc`).

The secret should hold only the **signing subkey** of the release key, never
the primary key:

- the primary key (certify only) stays on your machine, offline; it is the
  one that can extend the expiry, add subkeys and revoke;
- the subkey (sign only) is what GitHub gets. If it leaks, you revoke that one
  subkey and publish a new one without changing the key users trusted.

Create it (the key directory used below is `.signing/`, which is git-ignored):

```bash
export GNUPGHOME=$PWD/.signing/gnupg
gpg --quick-generate-key 'Name (purpose)' ed25519 cert 5y       # primary, certify only
FPR=$(gpg --list-keys --with-colons | awk -F: '/^fpr/ {print $10; exit}')
gpg --quick-add-key "$FPR" ed25519 sign 2y                      # signing subkey
gpg --armor --export "$FPR" > packaging/ds4-translator.pub.asc  # public key
gpg --armor --export-secret-subkeys "$FPR" > .signing/ci-signing-subkey.secret.asc
```

Then add the secret, in the web UI (Settings → Secrets and variables →
Actions → New repository secret, name `REPO_GPG_PRIVATE_KEY`, value = the
contents of `ci-signing-subkey.secret.asc`) or with the GitHub CLI:

```bash
gh secret set REPO_GPG_PRIVATE_KEY < .signing/ci-signing-subkey.secret.asc
```

The subkey in the secret has no passphrase, because the workflow runs
unattended; protect the primary key's passphrase separately.

When the subkey expires, extend it (or create a new one) with the primary key,
re-export the subkeys, and replace the secret and
`packaging/ds4-translator.pub.asc`. Mention it in the release notes, since
users only pick up the new expiry if they re-import the key:

- pacman: re-run `pacman-key --add`;
- apt: re-download the key file;
- dnf: asks again on the next update.

### Previewing the site locally

Build the repositories with the `make` targets (see each README), or run
`packages.yml` by hand and download its `pages-site` artifact. Then:

```bash
python3 -m http.server -d site 8000
```

Render the README the way CI does:

```bash
docker run --rm -v "$PWD:/data" -u "$(id -u):$(id -g)" --entrypoint /bin/sh \
  pandoc/core:3.14 tools/ci/render-readme.sh site stefanomerinoderui/ds4-translator main
```
