#!/usr/bin/env python3
"""Dice que funciones difieren del original, de todos los .o de una carpeta.

Uso: python3 tools/cuales.py [carpeta]     (por defecto build/src, tras tools/baseline.sh)

Sirve cuando baseline.sh dice DIFERENTE, o para probar un cambio que toca muchos
archivos sin enlazar: `tools/cc.sh -d /tmp/x src/*.c` y `tools/cuales.py /tmp/x/src`.
Compara cada instruccion y, en las que rellena el enlazador, la direccion de la
variable o funcion a la que van (config/nombres.txt, D_XXXXXXXX, func_XXXXXXXX); no
ve las de las constantes y textos del propio archivo. El unico exito es el SHA-1 de
baseline.sh. Sale con 0 solo si todas son iguales.
"""
import glob
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cmpfunc as C

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GP = 0x800A7BD8  # valor de $gp en el juego


def direcciones():
    d = {}
    for f in ('nombres.txt', 'symbol_addrs.txt'):
        for m in re.finditer(r'(?m)^(\w+) = 0x([0-9A-Fa-f]{8});', open(R + '/config/' + f, encoding='utf-8').read()):
            d[m[1]] = int(m[2], 16)
    return d


def direccion(dirs, n):
    if n in dirs:
        return dirs[n]
    m = re.match(r'(?:D|func)_(8[0-9A-F]{7})$', n)
    return int(m[1], 16) if m else 0


def enlaza(d, secs, sec, ini, tam, mia, dirs):
    """{posicion: (mascara, valor)} de los campos del enlazador cuya direccion se sabe."""
    tab = next(s for s in secs if s['type'] == 2)
    nom = secs[tab['link']]
    r, alto = {}, []
    for s in secs:
        if s['type'] != 9 or s['info'] != sec:
            continue
        for i in range(s['size'] // 8):
            off, info = struct.unpack_from('<II', d, s['off'] + i * 8)
            if not ini <= off < ini + tam:
                continue
            tipo = info & 0xFF
            v, = struct.unpack_from('<I', d, tab['off'] + (info >> 8) * 16)
            b = direccion(dirs, C.cstr(d, nom['off'] + v))
            pal = int.from_bytes(mia[off - ini:off - ini + 4], 'little')
            bajo = (pal & 0xFFFF) - ((pal & 0x8000) << 1)
            if tipo == 5:
                alto.append((off - ini, b, pal & 0xFFFF))
            elif tipo == 6:
                # la mitad alta depende de la baja que va con ella
                for o2, b2, a2 in alto:
                    if b2:
                        r[o2] = (0xFFFF, (b2 + (a2 << 16) + bajo + 0x8000) >> 16 & 0xFFFF)
                alto = []
                if b:
                    r[off - ini] = (0xFFFF, (b + bajo) & 0xFFFF)
            elif tipo == 7 and b:
                r[off - ini] = (0xFFFF, (b + bajo - GP) & 0xFFFF)
            elif tipo == 4 and b:
                r[off - ini] = (0x03FFFFFF, (b + ((pal & 0x03FFFFFF) << 2)) >> 2 & 0x03FFFFFF)
    return r


def funciones(d, secs):
    """(nombre, seccion, principio, tamano) de cada funcion del .o."""
    tab = next(s for s in secs if s['type'] == 2)
    nom = secs[tab['link']]
    for i in range(tab['size'] // 16):
        n, valor, tam, info, _, sec = struct.unpack_from('<IIIBBH', d, tab['off'] + i * 16)
        if info & 15 == 2 and 0 < sec < len(secs):
            yield C.cstr(d, nom['off'] + n), sec, valor, tam


def main():
    carpeta = sys.argv[1] if len(sys.argv) > 1 else R + '/build/src'
    objs = sorted(glob.glob(carpeta + '/*.o'))
    if not objs:
        sys.exit('no hay .o en ' + carpeta)
    exe = open(R + '/disks/SLUS_000.27', 'rb').read()
    dirs = direcciones()
    iguales, malas, sin = 0, [], []
    for o in objs:
        d, secs = C.read_elf(o)
        fs = sorted(funciones(d, secs), key=lambda f: f[2])
        for k, (n, sec, ini, tam) in enumerate(fs):
            a = direccion(dirs, n)
            if not a:
                sin.append((o, n))
                continue
            mia = d[secs[sec]['off'] + ini:secs[sec]['off'] + ini + tam]
            orig = exe[a - C.TEXT_VRAM + C.TEXT_FILE_OFFSET:][:tam]
            masc = C.reloc_masks(d, secs, sec, ini, tam)
            enl = enlaza(d, secs, sec, ini, tam, mia, dirs)
            dif = []
            for i in range(0, tam, 4):
                x, y = (int.from_bytes(t[i:i + 4], 'little') for t in (mia, orig))
                if (x ^ y) & ~masc.get(i, 0) or (i in enl and y & enl[i][0] != enl[i][1]):
                    dif.append(i)
            # una funcion mas larga o mas corta se ve en donde cae la siguiente del archivo
            sig = fs[k + 1] if k + 1 < len(fs) else None
            corre = sig and sig[1] == sec and dirs.get(sig[0]) and dirs[sig[0]] - a != sig[2] - ini
            if dif or corre:
                malas.append((a, n, os.path.basename(o), len(dif), tam // 4, dif[0] if dif else 0,
                              dirs[sig[0]] - a - (sig[2] - ini) if corre else 0))
            else:
                iguales += 1
    for a, n, o, k, t, i, c in sorted(malas):
        print('DIFERENTE %s (%s): %d de %d instrucciones, desde +0x%X%s' % (
            n, o, k, t, i, ', le faltan %d bytes' % c if c > 0 else ', le sobran %d bytes' % -c if c else ''))
    for o, n in sin:
        print('sin direccion: %s (%s)' % (n, os.path.basename(o)))
    print('%d funciones iguales y %d diferentes' % (iguales, len(malas)))
    return 1 if malas or sin else 0


if __name__ == '__main__':
    sys.exit(main())
