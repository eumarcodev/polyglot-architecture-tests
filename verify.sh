#!/usr/bin/env bash
# Runs every language: the clean project must pass, every violation must be caught by its own rule.
set -uo pipefail
cd "$(dirname "$0")"

languages=(dotnet rust cpp cpp-events python typescript)
logs=$(mktemp -d)
trap 'rm -rf "$logs"' EXIT
pids=()
failed=0
rows=()

# Each language gets its own process group (set -m), so that stopping reaches all its children.
stop() {
  for pid in "${pids[@]}"; do kill -TERM -- "-$pid" 2>/dev/null; done
  wait
  exit 130
}
trap stop INT TERM

set -m
for language in "${languages[@]}"; do
  "./$language/verify.sh" </dev/null >"$logs/$language" 2>&1 &
  pids+=($!)
done

for i in "${!languages[@]}"; do
  language=${languages[i]}
  wait "${pids[i]}" || failed=1
  cat "$logs/$language"
  mapfile -t found < <(grep '^RESULT|' "$logs/$language")
  if [[ ${#found[@]} -eq 0 ]]; then
    found=("RESULT|$language|-|FAIL|NOT-RUN")
    failed=1
  fi
  rows+=("${found[@]}")
done

printf '\n%-11s %-30s %-6s %s\n' language violation clean result
for row in "${rows[@]}"; do
  IFS='|' read -r _ language name clean result <<<"$row"
  printf '%-11s %-30s %-6s %s\n' "$language" "$name" "$clean" "$result"
done
exit $failed
