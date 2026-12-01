#!/bin/sh
# Renders README.md as the front page of the GitHub Pages site:
# <out-dir>/index.html, plus the images it shows (copied with their relative
# paths). Links to other files in the repository point at GitHub, at <ref>
# (see readme-links.lua).
#
# Usage: render-readme.sh <out-dir> <owner/repo> <ref>
# Needs pandoc >= 3.1.10 (GitHub alert boxes). CI runs it inside the pinned
# pandoc/core image; locally, for example:
#   docker run --rm -v "$PWD:/data" -u "$(id -u):$(id -g)" --entrypoint /bin/sh \
#     pandoc/core:3.14 tools/ci/render-readme.sh site <owner/repo> main
set -eu

die() { echo "render-readme.sh: $*" >&2; exit 1; }

[ $# -eq 3 ] || die "usage: render-readme.sh <out-dir> <owner/repo> <ref>"
out=$1
repo=$2
ref=$3
root=$(cd "$(dirname "$0")/../.." && pwd)

command -v pandoc >/dev/null || die "pandoc not found"
mkdir -p "$out"

DS4_LINK_BASE="https://github.com/$repo/blob/$ref/" pandoc \
    --from gfm --to html5 --standalone \
    --lua-filter "$root/tools/ci/readme-links.lua" \
    --metadata pagetitle=ds4-translator \
    --output "$out/index.html" "$root/README.md"

# Relative images, as Markdown ![](path) or HTML <img src="path">.
grep -oE '(\]\(|src=")[^"):#]+\.(png|jpe?g|gif|svg|webp)' "$root/README.md" |
    sed -E 's/^(\]\(|src=")//' | sort -u |
    while read -r img; do
        [ -f "$root/$img" ] || die "README.md shows $img, which does not exist"
        mkdir -p "$out/$(dirname "$img")"
        cp "$root/$img" "$out/$img"
    done

echo "render-readme.sh: wrote $out/index.html"
