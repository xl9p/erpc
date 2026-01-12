#!/usr/bin/env bash
set -euo pipefail

output=$(mktemp)

socat -d -d \
  pty,raw,echo=0 \
  pty,raw,echo=0 \
  2> "$output" &

SOCAT_PID=$!

sleep 0.2

PTY1=$(grep -oE '/dev/pts/[0-9]+' "$output" | sed -n '1p')
PTY2=$(grep -oE '/dev/pts/[0-9]+' "$output" | sed -n '2p')

rm -f "$output"

if [[ -z "${PTY1:-}" || -z "${PTY2:-}" ]]; then
    kill "$SOCAT_PID" 2>/dev/null || true
    echo "Failed to create PTYs" >&2
    exit 1
fi

echo "SOCAT_PID=$SOCAT_PID"
echo "PTY_A=$PTY1"
echo "PTY_B=$PTY2"

wait "$SOCAT_PID"