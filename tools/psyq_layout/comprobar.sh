#!/usr/bin/env bash
# Compara las estructuras y constantes de include/psyq.h con las de un SDK de PsyQ.
# Uso: bash tools/psyq_layout/comprobar.sh ruta/a/psyq/psx/include
# Las cabeceras del SDK no van a git: solo se leen. Necesitan nombres en
# minusculas (kernel.h...); el script los crea en una copia temporal.
set -euo pipefail
cd "$(dirname "$0")/../.."
SDK="${1:?falta la ruta a psyq/psx/include}"
T="$(mktemp -d)"; trap 'rm -rf "$T"' EXIT
mkdir -p "$T/inc/sys"
for f in "$SDK"/*.H "$SDK"/*.h; do [ -e "$f" ] && cp "$f" "$T/inc/$(basename "$f" | tr A-Z a-z)"; done
for f in "$SDK"/SYS/*.H "$SDK"/sys/*.h; do [ -e "$f" ] && cp "$f" "$T/inc/sys/$(basename "$f" | tr A-Z a-z)"; done
printf '#include <sys/types.h>\n#include <libetc.h>\n#include <libgte.h>\n#include <libgpu.h>\n#include <libspu.h>\n#include <libcd.h>\n#include <kernel.h>\n#include <libapi.h>\n#include "layout.h"\n' > "$T/sdk.c"
printf '#include "psyq.h"\n#include "layout.h"\n' > "$T/mio.c"
valores() {
  cpp -P -undef -nostdinc -I"$2" -Itools/psyq_layout -D__GNUC__=2 -DLANGUAGE_C "$1" > "$T/x.i"
  toolchain/gcc-2.6.3-psx/cc1 -quiet -O2 -G0 -mips1 "$T/x.i" -o "$T/x.s" 2>/dev/null
  mipsel-linux-gnu-as -EL -G0 -o "$T/x.o" "$T/x.s"
  mipsel-linux-gnu-objdump -s -j .data "$T/x.o" | awk 'NR>4{for(i=2;i<=5;i++) if ($i!="") print $i}'
}
valores "$T/sdk.c" "$T/inc" > "$T/sdk.txt"
valores "$T/mio.c" include > "$T/mio.txt"
if cmp -s "$T/sdk.txt" "$T/mio.txt"; then echo "COINCIDEN: $(wc -l < "$T/mio.txt") valores"; else
  echo "DISTINTOS (valor numero, SDK, nuestro):"; paste "$T/sdk.txt" "$T/mio.txt" | nl | awk '$2!=$3'; exit 1; fi
