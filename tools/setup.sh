#!/usr/bin/env bash
# Prepara la VM. Se puede repetir sin riesgo: salta lo que ya existe.
# Uso: bash tools/setup.sh [ruta/al/SLUS_000.27]
set -euo pipefail
cd "$(dirname "$0")/.."
ROOT="$PWD"
need=()
command -v mipsel-linux-gnu-as >/dev/null || need+=(binutils-mipsel-linux-gnu)
command -v xz >/dev/null || need+=(xz-utils)
if [ ${#need[@]} -gt 0 ]; then
  SUDO=""; [ "$(id -u)" = 0 ] || SUDO=sudo
  $SUDO apt-get update -qq || true
  $SUDO apt-get install -y -qq "${need[@]}" >/dev/null
fi
[ -x .venv/bin/python ] || python3 -m venv .venv
.venv/bin/python -c 'import splat, watchdog, pycparser, clang.cindex' 2>/dev/null || .venv/bin/pip install -q -r tools/requirements.txt
mkdir -p toolchain disks
[ -x toolchain/gcc-2.7.2-psx/cc1 ] || tar xJf vendor/compilers.tar.xz -C toolchain
[ -f toolchain/maspsx/maspsx.py ]  || tar xJf vendor/tools.tar.xz -C toolchain
if [ ! -f disks/SLUS_000.27 ]; then
  SRC="${1:-}"
  [ -n "$SRC" ] || SRC="$(find "$(dirname "$ROOT")" -maxdepth 4 -iname SLUS_000.27 -not -path "$ROOT/*" -print -quit 2>/dev/null || true)"
  [ -n "$SRC" ] && [ -f "$SRC" ] || { echo "FALTA SLUS_000.27: pasa la ruta de tu copia (bash tools/setup.sh ruta/al/SLUS_000.27)."; exit 1; }
  cp "$SRC" disks/SLUS_000.27
fi
bash tools/check_env.sh
