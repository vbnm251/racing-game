#!/usr/bin/env bash

set -euo pipefail

REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CLANG_FORMAT_FILE="${REPO_ROOT}/.clang-format"

echo "checking c++ file formatting..."

find "${REPO_ROOT}/app" "${REPO_ROOT}/src" "${REPO_ROOT}/test" \
  -type f \( -name "*.cpp" -o -name "*.h" \) -print0 | \
  xargs -0 clang-format --dry-run --Werror --style=file

echo "formatting check passed"
