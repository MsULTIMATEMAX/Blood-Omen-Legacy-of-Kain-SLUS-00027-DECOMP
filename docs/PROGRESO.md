# Progreso de la descompilación

Generado con `python3 tools/progreso.py --md` (después de `bash tools/baseline.sh`).
Una función cuenta como hecha solo si está en C y el ejecutable sigue saliendo idéntico.

## Juego (0x80012F0C-0x80077258)

`[##############################]` **100.0 %** de los bytes en C

| Estado | Funciones | Bytes |
|---|---:|---:|
| En C | 769 (100.0 %) | 410444 (100.0 %) |
| Incluidas como ensamblador (INCLUDE_ASM) | 0 (0.0 %) | 0 (0.0 %) |
| Sin tocar (tramos de ensamblador) | 0 (0.0 %) | 0 (0.0 %) |
| **Total** | 769 | 410444 |

## Librerías de la PsyQ 3.5 (0x80077258-0x80089310)

`[..............................]` **0.0 %** de los bytes en C

| Estado | Funciones | Bytes |
|---|---:|---:|
| En C | 0 (0.0 %) | 0 (0.0 %) |
| Incluidas como ensamblador (INCLUDE_ASM) | 0 (0.0 %) | 0 (0.0 %) |
| Sin tocar (tramos de ensamblador) | 380 (100.0 %) | 73640 (100.0 %) |
| **Total** | 380 | 73640 |

Las librerías se dejan para el final: su código es de Sony y ya existe en C en otros proyectos (`docs/LIBRERIAS.md`).
