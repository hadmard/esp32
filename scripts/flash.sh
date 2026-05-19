#!/usr/bin/env sh
set -eu

PORT="${1:-}"

if [ -n "$PORT" ]; then
  idf.py -p "$PORT" flash
else
  idf.py flash
fi
