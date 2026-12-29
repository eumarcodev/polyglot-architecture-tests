# Sourced by each <language>/verify.sh, which defines:
#   RULES            every rule name the language checks
#   CASES            every folder expected under violations/
#   marker <rule>    text the architecture check prints only when that rule is broken
#   clean            builds and tests the untouched project
#   build            compiles a copy; must succeed even with a violation applied
#   check            runs only the architecture check
# Each violations/<case>/ overlay breaks the rule named like the folder, unless
# expected_rule or expected_marker say otherwise. A case is caught by "check" unless
# stage_of says "build": then the build itself must fail with the marker.
# stray_failure <case> <log> spots a second, unrelated failure that must not count as CAUGHT.

expected_rule() { echo "$1"; }
expected_marker() { marker "$(expected_rule "$1")"; }
stage_of() { echo check; }
stray_failure() { false; }

verify() {
  local language=$1 root failed=0 clean_result=PASS
  root=$(pwd)
  work=$(mktemp -d)
  trap 'rm -rf "$work"' EXIT

  if [[ $(printf '%s\n' $CASES | sort) != "$(ls -A violations | sort)" ]]; then
    echo "== $language: violations/ does not match CASES"
    diff <(printf '%s\n' $CASES | sort) <(ls -A violations | sort)
    echo "RESULT|$language|-|-|CASE-MISMATCH"
    return 1
  fi

  echo "== $language: clean"
  (set -e; clean) || { clean_result=FAIL; failed=1; }

  for name in $CASES; do
    local rule result
    rule=$(expected_rule "$name")
    result=$(run_violation "$name" "$rule")
    echo "== $language: $name -> $result"
    cat "$work/$name.log"
    [[ $result == CAUGHT ]] || failed=1
    echo "RESULT|$language|$name|$clean_result|$result"
  done
  return $failed
}

run_violation() {
  local name=$1 rule=$2 copy="$work/$1" log="$work/$1.log" other
  mkdir -p "$copy"
  tar -C "$root" --exclude=./violations --exclude=target --exclude=build --exclude=bin --exclude=obj \
    --exclude=.venv --exclude=node_modules -cf - . | tar -C "$copy" -xf -
  cp -R "$root/violations/$name/." "$copy/"
  cd "$copy"

  if [[ $(stage_of "$name") == build ]]; then
    if build >"$log" 2>&1; then echo "MISSED"; return; fi
  else
    if ! build >"$log" 2>&1; then echo "BUILD-FAILED"; return; fi
    if check >"$log" 2>&1; then echo "MISSED"; return; fi
  fi
  if ! grep -qF -- "$(expected_marker "$name")" "$log"; then echo "WRONG-FAILURE"; return; fi
  if stray_failure "$name" "$log"; then echo "WRONG-FAILURE"; return; fi
  for other in $RULES; do
    if [[ $other != "$rule" ]] && grep -qF -- "$(marker "$other")" "$log"; then echo "ALSO-BROKE-$other"; return; fi
  done
  echo CAUGHT
}
