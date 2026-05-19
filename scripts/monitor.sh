#!/usr/bin/env sh
set -eu

PORT="${1:-}"

if [ -n "$PORT" ]; then
  idf.py -p "$PORT" monitor
else
  idf.py monitor
fi
