#!/usr/bin/env bash
# Says whether a pull request is safe to merge without a maintainer reading it: it may only
# add new match files (modules/<m>/src/auto/f_<addr>.cpp with modules/<m>/symbols/auto/f_<addr>.txt)
# in a module that verify checks, and nothing the matcher or CI runs. Exit 0 = eligible.
#
#   bash .github/ci/automerge_guard.sh <base sha> [<head sha>]
#
# It only reads git objects; it never runs or sources anything from the pull request, so the
# automerge-guard workflow can run it with pull_request_target. Runs locally too.
set -u

base=${1:?usage: automerge_guard.sh <base sha> [<head sha>]}
head=${2:-HEAD}
max_bytes=200000
bad=0

fail() { echo "::error::$*"; bad=1; }

if ! mb=$(git merge-base "$base" "$head"); then
  echo "::error::no merge base between $base and $head"
  exit 1
fi

changes=$(git diff --name-status --no-renames "$mb" "$head")
if [ -z "$changes" ]; then
  echo "::error::the pull request changes nothing"
  exit 1
fi

declare -A cpp=() txt=()
while IFS=$'\t' read -r status path; do
  if [ "$status" != "A" ]; then
    fail "$path: status $status; only new files can auto-merge (changing or deleting a file needs a maintainer)"
    continue
  fi
  if [[ $path =~ ^modules/([a-z0-9]+)/src/auto/f_([0-9a-f]{8})\.cpp$ ]]; then
    cpp["${BASH_REMATCH[1]}:${BASH_REMATCH[2]}"]=$path
  elif [[ $path =~ ^modules/([a-z0-9]+)/symbols/auto/f_([0-9a-f]{8})\.txt$ ]]; then
    txt["${BASH_REMATCH[1]}:${BASH_REMATCH[2]}"]=$path
  else
    fail "$path: outside modules/<module>/src/auto/ and modules/<module>/symbols/auto/"
  fi
done <<< "$changes"

declare -A seen=()
for key in "${!cpp[@]}" "${!txt[@]}"; do
  [ -z "${seen[$key]:-}" ] || continue
  seen[$key]=1
  mod=${key%%:*}
  addr=${key#*:}
  # verify only checks a module once its fingerprints are committed on the base branch
  if ! git cat-file -e "$mb:modules/$mod/data/fingerprints.csv" 2>/dev/null; then
    fail "module $mod has no fingerprints, so verify can't check its matches"
  fi
  if [ -z "${cpp[$key]:-}" ]; then
    fail "${txt[$key]}: no matching modules/$mod/src/auto/f_$addr.cpp"
  fi
  if [ -z "${txt[$key]:-}" ]; then
    fail "${cpp[$key]}: no matching modules/$mod/symbols/auto/f_$addr.txt"
  fi
done

for key in "${!cpp[@]}"; do
  path=${cpp[$key]}
  size=$(git cat-file -s "$head:$path")
  [ "$size" -le "$max_bytes" ] || fail "$path: $size bytes (over $max_bytes)"
  # tricks the house rules send to a reviewer, and lines that don't belong in source
  hits=$(git show "$head:$path" | grep -nE '__asm|\b_asm\b|_emit|\bvolatile\b|^\s*#\s*pragma|c5d-review|c5d-model' || true)
  if [ -n "$hits" ]; then
    while IFS= read -r line; do
      fail "$path:${line%%:*}: needs a maintainer (asm, volatile, #pragma, c5d-review or c5d-model)"
    done <<< "$hits"
  fi
done

for key in "${!txt[@]}"; do
  path=${txt[$key]}
  addr=${key#*:}
  body=$(git show "$head:$path" | tr -d '\r')
  junk=$(printf '%s\n' "$body" | grep -nvE '^0x[0-9a-f]{8} [^[:space:]]+$|^$' || true)
  [ -z "$junk" ] || fail "$path: lines that aren't '0x<addr> <symbol>': $(echo "$junk" | head -3 | tr '\n' ' ')"
  printf '%s\n' "$body" | grep -qE "^0x$addr " || fail "$path: no symbol at 0x$addr"
done

if [ "$bad" -ne 0 ]; then
  echo "Not eligible for auto-merge: a maintainer has to review this pull request."
  exit 1
fi
echo "Eligible for auto-merge: ${#cpp[@]} new match file(s), nothing else."
