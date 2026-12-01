#!/bin/sh
# Imports the release signing subkey from $REPO_GPG_PRIVATE_KEY into the
# calling user's GnuPG keyring and prints the key's fingerprint, for the
# repository build scripts' signing argument. See packaging/README.md
# ("Signing") for what the secret must hold.
set -eu

[ -n "${REPO_GPG_PRIVATE_KEY:-}" ] || { echo "import-signing-key.sh: REPO_GPG_PRIVATE_KEY is empty" >&2; exit 1; }

printf '%s\n' "$REPO_GPG_PRIVATE_KEY" | gpg --batch --quiet --import
fpr=$(gpg --list-secret-keys --with-colons | awk -F: '/^fpr/ {print $10; exit}')
[ -n "$fpr" ] || { echo "import-signing-key.sh: REPO_GPG_PRIVATE_KEY did not import a key" >&2; exit 1; }
echo "$fpr"
