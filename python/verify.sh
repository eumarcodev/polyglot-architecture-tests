#!/usr/bin/env bash
set -uo pipefail
cd "$(dirname "$0")"
source ../tools/verify-lib.sh

RULES="domain-is-pure features-are-isolated legacy-only-through-adapter"
CASES="domain-is-pure features-are-isolated legacy-only-through-adapter shared-imports-feature"
marker() { echo "$1 BROKEN"; }
import_all='
import importlib, pathlib
for path in pathlib.Path("src").rglob("*.py"):
    importlib.import_module(".".join(path.relative_to("src").with_suffix("").parts).removesuffix(".__init__"))
'
build() { uv sync --locked && uv run python -c "$import_all"; }
check() { COLUMNS=200 uv run pytest tests/test_architecture.py; }
clean() { build && COLUMNS=200 uv run pytest; }

# Pytest options from the caller would change the output that the checks below read.
unset VIRTUAL_ENV PYTEST_ADDOPTS
expected_rule() { [[ $1 == shared-imports-feature ]] && echo features-are-isolated || echo "$1"; }
stray_failure() { grep -qF '::test_every_source_directory_is_a_package' "$2"; }

verify python
