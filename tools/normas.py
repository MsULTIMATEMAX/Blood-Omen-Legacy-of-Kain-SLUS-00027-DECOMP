#!/usr/bin/env python3
"""Busca en src/ trucos que las normas no admiten (docs/COINCIDIR.md): dan los mismos bytes, pero
ningun programador los habria escrito. Sale con error si encuentra alguno; lo llama
tools/check_env.sh.

  python3 tools/normas.py

- Variables sin usar (avisa el propio gcc 2.6.3) y `if` vacios. Se admiten las rarezas del
  original que su comentario explica con la marca (R36); si es una variable, tambien con su
  nombre entre comillas invertidas.
- Ensamblador dentro de C y conversiones a `volatile` para forzar una lectura.
- `do {} while (0)` fuera de una macro, condiciones constantes, `x = x;`, `+ 0` y `* 1`.
- Declaraciones de funciones o variables que el archivo no usa, o repetidas.
- `goto`: casi siempre basta con repetir el codigo en cada rama (docs/COINCIDIR.md). Se admite a una
  salida comun, si repetirla no da los bytes: `falla: /* salida comun (R14) */`."""
import collections, glob, multiprocessing, os, re, subprocess, sys, tempfile

R = os.path.realpath(os.path.join(os.path.dirname(__file__), '..'))
CC1 = [os.path.join(R, 'toolchain/gcc-2.6.3-psx/cc1'), '-quiet', '-O2', '-G8', '-mips1', '-mcpu=3000',
       '-mgas', '-msoft-float', '-Wunused']
CPP = ['cpp', '-undef', '-nostdinc', '-I' + os.path.join(R, 'include'), '-D__GNUC__=2', '-DPSX', '-D_LANGUAGE_C',
       '-DINCLUDE_ASM_USE_MACRO_INC=1']
TRUCOS = [('ensamblador dentro de C', r'\b(?:__asm__|__asm|asm)\b|\bINCLUDE_ASM\b'),
          ('conversion a volatile', r'\(\s*volatile\b'),
          ('while (0) fuera de una macro', r'\bwhile\s*\(\s*0\s*\)'),
          ('condicion constante', r'\bif\s*\(\s*\d+\s*\)'),
          ('x = x', r'(?<![\w.>\])])([A-Za-z_]\w*)\s*=\s*\1\s*;'),
          ('+ 0 o * 1', r'[\w)\]]\s*(?:[-+]\s*0|\*\s*1)\s*[;),\]]')]


def blanco(m):
    return re.sub(r'[^\n]', ' ', m.group())


def revisa(ruta):
    """Lista de trucos de un archivo."""
    with open(ruta, encoding='utf-8') as f:
        t = f.read()
    corto = os.path.relpath(ruta, R)
    malo = []

    def apunta(pos, que):
        malo.append('%s:%d: %s' % (corto, t.count('\n', 0, pos) + 1, que))

    solo = re.sub(r'/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', blanco, t, flags=re.S)
    solo = re.sub(r'(?m)^[ \t]*#(?:.*\\\n)*.*$', blanco, solo)  # sin macros
    for que, patron in TRUCOS:
        for m in re.finditer(patron, solo):
            apunta(m.start(), que)
    for m in re.finditer(r'(?m)^[ \t]*(?!default:)([A-Za-z_]\w*):(?!:).*', solo):
        if '(R14)' not in t[m.start():m.end()]:
            apunta(m.start(), 'goto sin explicar: ' + m.group(1))
    for m in re.finditer(r'\)\s*(?:\{\s*\}|;)', solo):
        i, hondo = m.start(), 0  # vuelve al parentesis que abre la condicion
        while i >= 0:
            hondo += (solo[i] == ')') - (solo[i] == '(')
            if hondo == 0:
                break
            i -= 1
        if re.search(r'\bif\s*$', solo[:i]) and '(R36)' not in t[m.start():m.end()]:
            apunta(m.start(), 'if vacio')
    c = re.sub(r'/\*.*?\*/', blanco, t, flags=re.S)
    usos = collections.Counter(re.findall(r'\b[A-Za-z_]\w*', c))
    vistas = set()
    for m in re.finditer(r'(?m)^(?:extern [^;(){}]*|(?:extern )?[A-Za-z_][\w *]*\([^;{}()]*\));', c):
        nombres = re.findall(r'(\w+)\(', m[0]) or re.findall(r'(\w+)(?:\[[^\]]*\])*\s*(?=[,;])', m[0])
        for n in nombres:
            if usos[n] == 1 or n in vistas:
                apunta(m.start(), 'declaracion %s: %s' % ('repetida' if n in vistas else 'sin usar', n))
            vistas.add(n)
    with tempfile.TemporaryDirectory() as d:
        with open(d + '/a.i', 'w') as f:
            subprocess.run(CPP + [ruta], stdout=f, stderr=subprocess.DEVNULL, check=True)
        r = subprocess.run(CC1 + [d + '/a.i', '-o', os.devnull], capture_output=True, text=True)
    for m in re.finditer(r'%s:(\d+): warning: unused variable `(\w+)\'' % re.escape(ruta), r.stderr):
        antes = ''.join(t.splitlines(True)[:int(m.group(1))])
        nota = antes[antes.rfind('\n/*'):].split('*/')[0]  # el comentario de su funcion
        if '(R36)' not in nota or '`%s`' % m.group(2) not in nota:
            malo.append('%s:%s: variable sin usar: %s' % (corto, m.group(1), m.group(2)))
    return malo


def main():
    rutas = sorted(glob.glob(os.path.join(R, 'src', '*.c')))
    with multiprocessing.Pool(max(1, min(4, os.cpu_count() or 1))) as p:
        r = p.map(revisa, rutas, chunksize=8)
    malo = [x for a in r for x in a]
    print('\n'.join(malo) if malo else 'sin trucos en src/ (%d archivos)' % len(rutas))
    return bool(malo)


if __name__ == '__main__':
    sys.exit(main())
