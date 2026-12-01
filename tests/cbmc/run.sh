#!/usr/bin/env bash
# Runs the CBMC proofs of kernel/ds4t-translate.c named on the command line
# (proof_<name>.c in this directory), e.g. `run.sh crc32 parse_input_safe`.
#
# Each proof gets two CBMC passes:
#   1. the properties: memory safety and arithmetic checks on every path, plus
#      the proof's own asserts; unwinding assertions make sure the loop bound
#      really covers every iteration, so a pass is a proof up to the input
#      bounds the proof states;
#   2. coverage: every DS4T_COVER() goal in the proof must be reachable,
#      so a proof cannot pass because its assumptions ruled out the cases it
#      is meant to check.
#
# A proof file configures its run with header lines:
#   // cbmc-unwind: N         loop unwinding bound (required)
#   // cbmc-stub: function    replace the function's body with one returning any value
#
# Logs go to $CBMC_OUT (default build/tests/cbmc), one per proof and pass.
set -euo pipefail

here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../.." && pwd)
out=${CBMC_OUT:-$root/build/tests/cbmc}
source_file=$root/kernel/ds4t-translate.c

# Only the checks that mean something for this code: unsigned wrap-around is
# intended (the CRC), and u8 narrowing is everywhere by design.
checks=(--bounds-check --pointer-check --pointer-overflow-check
        --signed-overflow-check --undefined-shift-check --div-by-zero-check)

if [ "$#" -eq 0 ]; then
    echo "usage: $0 proof-name..." >&2
    exit 2
fi
for tool in goto-cc goto-instrument cbmc; do
    command -v "$tool" >/dev/null || { echo "cbmc: $tool not found" >&2; exit 1; }
done
mkdir -p "$out"

# Value of a "// cbmc-<key>: value" header line, one per line.
directive() {
    sed -n "s|^// cbmc-$2: *||p" "$1"
}

# Compiles proof $1 into goto binary $2, with any extra goto-cc flags after,
# and applies the proof's stubs.
build_goto() {
    local proof=$1 goto=$2 name stub
    shift 2
    name=$(basename "$proof" .c)
    # -std=gnu11: GCC 15 preprocesses as C23 by default, where bool is a
    # keyword older CBMC front ends do not know.
    goto-cc -std=gnu11 "$@" --function "$name" -I "$root/kernel" -I "$here" \
        -o "$goto" "$proof" "$source_file"
    while read -r stub; do
        [ -n "$stub" ] || continue
        # A generated body rather than none: CBMC 6 reports any call to a
        # function without a body as a failed property.
        goto-instrument --remove-function-body "$stub" "$goto" "$goto" >/dev/null
        goto-instrument --generate-function-body "^$stub\$" \
            --generate-function-body-options nondet-return "$goto" "$goto" >/dev/null
    done < <(directive "$proof" stub)
}

run_proof() {
    local name=$1
    local proof=$here/proof_$name.c
    local unwind start

    [ -f "$proof" ] || { echo "cbmc: no proof $proof" >&2; return 1; }
    unwind=$(directive "$proof" unwind)
    [ -n "$unwind" ] || { echo "cbmc: $proof has no cbmc-unwind line" >&2; return 1; }

    start=$SECONDS
    build_goto "$proof" "$out/$name.goto"
    if ! cbmc "$out/$name.goto" "${checks[@]}" --unwind "$unwind" --unwinding-assertions \
            >"$out/$name.log" 2>&1; then
        echo "FAIL  $name: property violated, see $out/$name.log"
        grep -E 'FAILURE$' "$out/$name.log" | sed 's/^/      /' || true
        return 1
    fi

    build_goto "$proof" "$out/$name.cover.goto" -DDS4T_CBMC_COVER
    cbmc "$out/$name.cover.goto" --cover cover --unwind "$unwind" >"$out/$name.cover.log" 2>&1 || true
    local summary
    summary=$(grep -E '^\*\* [0-9]+ of [0-9]+ covered' "$out/$name.cover.log" || true)
    if ! [[ $summary =~ ^\*\*\ ([0-9]+)\ of\ ([0-9]+)\ covered ]] ||
            [ "${BASH_REMATCH[1]}" != "${BASH_REMATCH[2]}" ] ||
            [ "${BASH_REMATCH[2]}" = 0 ]; then
        echo "FAIL  $name: cover goals not all reached (${summary:-no summary}), see $out/$name.cover.log"
        return 1
    fi
    echo "PASS  $name ($((SECONDS - start)) s, ${BASH_REMATCH[2]} cover goals)"
}

failed=0
for name in "$@"; do
    run_proof "$name" || failed=1
done
exit "$failed"
