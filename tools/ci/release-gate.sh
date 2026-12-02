#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-only
#
# Decides which test workflows a release tag still has to run, so a tag does
# not repeat work the commit already passed. Called by the `gate` job of
# release.yml, which writes the two answers to $GITHUB_OUTPUT as `tests` and
# `kernel-vm`, each `run` or `skip`:
#
#   tests      skip when tests.yml already succeeded on exactly this commit
#              (the push-to-main run of the merge commit).
#   kernel-vm  skip when kernel-vm.yml already succeeded on this commit, or
#              when nothing it exercises changed since the last release (that
#              release passed it, or was itself validly skipped).
#
# Anything uncertain answers `run`: a failed API call, a missing release or
# a release that is not an ancestor of the tag.
#
# Needs: gh (with GH_TOKEN), git with full history and tags, and the
# GITHUB_REPOSITORY and GITHUB_SHA that Actions sets. Outside Actions,
# GITHUB_OUTPUT and GITHUB_STEP_SUMMARY default to stdout.

set -u

REPO=${GITHUB_REPOSITORY:?GITHUB_REPOSITORY}
SHA=${GITHUB_SHA:?GITHUB_SHA}
OUT=${GITHUB_OUTPUT:-/dev/stdout}
SUMMARY=${GITHUB_STEP_SUMMARY:-/dev/stdout}

# What the VM suites do not depend on. Everything else, including paths nobody
# thought of, counts as relevant: they exercise the module, the daemon and
# ds4-ctl, so src/, include/, kernel/, tests/kernel, tests/lib, tools/ds4-intercept,
# the Makefile and the setup-deps action all force a run.
KERNEL_VM_IRRELEVANT=(
    ':(exclude,glob)**/*.md'
    ':(exclude)docs'
    ':(exclude)assets'
    ':(exclude)ds4-ctl.1'
    ':(exclude)ds4-ctl.fish'
    ':(exclude)ds4-ctl-completion.bash'
    ':(exclude)_ds4-ctl'
    ':(exclude)graphify-out'
    ':(exclude)packaging'
    ':(exclude)ui'
    ':(exclude)tools/hwtest'
    ':(exclude)tests/cbmc'
    ':(exclude)tests/completion'
    ':(exclude)tests/component'
    ':(exclude)tests/fuzz'
    ':(exclude)tests/hardware'
    ':(exclude)tests/hwtest'
    ':(exclude)tests/integration'
    ':(exclude)tests/perf'
    ':(exclude)tests/release'
    ':(exclude)tests/security'
    ':(exclude)tests/smoke'
    ':(exclude)tests/unit'
    # Not kernel-vm.yml (the suites' own definition) nor release.yml (this gate).
    ':(exclude).github/workflows/codeql.yml'
    ':(exclude).github/workflows/kernel.yml'
    ':(exclude).github/workflows/lint.yml'
    ':(exclude).github/workflows/packages.yml'
    ':(exclude).github/workflows/tests.yml'
    ':(exclude).github/zizmor.yml'
)

# Prints how many runs of workflow file $1 succeeded on this commit. Runs of a
# pull request are not counted: they test the merge with main, not this commit.
runs_passed_on_sha() {
    gh api "repos/$REPO/actions/workflows/$1/runs?head_sha=$SHA&status=success&per_page=100" \
        --jq '[.workflow_runs[] | select(.event != "pull_request")] | length'
}

# Sets REASON and returns 0 when workflow file $1 already passed on this commit.
passed_on_sha() {
    local count
    if ! count=$(runs_passed_on_sha "$1"); then
        REASON="could not query the runs of $1"
        return 1
    fi
    if [ "$count" -gt 0 ]; then
        REASON="$1 already succeeded on ${SHA:0:12}"
        return 0
    fi
    REASON="no successful run of $1 on ${SHA:0:12}"
    return 1
}

# Sets REASON and returns 0 when nothing the VM suites exercise changed since
# the last published release.
unchanged_since_last_release() {
    local base
    if ! base=$(gh api "repos/$REPO/releases/latest" --jq .tag_name) || [ -z "$base" ]; then
        REASON="no previous release to compare with"
        return 1
    fi
    if ! git merge-base --is-ancestor "refs/tags/$base" "$SHA" 2>/dev/null; then
        REASON="last release $base is not an ancestor of ${SHA:0:12}"
        return 1
    fi
    git diff --quiet "refs/tags/$base" "$SHA" -- . "${KERNEL_VM_IRRELEVANT[@]}"
    case $? in
        0) REASON="nothing the VM suites exercise changed since $base"; return 0 ;;
        1) REASON="the VM suites' inputs changed since $base"; return 1 ;;
        *) REASON="could not diff against $base"; return 1 ;;
    esac
}

# Prints the decision for one workflow and records it. $1: output name,
# $2: whether to skip (0 = skip).
report() {
    local name=$1 decision=run
    [ "$2" -eq 0 ] && decision=skip
    echo "$name=$decision" >>"$OUT"
    echo "- **$name**: $decision ($REASON)" >>"$SUMMARY"
    echo "$name: $decision ($REASON)" >&2
}

REASON=
passed_on_sha tests.yml
report tests $?

if passed_on_sha kernel-vm.yml; then
    report kernel-vm 0
else
    unchanged_since_last_release
    report kernel-vm $?
fi
