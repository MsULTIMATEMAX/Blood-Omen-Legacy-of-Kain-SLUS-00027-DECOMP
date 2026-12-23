#!/usr/bin/env python3
"""Avisos de tipos que da el compilador en src/ (los llama tools/check_env.sh).

    python3 tools/avisos.py [src/ARCHIVO.c ...]

Un aviso como `passing arg 1 of X from incompatible pointer type` o `makes integer from
pointer without a cast` senala un tipo mal puesto en una firma o en una variable: se
arregla el tipo, no se tapa con una conversion. No cuenta `declared inline after being
called`: el original usa algunas funciones en linea antes de escribirlas. Sale con error
si queda alguno."""
import glob, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
CPP = ['cpp', '-undef', '-nostdinc', '-Iinclude', '-D__GNUC__=2', '-DPSX', '-D_LANGUAGE_C', '-DINCLUDE_ASM_USE_MACRO_INC=1']
CC1 = ['toolchain/gcc-2.6.3-psx/cc1', '-quiet', '-O2', '-G8', '-mips1', '-mcpu=3000', '-mgas', '-msoft-float', '-o', '/dev/null']
NO_CUENTAN = ('declared inline after being called',)


def avisos(archivo):
    i = subprocess.run(CPP + [archivo], capture_output=True).stdout
    e = subprocess.run(CC1, input=i, capture_output=True).stderr.decode('latin1')
    return [l for l in e.split('\n') if ('warning: ' in l or ': error' in l) and not any(x in l for x in NO_CUENTAN)]


def main():
    archivos = sys.argv[1:] or sorted(glob.glob('src/*.c'))
    with ThreadPoolExecutor(os.cpu_count()) as ex:
        r = sum(ex.map(avisos, archivos), [])
    print('\n'.join(r + ['avisos de tipos del compilador: %d en %d archivos' % (len(r), len(archivos))]))
    sys.exit(1 if r else 0)


if __name__ == '__main__':
    main()
