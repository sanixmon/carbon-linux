#!/usr/bin/env bash
# Native Linux x86_64 launcher wrapper for Need for Speed: Carbon (Xbox static recomp).
set -euo pipefail

ROOT="$(cd "$(dirname "$(readlink -f "${BASH_SOURCE[0]}")")/.." && pwd)"
BIN="$ROOT/out/build/linux/nfs-carbon"
export CARBON_GAME_DIR="${CARBON_GAME_DIR:-$ROOT/iso}"
export CARBON_DATA_DIR="${CARBON_DATA_DIR:-$HOME/.local/share/nfs-carbon}"

if [[ ! -x "$BIN" ]]; then
  echo "Binary not found: $BIN" >&2
  exit 1
fi

cd "$ROOT"
exec "$BIN" "$@"
