#!/usr/bin/env python3
"""Compara otro ejecutable de PlayStation del juego (PAL, Japon, prototipos...) con el americano.

Uso: python3 tools/versiones.py OTRO.EXE [disks/SLUS_000.27] [--mensajes]

Empareja cada funcion del juego con la que mas se le parece en el otro, sin contar las direcciones,
y dice cuantas son iguales y cuales cambian (de 0 a 1, el parecido). Con --mensajes ensena, ademas,
los textos de cada funcion que el americano no tiene: los prototipos traen los de depuracion.
Lo que se saca de aqui esta en docs/VERSIONES.md. Los ejecutables no van a git.
"""
import collections
import difflib
import os
import re
import struct
import sys

R = os.path.dirname(os.path.dirname(os.path.realpath(__file__)))
BASE = 0x80010000
JUEGO, LIBRERIAS = 0x80012F0C, 0x80077258       # el codigo del juego en el americano


def lee(ruta):
    d = open(ruta, 'rb').read()
    if d[:8] != b'PS-X EXE':
        sys.exit(ruta + ': no es un ejecutable de PlayStation')
    d = d[0x800:]
    return d, struct.unpack('<%dI' % (len(d) // 4), d[:len(d) // 4 * 4])


def sin_direcciones(ws):
    """Las instrucciones con las direcciones a cero, que cambian al enlazar."""
    r, alto = [], set()
    for w in ws:
        op, rs, rt = w >> 26, w >> 21 & 31, w >> 16 & 31
        if op in (2, 3):
            r.append(op << 26)
        elif op == 15:
            alto.add(rt)
            r.append(w & 0xFFFF0000)
        elif (rs == 28 and op >= 8) or ((op in (8, 9, 13) or op >= 32) and rs in alto):
            r.append(w & 0xFFFF0000)
            if rs != 28 and 32 <= op < 40 and rt != rs:
                alto.discard(rt)
        else:
            r.append(w)
            if op == 0:
                rd = w >> 11 & 31
                if (rs in alto or rt in alto) and w & 63 == 0x21:
                    alto.add(rd)
                else:
                    alto.discard(rd)
            elif 8 <= op < 40:
                alto.discard(rt)
    return tuple(r)


def corta(ws, inicios):
    r = []
    for a, b in zip(inicios, inicios[1:]):
        v = list(ws[(a - BASE) // 4:(b - BASE) // 4])
        while v and v[-1] == 0:
            v.pop()
        if v:
            r.append((a, tuple(v)))
    return r


def inicios(ws):
    """Donde empiezan las funciones: a donde llama jal y detras de cada jr ra."""
    s = {((w & 0x3FFFFFF) << 2) | 0x80000000 for w in ws if w >> 26 == 3}
    for i, w in enumerate(ws[:-3]):
        if w == 0x03E00008:
            i += 2
            while i < len(ws) and ws[i] == 0:
                i += 1
            s.add(BASE + i * 4)
    return sorted(x for x in s if BASE <= x < BASE + len(ws) * 4)


def nombres():
    r = {JUEGO: 'main'}
    for a in re.findall(r'\bfunc_(80\w{6})\b', open(R + '/include/funciones.h', encoding='utf-8').read()):
        r[int(a, 16)] = 'func_' + a
    for l in open(R + '/config/nombres.txt', encoding='utf-8'):
        m = re.match(r'(\w+) = 0x(\w+);.*type:func', l)
        if m:
            r[int(m[2], 16)] = m[1]
    return r


def textos(d, ws):
    """Textos que cargan estas instrucciones con lui y addiu."""
    alto = {}
    for w in ws:
        op, rs, rt = w >> 26, w >> 21 & 31, w >> 16 & 31
        if op == 15:
            alto[rt] = (w & 0xFFFF) << 16
        elif op == 9 and rs in alto:
            x = alto[rs] + (w & 0xFFFF) - (w & 0x8000) * 2 - BASE
            t = d[x:x + 120].split(b'\0')[0] if 0 <= x < 0x4000 else b''
            if len(t) > 4 and all(32 <= c < 127 or c in (9, 10) for c in t):
                yield t.decode()


def main():
    args = [x for x in sys.argv[1:] if not x.startswith('--')]
    if not args:
        sys.exit(__doc__)
    d0, w0 = lee(args[1] if len(args) > 1 else R + '/disks/SLUS_000.27')
    d1, w1 = lee(args[0])
    nom = nombres()
    ini = sorted({a for a in nom if JUEGO <= a < LIBRERIAS} | {JUEGO, LIBRERIAS})
    otras = [(a, v, sin_direcciones(v)) for a, v in corta(w1, inicios(w1))]
    igual, trozos = collections.defaultdict(list), collections.defaultdict(set)
    for i, (_, _, n) in enumerate(otras):
        igual[n].append(i)
        for k in range(len(n) - 3):
            trozos[n[k:k + 4]].add(i)
    iguales, cambian, pareja = 0, [], {}
    for a, v in corta(w0, ini):
        n = sin_direcciones(v)
        if n in igual:
            iguales += 1
            for i in igual[n]:
                pareja[i] = (1, nom[a])
            continue
        votos = collections.Counter()
        for k in range(len(n) - 3):
            s = trozos.get(n[k:k + 4], ())
            if len(s) < 30:
                votos.update(s)
        mejor = (0, '', -1)
        for i, _ in votos.most_common(4):
            j = (otras[i][0] - BASE) // 4       # una funcion con varios jr ra sale cortada en el otro
            for otra in (otras[i][2], sin_direcciones(w1[j:j + len(v)])):
                x = difflib.SequenceMatcher(None, n, otra, False).ratio()
                mejor = max(mejor, (x, nom[a], i))
        if mejor[2] >= 0 and mejor[:2] > pareja.get(mejor[2], (0, '')):
            pareja[mejor[2]] = mejor[:2]
        if mejor[0] == 1:
            iguales += 1
            continue
        cambian.append((mejor[0], nom[a]))
    print('%d funciones iguales y %d que cambian' % (iguales, len(cambian)))
    for x, n in sorted(cambian, reverse=True):
        print('  %.2f %s' % (x, n))
    if '--mensajes' in sys.argv:
        for i, (a, v, _) in enumerate(otras):
            for t in dict.fromkeys(textos(d1, v)):
                if t.encode() not in d0 and a < 0x80078000:
                    x, n = pareja.get(i, (0, '?'))
                    print('%08X %s (%.2f): %r' % (a, n if x > .35 else '?', x, t))


main()
