#!/usr/bin/env bash
# Comprueba cada pieza; sale con error si algo falta.
set -uo pipefail
cd "$(dirname "$0")/.."
bad=0; ok(){ echo "OK    $1"; }; no(){ echo "FALLA $1"; bad=1; }
command -v mipsel-linux-gnu-as >/dev/null && ok "binutils mipsel" || no "binutils mipsel"
.venv/bin/python -c 'import splat' 2>/dev/null && ok "splat" || no "splat"
T="$(mktemp -d)"; echo 'int f(int a,int b){return a/b+3;}' > "$T/t.c"
for d in toolchain/gcc-*; do v="${d##*/gcc-}"; GCC="$v" bash tools/cc.sh "$T/t.c" "$T/t.o" 2>"$T/e" && ok "gcc $v compila" || { no "gcc $v"; head -3 "$T/e"; }; done
rm -rf "$T"
# tools/maspsx_corregido.py: sin `nop` en sus dos casos, y con `nop` en dos parecidos que si lo llevan
nops(){ printf "$1" | python3 tools/maspsx_corregido.py --aspsx-version=2.34 --use-comm-section -G8 2>/dev/null | grep -c '^nop'; }
de_mas="$(nops '\t.comm\tD,4\n\tlbu\t$2,0($4)\n\tlbu\t$2,D($2)\n\tmfhi\t$2\n\tla\t$4,D\n\tmult\t$2,$3\n')"
justos="$(nops '\t.comm\tD,4\n\tlbu\t$2,0($4)\n\tsb\t$2,D\n\tmfhi\t$2\n\taddu\t$4,$5,$6\n\tmult\t$2,$3\n')"
[ "$de_mas $justos" = "0 2" ] && ok "maspsx corregido" || no "tools/maspsx_corregido.py: $de_mas nop de mas (debe ser 0) y $justos necesarios (deben ser 2)"
if [ -f disks/SLUS_000.27 ] && [ "$(head -c 8 disks/SLUS_000.27)" = "PS-X EXE" ]; then ok "ejecutable: $(sha1sum < disks/SLUS_000.27 | cut -d' ' -f1)"; else no "disks/SLUS_000.27 no existe o no es un PS-X EXE"; fi
if git ls-files 2>/dev/null | grep -qE '(^|/)(SLUS_|SLES_|SLPS_)|^(asm|disks|build|assets)/'; then no "hay datos del juego dentro de git"; else ok "sin datos del juego en git"; fi
# las del codigo, a la vez en tres grupos, y dichas en orden
T="$(mktemp -d)"
mira(){ "${@:2}" > "$T/$1" 2>&1; echo $? > "$T/$1.sale"; }
dice(){ if [ "$(cat "$T/$1.sale")" = 0 ]; then ok "$(cat "$T/$1")"; else no "$2"; cat "$T/$1"; fi; }
mira normas python3 tools/normas.py &
mira constantes .venv/bin/python tools/constantes.py revisa &
{ mira avisos python3 tools/avisos.py; mira cabecera python3 tools/cabecera.py revisa
  mira nombres python3 tools/nombres.py revisa; mira modulo python3 tools/modulo.py revisa; } &
wait
dice normas "tools/normas.py: trucos en src/"
dice avisos "tools/avisos.py: hay tipos que no casan"
dice cabecera "tools/cabecera.py: declaraciones de mas o cabecera sin actualizar"
dice nombres "tools/nombres.py: hay nombres o archivos que no cuadran"
dice modulo "tools/modulo.py: archivos sin prueba o por juntar, valores que faltan o tabla sin actualizar"
dice constantes "tools/constantes.py: numeros que tienen nombre, o nombres donde no van"
rm -rf "$T"
exit $bad
