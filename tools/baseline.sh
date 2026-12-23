#!/usr/bin/env bash
# Separa el ejecutable en ensamblador, lo reconstruye y compara el SHA-1.
set -euo pipefail
cd "$(dirname "$0")/.."
X=disks/SLUS_000.27; Y=config/main.yaml
mkdir -p config
if [ ! -f $Y ]; then
  T="$(mktemp -d)"; cp $X "$T/main"; (cd "$T" && "$OLDPWD/.venv/bin/python" -m splat create_config main >/dev/null)
  sed -e 's#^  target_path:.*#  target_path: disks/SLUS_000.27#' \
      -e 's#^  elf_path:.*#  elf_path: build/main.elf#' \
      -e 's#^  base_path:.*#  base_path: ..\n  ld_align_section_vram_end: False\n  ld_align_segment_vram_end: False#' \
      -e 's#^  ld_script_path:.*#  ld_script_path: build/main.ld#' \
      -e 's#symbol_addrs.txt#config/symbol_addrs.txt#; s#reloc_addrs.txt#config/reloc_addrs.txt#' \
      -e 's/^  # undefined_funcs_auto_path:.*/  undefined_funcs_auto_path: build\/undefined_funcs_auto.txt/' \
      -e 's/^  # undefined_syms_auto_path:.*/  undefined_syms_auto_path: build\/undefined_syms_auto.txt/' "$T/main.yaml" > $Y
  touch config/symbol_addrs.txt config/reloc_addrs.txt; rm -rf "$T"
fi
# build/cerca es de tools/cerca/cerca.py: no toca la reconstruccion y se conserva
mkdir -p build; rm -rf asm; find build -mindepth 1 -maxdepth 1 ! -name cerca -exec rm -rf {} +
# Compila en paralelo, varios archivos por proceso; si uno falla, xargs falla y el script para.
# Va a la vez que splat, que usa un solo nucleo y es lo mas lento. Con INCLUDE_ASM hay que
# esperar a splat, porque es quien escribe ese ensamblador.
P="$(nproc)"
compila() { find src -name '*.c' -print0 | xargs -0 -r -P "$P" -n 16 bash tools/cc.sh -d build; }
C=; if ! grep -qE '^ *INCLUDE_ASM' src/*.c; then compila & C=$!; fi
.venv/bin/python -m splat split $Y 2>&1 | grep -v "it/s" || true
# bss empieza justo tras los datos (0x800A8198); sin direccion fija, ld la alinearia a 16
sed -i 's#^    \.main_bss (NOLOAD) :#    .main_bss ADDR(.main) + SIZEOF(.main) (NOLOAD) :#' build/main.ld
find asm -name '*.s' -not -path '*/nonmatchings/*' -not -path '*/matchings/*' -print0 | xargs -0 -r -P "$P" -n 8 bash -euc 'for s; do
  o="build/${s%.s}.o"; mkdir -p "$(dirname "$o")"
  mipsel-linux-gnu-as -EL -march=r3000 -mtune=r3000 -no-pad-sections -O1 -G0 -Iinclude -o "$o" "$s"; done' _
if [ -n "$C" ]; then wait "$C"; else compila; fi
L=(); for f in build/undefined_funcs_auto.txt build/undefined_syms_auto.txt; do [ -f $f ] && L+=(-T $f); done
mipsel-linux-gnu-ld -EL -nostdlib --no-check-sections -Map build/main.map -T build/main.ld "${L[@]}" -o build/main.elf
mipsel-linux-gnu-objcopy -O binary build/main.elf build/main.exe
# El formato PS-X EXE rellena con ceros hasta un multiplo de 2048 bytes
truncate -s %2048 build/main.exe
a=$(sha1sum < $X); b=$(sha1sum < build/main.exe)
# Cuanto codigo sale de C (las funciones incluidas como ensamblador con INCLUDE_ASM no cuentan)
mipsel-linux-gnu-objdump -t build/src/*.o | python3 -c 'import re,sys
t=sys.stdin.read(); asm=set(re.findall(r" (\S+)\.NON_MATCHING$", t, re.M))
f=[(int(z,16),n) for z,n in re.findall(r"^\S+ g +F \.text\s+([0-9a-f]+) (\S+)$", t, re.M)]
c=[z for z,n in f if n not in asm]
print("Desde C: %d funciones, %d bytes de codigo (ademas %d funciones incluidas como ensamblador)" % (len(c), sum(c), len(asm)))'
# Progreso sobre el total del ejecutable (docs/PROGRESO.md: python3 tools/progreso.py --md)
python3 tools/progreso.py || true
if [ "$a" = "$b" ]; then echo "IDENTICO ${a%% *}"; else echo "DIFERENTE: $(stat -c%s $X) vs $(stat -c%s build/main.exe) bytes"; cmp $X build/main.exe | head -1; exit 1; fi
