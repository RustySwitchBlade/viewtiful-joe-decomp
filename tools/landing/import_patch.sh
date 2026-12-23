#!/bin/bash
# import_patch.sh PATCH: apply a git patch to the main checkout (VJ_MAIN; default: the one this script is in) under the
# build lock, run every check, and leave it staged for you to commit. If a check fails, undo it with `git reset --hard`:
# that is safe only because of the clean-tree check before it, so keep the two together.
patch=$(realpath -e -- "$1" 2>/dev/null) || { echo "usage: $0 PATCH"; exit 64; }
cd "${VJ_MAIN:-$(dirname "$(realpath "$0")")/../..}" || exit 1
exec 9>build/build.lock; flock 9
[ -z "$(git status --porcelain)" ] || { echo "the checkout is not clean:"; git status --short | head; exit 1; }
undo() { trap '' INT TERM HUP; git reset -q --hard HEAD; echo "UNDONE: $1. After the undo: $(python3 tools/gate.py | tail -1)"; exit 1; }
git apply --index "$patch" || { echo "REFUSED: the patch does not apply; nothing was changed"; exit 1; }
trap 'undo "interrupted"' INT TERM HUP
git diff --cached --name-only -- tools config/*/build.sha1 | sed 's/^/NOTE: this patch changes the checks or their tools: /'
said=$(python3 tools/gate.py) || { echo "$said"; undo "a check failed"; }
echo "$said"
[ -z "$(git diff --name-only)" ] || { echo "NOTE: the build changed tracked files:"; git diff --name-only; }
echo "STAGED: review it and commit"
