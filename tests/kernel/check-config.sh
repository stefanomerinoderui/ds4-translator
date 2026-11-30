#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-only
#
# Fails if any option the config fragment asks for did not end up in the
# built kernel's .config. Kconfig drops an option whose dependencies are not
# met without a word, and the VM suites would then run on a kernel without
# the checker or driver they rely on (a debug run without lockdep passes).
#
#   check-config.sh <kernel .config> <fragment>

set -u
CONFIG=${1:?kernel .config}
FRAGMENT=${2:?config fragment}

missing=0
while IFS= read -r line; do
    case "$line" in
    CONFIG_*=*) ;;
    *) continue ;;
    esac
    key=${line%%=*}
    want=${line#*=}
    got=$(grep -E "^$key=" "$CONFIG" | cut -d= -f2-)
    # =n is met by the option being absent ("# ... is not set").
    if [ "$got" != "$want" ] && ! { [ "$want" = n ] && [ -z "$got" ]; }; then
        echo "$key: asked for $want, got ${got:-not set}" >&2
        missing=1
    fi
done <"$FRAGMENT"

if [ "$missing" -ne 0 ]; then
    echo "check-config: $FRAGMENT did not fully apply (an unmet dependency?)" >&2
fi
exit "$missing"
