#!/usr/bin/env python3
"""Escribe include/funciones.h: los prototipos de todas las funciones del juego, sacados de
sus definiciones en src/, en el orden del ejecutable.

  python3 tools/cabecera.py          escribe include/funciones.h
  python3 tools/cabecera.py revisa   comprueba que esta al dia y que ningun archivo de src/
                                     declara por su cuenta funciones ni variables

Asi la firma de una funcion solo se escribe una vez, en su definicion, y el tipo de una
variable, en include/variables.h (las de PsyQ, en include/psyq.h): si dos archivos la
declarasen distinta, uno de los dos estaria mal. No entran las `static` ni las que usan un
tipo que solo conoce su archivo. La comprobacion la hace check_env.sh.
"""
import glob
import os
import re
import sys
import textwrap

from nombres import archivos

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SALIDA = R + '/include/funciones.h'
DEFINICION = re.compile(r'(?m)^((?:static |inline |__inline__ )*)([A-Za-z_][\w \*]*?\**)\b(\w+)\(([^;{}]*?)\)\s*\n\{')
DECLARACION = re.compile(r'(?m)^(?:extern )?([A-Za-z_][\w \*]*?\**)\b(\w+)\(([^;{}]*)\);')
BASICOS = {'void', 'char', 'short', 'int', 'long', 'unsigned', 'signed', 'const', 'struct'}
PRINCIPIO = '''#ifndef FUNCIONES_H
#define FUNCIONES_H

#include "variables.h" /* tipos y variables del juego */

/* Todas las funciones del juego, en el orden del ejecutable. Cada una esta en el archivo de src/
 * que se llama como ella; las que comparten archivo van juntas debajo de su nombre. Lo escribe
 * tools/cabecera.py a partir de sus definiciones: para cambiar una firma, cambia la definicion y
 * vuelve a ejecutarlo. Lo que hace cada una esta en docs/NOMBRES.md. */
'''


def tapa(t):
    """El texto sin comentarios, con las mismas posiciones."""
    return re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m[0]), t, flags=re.S)


def tipos():
    t = set(BASICOS)
    for f in glob.glob(R + '/include/*.h'):
        with open(f, encoding='utf-8') as h:
            s = tapa(h.read())
        t |= set(re.findall(r'(?m)^\} (\w+);', s)) | set(re.findall(r'(?m)^typedef [^{};]*?(\w+);', s))
        t |= set(re.findall(r'(?m)^typedef [^{};]*\(\*(\w+)\)\(', s))
    return t


def parametros(a):
    """Los parametros, separados por las comas que no estan dentro de otro parentesis."""
    r, hondo, ini = [], 0, 0
    for i, c in enumerate(a + ','):
        hondo += (c == '(') - (c == ')')
        if c == ',' and hondo == 0:
            r.append(re.sub(r'\s+', ' ', a[ini:i]).strip())
            ini = i + 1
    return r


def genera():
    """(texto de la cabecera, nombres que lleva)."""
    conocidos, partes, nombres, suelta = tipos(), [PRINCIPIO], set(), False
    for _, _, archivo in archivos():
        with open('%s/src/%s.c' % (R, archivo), encoding='utf-8') as h:
            s = tapa(h.read())
        filas = []
        for m in DEFINICION.finditer(s):
            tipo, nombre, par = m[2].strip(), m[3], parametros(m[4]) if m[4].strip() else ['void']
            if 'static' in m[1] or nombre == 'main':
                continue
            usa = set(re.findall(r'\w+', tipo))
            for p in par:
                p = re.sub(r'\(\*?\w*\)', ' ', p)          # punteros a funcion
                q = re.findall(r'[A-Za-z_]\w*', p)
                usa |= set(q[:1] if len(q) > 1 and q[0] not in BASICOS else [x for x in q if x in BASICOS] or q)
            if usa - conocidos:
                continue
            antes = '%s%s%s(' % (tipo, '' if tipo.endswith('*') else ' ', nombre)
            todo = antes + ', '.join(par) + ');'
            if len(todo) > 120:  # se parte entre dos parametros, y sigue debajo del primero
                pega = [x.replace(' ', '\0') for x in [antes] + par]
                todo = '\n'.join(textwrap.wrap(pega[0] + ', '.join(pega[1:]) + ');', 120, break_on_hyphens=False,
                                               subsequent_indent=' ' * len(antes))).replace('\0', ' ')
            filas.append(todo + '\n')
            nombres.add(nombre)
        if len(DEFINICION.findall(s)) > 1:
            partes.append('\n/* %s.c */\n%s' % (archivo, ''.join(filas)))
            suelta = False
        elif filas:
            partes += filas if suelta else ['\n'] + filas
            suelta = True
    return ''.join(partes) + '\n#endif\n', nombres


def main():
    texto, nombres = genera()
    if sys.argv[1:] != ['revisa']:
        with open(SALIDA, 'w', encoding='utf-8') as f:
            f.write(texto)
        print('include/funciones.h: %d funciones' % len(nombres))
        return 0
    malo = []
    with open(SALIDA, encoding='utf-8') as f:
        if f.read() != texto:
            malo.append('include/funciones.h no esta al dia: ejecuta python3 tools/cabecera.py')
    for f in sorted(glob.glob(R + '/src/*.c')):
        with open(f, encoding='utf-8') as h:
            s = tapa(h.read())
        for m in DECLARACION.finditer(s):
            sitio = 'src/%s:%d: ' % (os.path.basename(f), s.count('\n', 0, m.start()) + 1)
            if m[2] in nombres:
                malo.append(sitio + m[2] + ' ya esta en include/funciones.h')
            elif 'static' not in m[1]:
                malo.append(sitio + m[2] + ' se declara en include/ (psyq.h si es de la libreria)')
        for m in re.finditer(r'(?m)^extern [^;(){}]*?(\w+)(?:\[[^;]*)?;', s):
            malo.append('src/%s:%d: %s se declara en include/variables.h' % (
                os.path.basename(f), s.count('\n', 0, m.start()) + 1, m[1]))
    print('\n'.join(malo) if malo else 'prototipos: %d funciones en include/funciones.h' % len(nombres))
    return bool(malo)


if __name__ == '__main__':
    sys.exit(main())
