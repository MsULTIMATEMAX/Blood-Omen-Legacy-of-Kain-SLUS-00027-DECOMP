#!/usr/bin/env bash
# Evidencia de la fase 3: compila 5 funciones del juego con la combinacion
# fijada en tools/cc.sh y las compara con el original (tools/cmpfunc.py).
# Uso: bash tools/compilador/comprobar.sh  (GCC=, ASPSX= o CFLAGS= para probar otras)
set -uo pipefail
cd "$(dirname "$0")/../.."
T="$(mktemp -d)"; trap 'rm -rf "$T"' EXIT
ok=0; n=0
for c in tools/compilador/func_*.c; do
  f="$(basename "$c" .c)"; n=$((n+1))
  if bash tools/cc.sh "$c" "$T/$f.o" && .venv/bin/python tools/cmpfunc.py "$T/$f.o" "$f" "0x${f#func_}"; then ok=$((ok+1)); fi
done
echo "$ok de $n funciones IGUALES"
[ "$ok" = "$n" ]
