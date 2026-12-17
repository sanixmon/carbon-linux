#!/usr/bin/env bash
# Rebuild Need for Speed: Carbon (Xbox -> Linux x86_64) with Clang + Ninja + LLD.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
JOBS="${JOBS:-8}"
RECOMP_JOBS="${RECOMP_JOBS:-2}"

cd "$ROOT"
if [[ ! -x out/build/linux-tools/xbe_recomp ]]; then
  cmake -S tools -B out/build/linux-tools -G Ninja -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_POLICY_VERSION_MINIMUM=3.5
  cmake --build out/build/linux-tools --parallel "$JOBS"
fi

if [[ ! -f assets/default.xbe ]]; then
  ISO="$(find iso assets -maxdepth 1 -iname '*.iso' 2>/dev/null | head -n 1 || true)"
  if [[ -z "$ISO" ]]; then
    echo "Put your Need for Speed: Carbon Xbox .iso in iso/ or default.xbe in assets/" >&2
    exit 1
  fi
  mkdir -p assets
  python3 tools/xdvdfs.py "$ISO" default.xbe assets/default.xbe
fi

if [[ ! -f generated/carbon/x86_func_mapping.cpp ]]; then
  out/build/linux-tools/xbe_recomp config/carbon.toml --xdk sdk/xdk
fi

cmake -S . -B out/build/linux -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_C_COMPILER=clang \
  -DCMAKE_CXX_COMPILER=clang++ \
  -DCMAKE_POLICY_VERSION_MINIMUM=3.5 \
  -DXBE_RECOMP_JOBS="$RECOMP_JOBS" \
  -DXBE_THINLTO=OFF

cmake --build out/build/linux --target nfs-carbon --parallel "$JOBS"
echo "Built: $ROOT/out/build/linux/nfs-carbon"
