-- pandoc Lua filter for tools/ci/render-readme.sh. The README links to other
-- files in the repository with relative paths, which work on GitHub but would
-- 404 on the Pages site (only the README is published there). This points
-- them at the same files on GitHub instead, at the ref given in the
-- DS4_LINK_BASE environment variable (https://github.com/<repo>/blob/<ref>/).
-- In-page anchors and absolute URLs are left alone; images are not links, so
-- they keep their relative paths and the script copies the files.

local base = os.getenv("DS4_LINK_BASE")
if not base or base == "" then
  error("readme-links.lua: DS4_LINK_BASE is not set")
end

local function is_relative(target)
  return not (target:match("^#")              -- in-page anchor
           or target:match("^%a[%w+.-]*:")    -- scheme: https:, mailto:, ...
           or target:match("^//")             -- protocol-relative URL
           or target:match("^/"))             -- site-absolute path
end

function Link(el)
  if is_relative(el.target) then
    el.target = base .. el.target
    return el
  end
end
