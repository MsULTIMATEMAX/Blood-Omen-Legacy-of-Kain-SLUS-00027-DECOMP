#!/usr/bin/env python3
"""Compara una funcion de un .o con la misma funcion del ejecutable original.

Uso: cmpfunc.py archivo.o simbolo 0xDIRECCION [disks/SLUS_000.27]

Los campos que rellena el enlazador (relocaciones R_MIPS_26, HI16, LO16 y
GPREL16) se ignoran: el resto de cada instruccion debe ser identico.
Imprime IGUAL o DIFERENTE con las instrucciones que no coinciden.
Sale con 0 solo si es IGUAL.
"""
import struct
import sys

TEXT_VRAM = 0x80010000
TEXT_FILE_OFFSET = 0x800
# tipo de relocacion -> bits que pone el enlazador
RELOC_MASK = {4: 0x03FFFFFF, 5: 0xFFFF, 6: 0xFFFF, 7: 0xFFFF}


def read_elf(path):
    d = open(path, "rb").read()
    if d[:4] != b"\x7fELF":
        sys.exit(f"{path}: no es un ELF")
    shoff, = struct.unpack_from("<I", d, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    secs = []
    for i in range(shnum):
        name, typ, _, _, off, size, link, info, _, entsize = struct.unpack_from(
            "<10I", d, shoff + i * shentsize)
        secs.append(dict(name=name, type=typ, off=off, size=size,
                         link=link, info=info, entsize=entsize))
    strtab = secs[shstrndx]
    for s in secs:
        s["name"] = cstr(d, strtab["off"] + s["name"])
    return d, secs


def cstr(d, off):
    return d[off:d.index(b"\0", off)].decode()


def find_function(d, secs, symbol):
    symtab = next(s for s in secs if s["type"] == 2)
    names = secs[symtab["link"]]
    for i in range(symtab["size"] // 16):
        st_name, value, size, info, _, shndx = struct.unpack_from(
            "<IIIBBH", d, symtab["off"] + i * 16)
        if cstr(d, names["off"] + st_name) == symbol:
            return shndx, value, size
    sys.exit(f"no encuentro el simbolo {symbol}")


def reloc_masks(d, secs, shndx, start, size):
    masks = {}
    for s in secs:
        if s["type"] == 9 and s["info"] == shndx:  # SHT_REL de esa seccion
            for i in range(s["size"] // 8):
                off, info = struct.unpack_from("<II", d, s["off"] + i * 8)
                if start <= off < start + size:
                    masks[off - start] = masks.get(off - start, 0) | RELOC_MASK.get(info & 0xFF, 0)
    return masks


def original_size(addr):
    """Tamano segun splat (linea 'nonmatching <nombre>, 0xTAM' del asm)."""
    import glob
    import re
    for path in glob.glob("asm/**/*.s", recursive=True):
        text = open(path).read()
        m = re.search(r"^nonmatching \S+, 0x([0-9A-F]+)\n\n[ga]label \S+\n\s*/\* [0-9A-F]+ %08X " % addr,
                      text, re.M)
        if m:
            return int(m.group(1), 16)
    return None


def disasm(word, vram):
    try:
        import rabbitizer
        return rabbitizer.Instruction(word, vram).disassemble()
    except ImportError:
        return ""


def main():
    if len(sys.argv) < 4:
        sys.exit(__doc__)
    obj, symbol, addr = sys.argv[1], sys.argv[2], int(sys.argv[3], 16)
    exe = open(sys.argv[4] if len(sys.argv) > 4 else "disks/SLUS_000.27", "rb").read()
    d, secs = read_elf(obj)
    shndx, value, size = find_function(d, secs, symbol)
    sec = secs[shndx]
    mine = d[sec["off"] + value:sec["off"] + value + size]
    masks = reloc_masks(d, secs, shndx, value, size)
    start = addr - TEXT_VRAM + TEXT_FILE_OFFSET
    orig = exe[start:start + size]
    diffs = []
    for i in range(0, size, 4):
        a, = struct.unpack_from("<I", mine, i)
        b, = struct.unpack_from("<I", orig, i)
        keep = ~masks.get(i, 0) & 0xFFFFFFFF
        if a & keep != b & keep:
            diffs.append((i, a, b))
    want = original_size(addr)
    if want is not None and want != size:
        print(f"DIFERENTE {symbol}: mide {size} bytes y la original {want}")
        return 1
    if not diffs:
        print(f"IGUAL {symbol} ({size} bytes)")
        return 0
    print(f"DIFERENTE {symbol}: {len(diffs)} de {size // 4} instrucciones")
    for i, a, b in diffs[:20]:
        print(f"  +0x{i:03X}  .o {a:08X} {disasm(a, addr + i):32s} original {b:08X} {disasm(b, addr + i)}")
    return 1


if __name__ == "__main__":
    sys.exit(main())
