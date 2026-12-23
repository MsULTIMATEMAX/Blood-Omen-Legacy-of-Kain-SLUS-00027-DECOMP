#!/usr/bin/env python3
"""Lista el contenido de PILL.BIG (formato en docs/PILL_BIG.md).

Uso: python3 tools/pill.py ruta/a/PILL.BIG [disks/SLUS_000.27] [nombres.json ...] > build/pill.tsv

Columnas: numero, hash, tamano, posicion, primeros 4 bytes y nombre ("?" si no se conoce).
Los nombres se buscan con el mismo hash que el juego (Pill_HashNombre), probando
"GAME/" + cada nombre de archivo que aparece en el ejecutable y sus variantes
numericas (GRP00000.CTM -> GRP00001.CTM ...). Opcionalmente, archivos JSON
{"hash en hexadecimal": "nombre"} de otras herramientas: solo se usa un nombre
si "GAME/" + nombre da ese hash. La salida describe datos del juego: no la
subas a git.
"""
import re
import struct
import sys


def name_hash(name):
    """Hash de Pill_HashNombre: XOR de grupos de 4 caracteres en mayusculas, con / y \\ como ':'."""
    data = name.encode("latin-1")
    result = 0
    pos = 0
    while pos < len(data):
        word = 0
        for k in range(4):
            c = data[pos] if pos < len(data) else 0
            if 0 <= c - 0x61 < 26:
                c &= 0xDF
            if c in (0x5C, 0x2F):
                c = 0x3A
            word |= c << (8 * k)
            if pos < len(data):
                pos += 1
        result ^= word
    return result


def read_index(path):
    with open(path, "rb") as f:
        count, = struct.unpack("<I", f.read(4))
        return [struct.unpack("<III", f.read(12)) for _ in range(count)]


def find_names(entries, exe_path):
    by_hash = {h: i for i, (h, _, _) in enumerate(entries)}
    exe = open(exe_path, "rb").read()
    literals = {m.decode() for m in re.findall(rb"[A-Za-z0-9_]{1,12}\.[A-Za-z0-9]{2,3}", exe)}
    names = {}
    for lit in literals:
        i = by_hash.get(name_hash("GAME/" + lit))
        if i is not None:
            names[i] = "GAME/" + lit
    patterns = {(lit[:m.start()], len(m.group()), lit[m.end():])
                for lit in literals for m in re.finditer(r"\d+", lit) if len(m.group()) <= 5}
    for pre, width, post in sorted(patterns):
        for n in range(10 ** width):
            name = "GAME/%s%0*d%s" % (pre, width, n, post)
            i = by_hash.get(name_hash(name))
            if i is not None and i not in names:
                names[i] = name
    return names


def add_external_names(entries, names, paths):
    """Anade nombres de listas externas que cuadran con el hash del juego."""
    import json
    by_hash = {h: i for i, (h, _, _) in enumerate(entries)}
    for path in paths:
        for key, name in json.load(open(path)).items():
            i = by_hash.get(int(key, 16))
            if i is not None and i not in names and name_hash("GAME/" + name) == int(key, 16):
                names[i] = "GAME/" + name.upper()


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    pill = sys.argv[1]
    entries = read_index(pill)
    names = find_names(entries, sys.argv[2] if len(sys.argv) > 2 else "disks/SLUS_000.27")
    add_external_names(entries, names, sys.argv[3:])
    with open(pill, "rb") as f:
        for i, (h, size, pos) in enumerate(entries):
            f.seek(pos)
            print("%d\t%08X\t%d\t%d\t%s\t%s" % (i, h, size, pos, f.read(4).hex(), names.get(i, "?")))
    print("%d entradas, %d con nombre" % (len(entries), len(names)), file=sys.stderr)


if __name__ == "__main__":
    main()
