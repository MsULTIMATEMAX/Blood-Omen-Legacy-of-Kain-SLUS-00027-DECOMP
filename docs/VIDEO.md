# Vídeos .STR y disco (fase 6)

## Vídeos

Están en el disco en `\KAIN\` (no en PILL.BIG).

| Función | Papel | Evidencia |
|---|---|---|
| `Video_Pone(n)` | Reproduce el vídeo `n` de la lista, de `VIDEO_ACT1` a `VIDEO_PILLFIN` (en C) | Guarda su número de cuadros `g_videos_cuadros[n]` en `g_video_cuadros` y llama a `Video_Reproduce` con el nombre `g_videos_nombre[n]`. La llaman `Juego_HaceTransicion` (`src/Juego_Varios.c`), `Opciones_AbreVideos` y `Juego_MuestraInicio`. |
| `Video_PoneVuelo(n)` | Reproduce la llegada del vuelo al destino `n` (`DESTINO_`; en C) | Igual con los vídeos `VIDEO_NUPFIN` + `n` (`NUPFIN`, `MALFIN`, `ORACFIN`, `EDENFIN`, `AVERFIN`, `WILLFIN`, `VORFIN`, `PILLFIN`). La llama `Kain_MueveMurcielagos` antes de cargar el sitio. |
| `Video_PoneExtra(n)` | Reproduce el vídeo extra `n` (`EXTRA_`; en C) | Vídeos `VIDEO_PAN46` + `n` (`PAN46`, `ACTIVIS`, `LOGO`, `SKLOGO`), con su número de cuadros en otra tabla, `g_videos_extra_cuadros`. |
| `Video_Reproduce(nombre)` | Reproductor (en C) | Prepara el audio del CD con LIBSND (`SsInit`, `SsSetSerialAttr`, `SsSetSerialVol`), busca el archivo con `CdSearchFile` y usa LIBPRESS (MDEC) y LIBGPU. Descomprime cada cuadro en tiras de 24 × 240 unidades (16 píxeles de 24 bits) en una de dos zonas de 480 × 240, en (0, 0x100) y (0x1E0, 0x100), mientras muestra la otra. Se corta con X, START o SELECT (`0x940`). |
| `Video_AvisoTira` | Aviso de cada tira (en C) | Lo llama el MDEC al terminar una tira. La sube a la VRAM y pide la siguiente; con la última del cuadro cambia de zona. Antes repite `StCdInterrupt` si la librería no pudo guardar un sector del CD (`StCdIntrFlag`). |

Tablas de nombres: `g_videos_nombre` (del 0 al 17), `g_videos_vuelo_nombre` (del 18 al 25) y `g_videos_extra_nombre` (del 26 al 29). Están seguidas, pero son tres: el compilador escribe los textos de cada tabla del último al primero, y en el ejecutable van en ese orden por grupos (17 a 0, 25 a 18 y 29 a 26). 0 `ACT1`, 1 `ACT2`, 2 `ACT4`, 3 `ACT7`, 4 `ACT8`, 5 `ACT10`, 6 `ACT11`, 7 `ACT12`, 8 `ACT13`, 9 `ACT14`, 10 `ACT14B`, 11 `ACT15`, 12 `ACT15B`, 13 `ACT16`, 14 `ACT17`, 15 `ACT18`, 16 `TIMEA`, 17 `TIMEB`, 18 `NUPFIN`, 19 `MALFIN`, 20 `ORACFIN`, 21 `EDENFIN`, 22 `AVERFIN`, 23 `WILLFIN`, 24 `VORFIN`, 25 `PILLFIN`, 26 `PAN46`, 27 `ACTIVIS`, 28 `LOGO`, 29 `SKLOGO` (todos `\KAIN\<nombre>.STR;1`). En el código se llaman igual, con `VIDEO_` delante (`include/constantes.h`).

### Cuándo sale cada uno

`Juego_HaceTransicion(n)` oscurece la pantalla, pone el vídeo `n` y lleva a Kain a otro sitio (`g_transicion_mapa` y las tres tablas
que la siguen). Cada uno sale una sola vez (`g_videos_sin_ver`). La mayoría empiezan al pisar una casilla `CASILLA_VIDEO` + `n`; los
demás:

| `n` | Vídeo | Lleva a (mapa / sección) | Cuándo |
|---:|---|---|---|
| 0 | `ACT1` | 70 / 1 | al empezar una partida |
| 1 | `ACT2` | 6 / 11 | cuando muere Kain en el prólogo |
| 2 | `ACT4` | 63 / 0 | |
| 3 | `ACT7` | 23 / 45 | |
| 4 | `ACT8` | 29 / 22 | |
| 5 | `ACT10` | 5 / 20 (DeJoule y Bane) | al acabar la conversación del mapa 31, sección 0 |
| 6 | `ACT11` | 41 / 12 | |
| 7 | `ACT12` | 44 / 41 | en el mapa 41, sección 12, con el objeto 23 |
| 8 | `ACT13` | 47 / 48 | al desaparecer un personaje cuya `voz_fin` es 10000 |
| 9 | `ACT14` | 5 / 3 (Moebius) | |
| 10 | `ACT14B` | 5 / 15 | al caer Moebius, que vuelve a salir tras el falso Kain |
| 11 | `ACT15` | 5 / 10 (Mortanius) | |
| 12 | `ACT15B` | 5 / 12 (Unspoken) | al vencer a Mortanius |
| 13 | `ACT16` | 5 / 14 | al vencer al Unspoken |
| 14, 15 | `ACT17`, `ACT18` | los dos finales, con los créditos | según el último objeto que se coge (`g_final`; `Inventario_Da`) |
| 16 | `TIMEA` | 47 / 47 | al pisar una casilla `CASILLA_TIMEA` |
| 17 | `TIMEB` | 50 / 12 | al pisar una casilla `CASILLA_TIMEB` |

Los vuelos (`FORMA_MURCIELAGO`) tienen ocho destinos fijos (`DESTINO_`), además de las balizas. Los nombres de los vídeos dicen
cuáles son:

| `n` | Vídeo | Destino | Mapa / sección |
|---:|---|---|---|
| 0 | `NUPFIN` | Nupraptor | 1 / 31 |
| 1 | `MALFIN` | Malek | 20 / 52 |
| 2 | `ORACFIN` | el Oráculo | 23 / 42 |
| 3 | `EDENFIN` | Eden | 1 / 4 |
| 4 | `AVERFIN` | Avernus | 35 / 1 |
| 5 | `WILLFIN` | Willendorf | 1 / 66 |
| 6 | `VORFIN` | Vorador | 1 / 44 |
| 7 | `PILLFIN` | los Pilares | 63 / 0 |

**Número de cuadros de cada vídeo:** `g_videos_cuadros` tiene 18 valores, para los vídeos 0 a 17 (2284 el `ACT1`); `g_videos_vuelo_cuadros` tiene 8, para los vídeos 18 a 25 (548 el `PILLFIN`), y `g_videos_extra_cuadros` tiene 4, para los vídeos 26 a 29: `PAN46` 660, `ACTIVIS` 170, `LOGO` 168 y `SKLOGO` 226. **Confirmado:** `LOGO.STR` tiene exactamente 168 cuadros. Son los mismos en PAL. En Japón cambian `ACT8` (3224 en vez de 3305) y `ACT13` (597 en vez de 567), y en Evercade, `LOGO` (180). (Una versión anterior de este documento decía, por error, que los vídeos 26 a 29 leían un puntero en lugar de su número de cuadros.)

**La variable `copia` de `Video_AvisoTira`:** no se usa, y es la única así en todo el proyecto. Las 126 instrucciones salen iguales sin ella, pero el original reserva 8 bytes de pila que no toca. Un `RECT` ocupa justo 8, y con él la función sale idéntica.

- Se probaron antes unas 2300 formas escritas a mano y 19 000 al azar. Ninguna sin esa variable reserva los 8 bytes, y no es ninguno de los huecos que deja gcc ([COINCIDIR.md](COINCIDIR.md)).
- En el proyecto público `dezgeg/kula-world-decomp`, que reconstruye otro juego, la función equivalente (`StrCallback`) copia la tira en un `RECT` local, pide la siguiente y sube la copia al final. En Blood Omen la tira se sube al principio, así que la copia ya no hace falta; lo más probable es que su declaración se quedara.
- Es una conjetura, y así está marcada en el código (R36).

**Módulo de vídeo:** 0x8004F5BC-0x8004FDF4 es un solo archivo C (`src/Video.c`), porque sus funciones comparten variables leídas con `$gp` (`g_video_primera_tira`, `g_video_fin`, `g_video_cuadros`). `g_video_datos0` a `g_video_alto` tienen valor inicial: los cuatro búferes están en `g_bufer_pixeles` y `g_bufer_trabajo`.

`LOGO.STR` (comprobado con el archivo del disco; no va a git): 1695 sectores de 2336 bytes (subcabecera de sector incluida): 1470 de vídeo MDEC con 168 cuadros de 320×240, 211 de audio XA estéreo a 37800 Hz y 14 de otro tipo.

## Grabación del disco maestro (LOG.BAK)

`\KAIN\LOG.BAK`, junto a PILL.BIG, es el registro del programa de grabación: el disco se grabó el **13 de septiembre de 1996** con un Sony CDW-900E (4 unidades, velocidad 2×), 291.009 sectores, 38 entradas en la hoja de pistas. El 13/9/1996 encaja con las librerías del ejecutable (PsyQ 3.5, la cadena `$Id` más reciente es de mayo de 1996).
