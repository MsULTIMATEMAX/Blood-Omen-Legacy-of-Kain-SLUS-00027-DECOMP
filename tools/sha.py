#!/usr/bin/env python3
"""Convierte cuadros de un sprite .SHA/.SHD de PILL.BIG en una tira PNG (formato en docs/SPRITES.md).

Uso: python3 tools/sha.py ruta/a/PILL.BIG NOMBRE salida.png [primero] [cuantos]
     NOMBRE sin "GAME/", por ejemplo CHAR0000.SHA o PSPELL00.SHD

Los pixeles son de 4 bits, comprimidos con el RLE de Sprite_SubeCuadro:
00 n -> n bytes a 0, FF n -> n bytes a 0xFF, cualquier otro byte se copia.
El color 0 es transparente y el 15 es la sombra (semitransparente en el juego).
Colores: los 16 primeros de la paleta del archivo, como en el juego
(Paleta_SubeConSombra sube la paleta a la fila de CLUT del sprite).
La imagen es del juego: no la subas a git.
"""
import os
import struct
import sys
import zlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pill import name_hash, read_index  # noqa: E402


def read_sprite(data, is_sha):
    """Devuelve paleta (bytes RGB), byte por cuadro, fichas y pixeles comprimidos."""
    count, pixel_size = struct.unpack_from("<II", data, 0)
    extra = (count + 3) // 4 * 4 if is_sha else 0
    frame_bytes = data[8:8 + count] if is_sha else bytes(count)
    palette = data[8 + extra:8 + extra + 0x300]
    table = 8 + extra + 0x300 + 4
    frames = [struct.unpack_from("<IBBBB", data, table + k * 8) for k in range(count)]
    pixels = data[table + count * 8:table + count * 8 + pixel_size]
    return palette, frame_bytes, frames, pixels


def unrle(src, pos, size):
    """RLE de Sprite_SubeCuadro: 00 n y FF n repiten ese byte n veces."""
    out = bytearray()
    while len(out) < size:
        b = src[pos]
        if b in (0x00, 0xFF):
            pos += 1
            out += bytes([b]) * src[pos]
        else:
            out.append(b)
        pos += 1
    return out[:size]


def write_png(path, width, height, rgba):
    rows = b"".join(b"\0" + bytes(rgba[y * width * 4:(y + 1) * width * 4]) for y in range(height))

    def chunk(kind, body):
        return struct.pack(">I", len(body)) + kind + body + struct.pack(">I", zlib.crc32(kind + body))

    with open(path, "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n")
        f.write(chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 6, 0, 0, 0)))
        f.write(chunk(b"IDAT", zlib.compress(rows)))
        f.write(chunk(b"IEND", b""))


def main():
    if len(sys.argv) < 4:
        sys.exit(__doc__)
    pill, name, png_path = sys.argv[1:4]
    first = int(sys.argv[4]) if len(sys.argv) > 4 else 0
    many = int(sys.argv[5]) if len(sys.argv) > 5 else 8
    wanted = name_hash("GAME/" + name)
    entry = next((e for e in read_index(pill) if e[0] == wanted), None)
    if entry is None:
        sys.exit("%s no esta en PILL.BIG" % name)
    with open(pill, "rb") as f:
        f.seek(entry[2])
        data = f.read(entry[1])
    palette, _, frames, pixels = read_sprite(data, name.upper().endswith(".SHA"))
    images = []
    for k in range(first, min(first + many, len(frames))):
        offset, width, height, _, _ = frames[k]
        if width == 0 or height == 0:
            continue
        indices = []
        for byte in unrle(pixels, offset, width * height // 2):
            indices += [byte & 0x0F, byte >> 4]
        images.append((width, height, indices))
    if not images:
        sys.exit("no hay cuadros que dibujar")
    sheet_w = sum(w for w, _, _ in images) + 4 * (len(images) - 1)
    sheet_h = max(h for _, h, _ in images)
    rgba = bytearray(sheet_w * sheet_h * 4)
    x0 = 0
    for width, height, indices in images:
        for y in range(height):
            for x in range(width):
                c = indices[y * width + x]
                if c:
                    color = c * 3
                    at = (y * sheet_w + x0 + x) * 4
                    rgba[at:at + 4] = palette[color:color + 3] + b"\xff"
        x0 += width + 4
    write_png(png_path, sheet_w, sheet_h, rgba)
    print("%s: %d cuadros (de %d) en %s" % (name, len(images), len(frames), png_path))


if __name__ == "__main__":
    main()
