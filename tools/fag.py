#!/usr/bin/env python3
"""Convierte un audio .FAG (o SONGxx.VAG) de PILL.BIG en WAV (formato en docs/AUDIO.md).

Uso: python3 tools/fag.py ruta/a/PILL.BIG NOMBRE salida.wav [hz]
     NOMBRE sin "GAME/", por ejemplo AV0001.FAG o SONG00.VAG

Frecuencia por defecto, segun el pitch con que el juego los reproduce
(Audio_Empieza -> Audio_PreparaVoz): 22050 Hz para SONGxx.VAG (pitch 0x800) y
11025 Hz para AVxxxx.FAG y DESxx.FAG (pitch 0x400).
El WAV es audio del juego: no lo subas a git.
"""
import os
import struct
import sys
import wave

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pill import name_hash, read_index  # noqa: E402

# coeficientes de los 5 filtros del ADPCM de la SPU
FILTERS = [(0, 0), (60, 0), (115, -52), (98, -55), (122, -60)]


def decode_spu_adpcm(data):
    """Decodifica bloques de 16 bytes; se para en el bloque con la bandera 1 (fin)."""
    out = []
    old = older = 0
    for pos in range(0, len(data) - 15, 16):
        shift = data[pos] & 0x0F
        k1, k2 = FILTERS[min(data[pos] >> 4, 4)]
        for byte in data[pos + 2:pos + 16]:
            for nibble in (byte & 0x0F, byte >> 4):
                sample = (nibble - 16 if nibble >= 8 else nibble) << 12
                sample = (sample >> shift) if shift <= 12 else 0
                sample += (old * k1 + older * k2 + 32) >> 6
                sample = max(-32768, min(32767, sample))
                older, old = old, sample
                out.append(sample)
        if data[pos + 1] & 1:
            break
    return out


def main():
    if len(sys.argv) < 4:
        sys.exit(__doc__)
    pill, name, wav_path = sys.argv[1:4]
    if len(sys.argv) > 4:
        rate = int(sys.argv[4])
    else:
        rate = 22050 if name.upper().startswith("SONG") else 11025
    wanted = name_hash("GAME/" + name)
    for h, size, pos in read_index(pill):
        if h == wanted:
            break
    else:
        sys.exit("%s no esta en PILL.BIG" % name)
    with open(pill, "rb") as f:
        f.seek(pos)
        samples = decode_spu_adpcm(f.read(size))
    with wave.open(wav_path, "wb") as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(rate)
        w.writeframes(struct.pack("<%dh" % len(samples), *samples))
    print("%s: %d muestras, %.1f s a %d Hz" % (name, len(samples), len(samples) / rate, rate))


if __name__ == "__main__":
    main()
