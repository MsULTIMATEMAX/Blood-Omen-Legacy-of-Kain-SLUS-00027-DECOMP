#!/usr/bin/env python3
"""maspsx con dos correcciones. Mismos argumentos que toolchain/maspsx/maspsx.py.

Ademas, con --varios al final lee los archivos .s que sigan y escribe al lado su .as, todos en
un solo proceso: arrancar Python era casi todo lo que tardaba en compilar un archivo.

Lo usan tools/cc.sh y tools/cerca/cerca.py. La copia publica (vendor/tools.tar.xz) no se
toca: aqui solo se cambian dos reglas al cargarla. En las dos, maspsx ponia un `nop` que el
ASPSX 2.34 real no pone. tools/check_env.sh comprueba que siguen funcionando.

1. Una lectura y despues un acceso con indice a una variable pequena (de las de $gp):

       lbu $2,0($4)
       lbu $2,D($2)      ->  lui $at / addu $at,$at,$2 / lbu $2,D($at)

   maspsx creia que D se usaba con $gp, en una sola instruccion. Con indice nunca es asi:
   empieza por `lui $at`, que ya deja el hueco que necesita la primera lectura.
   Evidencia: en el ejecutable hay 86 accesos con indice que usan el registro leido justo
   antes, 12 de ellos en la zona de $gp, y ninguno lleva `nop` (Partida_EligeEntrada tiene tres).

2. `mfhi` o `mflo`, un `la` y un `mult` o `div`:

       mfhi $2
       la   $4,D         ->  lui $4 / addiu $4,$4,D
       mult $2,$3

   Hacen falta dos instrucciones entre `mfhi` y `mult`. `la` ya son dos, pero maspsx la
   contaba como una. Desde ASPSX 2.80 `la` puede ser una sola (con $gp): ahi no se cambia.
   Evidencia: el caso igual de Recogida_DibujaVidaMax (0x80024168) y otros 46 con `lui` + `ori`,
   todos sin `nop`.

Las pruebas de maspsx con el ASPSX real dicen lo mismo (github.com/mkst/maspsx,
aspsx/fixtures: v0_at.yaml y la.yaml, version 2.34)."""
import importlib.util
import os
import sys

RUTA = os.path.join(os.path.dirname(os.path.realpath(__file__)), '..', 'toolchain', 'maspsx')
sys.path.insert(0, RUTA)

# maspsx.py se llama igual que su carpeta: se carga con otro nombre
_sp = importlib.util.spec_from_file_location('maspsx_principal', os.path.join(RUTA, 'maspsx.py'))
_principal = importlib.util.module_from_spec(_sp)
sys.modules['maspsx_principal'] = _principal
_sp.loader.exec_module(_principal)

from maspsx import parse_load_or_store  # noqa: E402  (la carpeta toolchain/maspsx/maspsx)


class Corregido(_principal.MaspsxProcessor):
    def _uses_gp(self, line):
        """Regla 1: un acceso con indice que hay que expandir no usa $gp."""
        if not super()._uses_gp(line):
            return False
        indice, _, _, _, se_expande = parse_load_or_store(line.split(None, 1)[1])
        return indice is None or not se_expande

    def _handle_mflo_mfhi(self, r_source=None):
        """Regla 2: `la` son dos instrucciones y ya separan `mfhi` de `mult`."""
        siguiente = self.get_next_instruction(ignore_nop=True, ignore_set=True, ignore_label=True)
        if siguiente.startswith('la\t') and not self.gp_allow_la:
            return []
        return super()._handle_mflo_mfhi(r_source)


_principal.MaspsxProcessor = Corregido
main = _principal.main


def varios(archivos):
    """maspsx de cada archivo.s a archivo.as con los argumentos que ya hay en sys.argv."""
    entrada, salida = sys.stdin, sys.stdout
    for a in archivos:
        with open(a, encoding='utf-8') as sys.stdin, open(a[:-2] + '.as', 'w', encoding='utf-8') as sys.stdout:
            main()
    sys.stdin, sys.stdout = entrada, salida


if __name__ == '__main__':
    if '--varios' in sys.argv:
        n = sys.argv.index('--varios')
        lista = sys.argv[n + 1:]
        del sys.argv[n:]
        varios(lista)
    else:
        main()
