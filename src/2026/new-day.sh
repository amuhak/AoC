#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
dir=$(printf 'day%02d' "$1")
[[ -e $dir ]] && { echo "$dir already exists" >&2; exit 1; }
mkdir "$dir"
cp template/main.cpp "$dir/"
touch "$dir/input.txt"
echo "Created $dir - reload CMake in CLion to get the run config."
