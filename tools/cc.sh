#!/usr/bin/env bash
# Compila un .c como en 1996: cc1 -> maspsx -> as
# Uso: GCC=2.7.2-psx ASPSX=2.34 CFLAGS="-O2 -G0" tools/cc.sh entrada.c salida.o
#      tools/cc.sh -d build src/a.c src/b.c  (varios: deja build/src/a.o y build/src/b.o)
# Valores fijados en la fase 3 (docs/COINCIDIR.md): gcc 2.6.3, ASPSX 2.34, -O2 -G8.
# Pruebas: bash tools/compilador/comprobar.sh
set -euo pipefail
R="$(cd "$(dirname "$0")/.." && pwd)"
GCC="${GCC:-2.6.3-psx}"; ASPSX="${ASPSX:-2.34}"; CFLAGS="${CFLAGS:--O2 -G8}"
T="$(mktemp -d)"; trap 'rm -rf "$T"' EXIT
C=(); O=()
if [ "$1" = "-d" ]; then
  D="$2"; shift 2; for c; do C+=("$c"); O+=("$D/${c%.c}.o"); mkdir -p "$D/$(dirname "$c")"; done
else C=("$1"); O=("$2"); fi
S=()
for c in "${C[@]}"; do
  s="$T/$(basename "$c" .c)"; S+=("$s")
  cpp -P -undef -nostdinc -I"$R/include" -D__GNUC__=2 -DPSX -D_LANGUAGE_C -DINCLUDE_ASM_USE_MACRO_INC=1 "$c" > "$s.i"
  # Los archivos con tablas de hasta 8 bytes en medio de la zona de datos van con -G0: con -G8 irian a
  # .sdata, y el ejecutable las tiene seguidas con las grandes (docs/MODULOS.md)
  F="$CFLAGS"; if grep -q '^#define SOLO_DATOS' "$c"; then F="${F/-G8/-G0}"; fi
  "$R/toolchain/gcc-$GCC/cc1" -quiet $F -mips1 -mcpu=3000 -mgas -msoft-float "$s.i" -o "$s.s"
done
G="$(grep -oE -- '-G ?[0-9]+' <<<"$CFLAGS" | tail -1 | tr -d ' ' || true)"
# tools/maspsx_corregido.py es maspsx con dos `nop` de mas corregidos (explicado dentro). Con
# --varios lee cada archivo.s y escribe archivo.as, sin arrancar Python una vez por archivo.
# maspsx necesita el mismo -G que cc1 para generar los accesos con $gp (-G0 si no se indica).
# --use-comm-section: las variables sin valor inicial quedan como comunes (.comm), como en
# ASPSX; el enlazador las une con la definicion de la bss en ensamblador (docs/COINCIDIR.md).
python3 "$R/tools/maspsx_corregido.py" --aspsx-version="$ASPSX" --expand-div --use-comm-section ${G:+$G} --varios "${S[@]/%/.s}"
for i in "${!S[@]}"; do
  mipsel-linux-gnu-as -EL -march=r3000 -mtune=r3000 -no-pad-sections -O1 -G0 -I"$R/include" -o "${O[$i]}" "${S[$i]}.as"
done
