#!/usr/bin/env bash
set -euo pipefail

usage() {
  cat <<'USAGE'
Usage:
  bash tools/check-compile.sh all
  bash tools/check-compile.sh dir solutions/cses
  bash tools/check-compile.sh files path/to/a.cpp path/to/b.cpp

Environment variables:
  CXX     C++ compiler (default: g++)
  CXXSTD  GNU C++ standard (default: gnu++23)
USAGE
}

repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$repo_root"

compiler="${CXX:-g++}"
standard="${CXXSTD:-gnu++23}"

if ! command -v "$compiler" >/dev/null 2>&1; then
  printf 'Compiler not found: %s\n' "$compiler" >&2
  printf 'Set CXX to the path of g++.exe bundled with Code::Blocks.\n' >&2
  exit 2
fi

mode="${1:-all}"
if (( $# > 0 )); then
  shift
fi

files=()
case "$mode" in
  all)
    if (( $# != 0 )); then usage; exit 2; fi
    while IFS= read -r -d '' file; do
      files+=("$file")
    done < <(find solutions -type f -name '*.cpp' -print0)
    ;;
  dir)
    if (( $# != 1 )) || [[ ! -d "$1" ]]; then
      printf 'Folder not found or invalid arguments.\n' >&2
      usage
      exit 2
    fi
    while IFS= read -r -d '' file; do
      files+=("$file")
    done < <(find "$1" -type f -name '*.cpp' -print0)
    ;;
  files)
    if (( $# == 0 )); then usage; exit 2; fi
    for file in "$@"; do
      if [[ ! -f "$file" || "$file" != *.cpp ]]; then
        printf 'C++ file not found: %s\n' "$file" >&2
        exit 2
      fi
      files+=("$file")
    done
    ;;
  *)
    usage
    exit 2
    ;;
esac

if (( ${#files[@]} == 0 )); then
  printf 'No .cpp files to check.\n' >&2
  exit 2
fi

tmp_dir="$(mktemp -d)"
trap 'rm -rf -- "$tmp_dir"' EXIT

passed=0
failed=0
failures=()

printf 'Checking %d C++ file(s) with %s, standard %s\n\n' "${#files[@]}" "$compiler" "$standard"
for file in "${files[@]}"; do
  printf '[CHECK] %s\n' "$file"
  if "$compiler" "-std=$standard" -O2 -Wall -Wextra "$file" -o "$tmp_dir/check.exe"; then
    printf '[OK] %s\n\n' "$file"
    passed=$((passed + 1))
  else
    printf '[FAIL] %s\n\n' "$file" >&2
    failures+=("$file")
    failed=$((failed + 1))
  fi
done

printf 'Summary: %d passed, %d failed, %d total\n' "$passed" "$failed" "${#files[@]}"
if (( failed > 0 )); then
  printf 'Files with compilation errors:\n' >&2
  printf '  %s\n' "${failures[@]}" >&2
  exit 1
fi
