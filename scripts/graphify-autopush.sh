#!/usr/bin/env bash
# Called from .git/hooks/post-commit (after graphify's own rebuild section).
# Waits for the background graphify rebuild, commits graphify-out/ if it changed, and pushes
# the branch so the remote always carries an up-to-date graph. Runs detached; never blocks git.
# Skip with KNOBPILOT_NO_AUTOPUSH=1.

[ "${KNOBPILOT_NO_AUTOPUSH:-0}" = "1" ] && exit 0
[ "${GRAPHIFY_SKIP_HOOK:-0}" = "1" ] && exit 0

root=$(git rev-parse --show-toplevel 2>/dev/null) || exit 0
cd "$root" || exit 0
gitdir=$(git rev-parse --git-dir)
# Not during rebase/merge/cherry-pick.
[ -d "$gitdir/rebase-merge" ] || [ -d "$gitdir/rebase-apply" ] || [ -f "$gitdir/MERGE_HEAD" ] || [ -f "$gitdir/CHERRY_PICK_HEAD" ] && exit 0
# The graph-refresh commit itself must not trigger another round.
git log -1 --format=%s | grep -q '^chore: refresh graphify graph' && exit 0

log="$HOME/.cache/graphify-autopush.log"
mkdir -p "$(dirname "$log")"

(
  export PATH="$HOME/.local/bin:/opt/homebrew/bin:/usr/local/bin:$PATH"
  sleep 2
  # Wait for graphify's detached rebuild (post-commit launches it with nohup) to finish, max 10 min.
  for _ in $(seq 1 300); do
    pgrep -f "graphify.watch import _rebuild_code" >/dev/null 2>&1 || break
    sleep 2
  done

  if [ -n "$(git status --porcelain -- graphify-out)" ]; then
    for _ in 1 2 3 4 5; do
      [ -f "$gitdir/index.lock" ] && { sleep 2; continue; }
      GRAPHIFY_SKIP_HOOK=1 git add -A -- graphify-out &&
        GRAPHIFY_SKIP_HOOK=1 git commit -q --no-verify -m "chore: refresh graphify graph" -- graphify-out && break
      sleep 2
    done
  fi

  branch=$(git symbolic-ref --short -q HEAD) || exit 0
  if git rev-parse --abbrev-ref --symbolic-full-name '@{u}' >/dev/null 2>&1; then
    git push -q origin "$branch" && echo "$(date '+%F %T') pushed $branch ($(basename "$root"))"
  fi
) >> "$log" 2>&1 < /dev/null &
disown 2>/dev/null || true
exit 0
