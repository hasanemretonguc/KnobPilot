#!/usr/bin/env bash
# Claude Code SessionStart hook: make sure graphify + its git hooks exist on this machine.
# Idempotent, fast when nothing to do, and never blocks the session (always exits 0).
# Prints a line only when it changed something or needs the user.

export PATH="$HOME/.local/bin:/opt/homebrew/bin:/usr/local/bin:$PATH"

root=$(git rev-parse --show-toplevel 2>/dev/null) || exit 0
cd "$root" || exit 0
[ -d graphify-out ] || exit 0   # project not graphified: nothing to do

msgs=""

# 1. graphify CLI
if ! command -v graphify >/dev/null 2>&1; then
  if command -v uv >/dev/null 2>&1; then
    uv tool install graphifyy -q >/dev/null 2>&1
  elif command -v pipx >/dev/null 2>&1; then
    pipx install graphifyy >/dev/null 2>&1
  fi
  if command -v graphify >/dev/null 2>&1; then
    msgs="$msgs installed graphify CLI;"
  else
    echo "graphify: CLI missing and could not be auto-installed (need uv or pipx). Run: uv tool install graphifyy"
    exit 0
  fi
fi

# 2. git hooks (post-commit rebuilds the graph, post-checkout refreshes it)
hooks_dir=$(git rev-parse --git-path hooks 2>/dev/null)
if ! grep -qs graphify "$hooks_dir/post-commit" || ! grep -qs graphify "$hooks_dir/post-checkout"; then
  if graphify hook install >/dev/null 2>&1; then
    msgs="$msgs installed graphify git hooks;"
  else
    echo "graphify: git hook install failed. Run: graphify hook install"
  fi
fi

# 3. auto-commit + push of the refreshed graph (appended after graphify's own hook section)
if [ -x scripts/graphify-autopush.sh ] && ! grep -qs knobpilot-autopush "$hooks_dir/post-commit"; then
  cat >> "$hooks_dir/post-commit" <<'HOOK'
# knobpilot-autopush-start
# Commit the refreshed graph and push the branch (detached). See scripts/graphify-autopush.sh.
[ -x "$(git rev-parse --show-toplevel)/scripts/graphify-autopush.sh" ] && "$(git rev-parse --show-toplevel)/scripts/graphify-autopush.sh"
# knobpilot-autopush-end
HOOK
  msgs="$msgs installed graph auto-push hook;"
fi

[ -n "$msgs" ] && echo "graphify bootstrap:$msgs"
exit 0
