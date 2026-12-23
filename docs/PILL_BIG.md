# PILL.BIG (fase 5)

Archivo contenedor del disco con los recursos del juego (los `.TIM` y otros) buscados por nombre.
El formato y el hash salen del ejecutable y están **confirmados con el PILL.BIG real** (en el disco: `\KAIN\PILL.BIG`, 113.647.616 bytes).
Para listar tu copia: `python3 tools/pill.py ruta/a/PILL.BIG > build/pill.tsv` (la lista describe datos del juego: no va a git).
Los nombres de las funciones son nuestros, puestos por lo que hace cada una (`docs/NOMBRES.md`): en el ejecutable no hay ninguno.

## Formato (deducido de las rutinas)

| Posición | Tamaño | Contenido |
|---|---|---|
| 0 | 4 | `n`: número de entradas |
| 4 | (n + 1) × 12 | Índice: una entrada de 12 bytes por archivo (la entrada extra `n` también se lee) |

Entrada del índice (12 bytes; en memoria en `g_pill_indice`):

| Posición | Contenido | Evidencia |
|---|---|---|
| +0 | hash del nombre | `Pill_PideArchivo` y `Pill_CargaArchivo` lo comparan con `Pill_HashNombre(nombre)` |
| +4 | tamaño en bytes | se redondea a sectores con `(tamaño + 0x7FF)` |
| +8 | posición dentro de PILL.BIG | se usa con el tamaño para pedir la lectura |

## Comprobación con el archivo real

- 2321 entradas; el índice ocupa exactamente `4 + (2321 + 1) × 12` bytes y la entrada extra del final está toda a cero (marca de fin).
- Los datos empiezan en 28672 (sector 14). Todas las posiciones son múltiplos de 2048, sin solapes; los huecos (menos de 2048 bytes) son relleno.
- Ningún hash se repite.
- Los nombres se guardan con el prefijo `GAME/` (el de `Pill_BuscaArchivo`): 82 nombres que aparecen en el ejecutable están en el índice con `GAME/` delante y ninguno sin él.
- Probando las variantes numéricas de esos nombres, 1568 de las 2321 entradas tienen nombre: CTM 500, FAG 412, SHA 200, TIM 184, SDR 181, VAG 67, SHD 15, ALL 4, SDP 3, CMP 1, SDT 1.
- Los primeros bytes confirman los nombres: los 184 `.TIM` empiezan por `10 00 00 00` (cabecera TIM) y 56 de los 67 `.VAG` por `VAGp`. Los otros 11 son `SONG00.VAG`-`SONG10.VAG` (canciones de 0,8 a 2,2 MB): empiezan por `00 02 00 00`, igual que la mayoría de los `.FAG`.
- 753 entradas siguen sin nombre solo con el ejecutable. Con listas externas de nombres (por ejemplo `realnames.json` de la herramienta ToolsOmen; `python3 tools/pill.py PILL.BIG disks/SLUS_000.27 lista.json`) se llega a **2311 de 2321**: solo se acepta un nombre si `GAME/` + nombre da su hash. Los 2910 nombres de `realnames.json` cuadran con nuestro hash, lo que confirma el hash por un camino independiente. Las listas no van a git.
- Tipos con todos los nombres: CMP 586 (mapas, `docs/MAPAS.md`), CTM 500, FAG 412, SHA 223, TIM 217, SDR 204, VAG 77, SHD 43, VAE 39, ALL 4, SDP 4, SDT 2.

## Hash del nombre: `Pill_HashNombre`

1. Recorre el nombre de 4 en 4 caracteres; al llegar al final rellena con ceros.
2. Minúsculas a mayúsculas (`c - 'a' < 26` → `c & 0xDF`); `\` y `/` pasan a `:`.
3. Cada grupo se junta en una palabra de 32 bits (primer carácter en el byte bajo).
4. El hash es el XOR de todas las palabras.

Ejemplo: `"AB"` → `0x00004241`. En `src/Pill.c`, cada grupo de 4 lo calcula `Pill_HashGrupo`, una función `inline` que el original también tiene suelta. Por eso la palabra pasa por la memoria (`&word`).

## Rutinas

| Función | Papel | Evidencia |
|---|---|---|
| `Pill_Abre` | Abre PILL.BIG y lee su índice (en C) | `main` la llama al arrancar con `"pill.big"`, pero ese argumento no se usa: busca la ruta fija `\KAIN\PILL.BIG;1` con `CdSearchFile`. Guarda en `g_pill_inicio` la posición en bytes del archivo en el disco (minuto × 0x8CA000 + segundo × 0x25800 + sector × 0x800, desde BCD). Instala `Pill_AvisoOrden` con `CdSyncCallback`. Vacía el estado de las 16 peticiones de lectura (tabla `g_peticiones`, 0x1C bytes cada una; el estado está en +0xC, es decir 0x800B57C4 para la primera). Lee 4 bytes en `g_pill_entradas` (`n`) y `(n + 1) × 12` bytes en `g_pill_indice` (índice). Devuelve 1 si encuentra el archivo y 0 si no. |
| `Pill_LeeSeguido` | Lectura secuencial desde el principio de PILL.BIG (en C) | **Fallo del original:** no descuenta lo que saca del búfer antes de pedir otro bloque, y sigue copiando los bytes de detrás. `Pill_Abre` la llama dos veces al arrancar: el número de entradas sale bien, pero del índice (27 864 bytes) copia 36 052, y en `g_pill_indice` caben 33 600 (2800 entradas). Los 2452 últimos caen en `g_modo_efectos`, `g_sprite_fondo`, `g_velo` y el principio de `g_audio_trozo`, que se preparan después: no se nota. Copia desde un búfer de 8 KB (`g_bufer_lectura`; posición en `g_pill_leido`). Al vaciarse pide el siguiente bloque de 0x2000 bytes (número en `g_pill_bloque`) con `Pill_PideLectura` y espera con `Pill_AvanzaPeticion` a que su petición termine. |
| `Pill_LeeSectores(sectores, buf, modo)` | Lee del CD con reintentos (en C) | `CdRead` + `CdReadSync`; si falla, reposiciona el lector con `CdControlB(CdlSeekP, g_peticiones[actual].pos)` y lo reintenta. Tras 2 fallos, error fatal (`Pill_ErrorFatal`). |
| `Pill_PideLectura(pos, destino, sectores, aviso)` | Pide una lectura al CD (en C) | Usa `g_pill_inicio` (inicio de PILL.BIG) y devuelve el número de petición (índice en `g_peticiones`). Pasa la posición a minuto, segundo y sector en BCD. |
| `Pill_AvanzaPeticion` | Hace avanzar la petición actual, sin esperar | Estados: 1 pedida, 2 moviendo el lector (`CdlSeekP`), 3 leyendo, 0 terminada, 4 fallo (se vuelve a pedir). Al terminar llama a `aviso(tamaño)`. |
| `Pill_HaTerminado(n)` | ¿Ha terminado la petición `n`? (en C) | `g_peticiones[n].estado == 0`, tras atender las lecturas pendientes con `Pill_AvanzaPeticion`. |
| `Pill_CargaArchivo` | Carga un archivo de PILL.BIG por nombre | Calcula el hash, busca la entrada en el índice y lee tamaño y posición. Hace `CdSync` al principio. La usan los mapas, los efectos de sonido, el inventario y el marcador. |
| `Pill_PideArchivo` | Variante de la anterior, sin esperar (en C) | Misma búsqueda en el índice. Pide la lectura con `Pill_PideLectura` y devuelve el número de petición; guarda el tamaño en `g_pill_tamano` y en la petición (+0x14). Nadie la llama. |
| `Pill_BuscaArchivo` | (en C) Como la anterior pero añade el prefijo `GAME/` al nombre | `strcat` sobre una copia de `"GAME/"` y el mismo cálculo de hash, metido dentro. La usan los sprites (`Sprite_AbreArchivo` y otras) y `Audio_Empieza`. |
| `Imagen_Carga` | Carga una imagen TIM por nombre | Recibe los nombres `BIGSPELS.TIM`, `POWERUP.TIM`... (por ejemplo desde `Juego_Ejecuta`) y otros 8 argumentos (posiciones en VRAM). |

**Cómo sabe que una lectura ha terminado:** `Pill_PideLectura` escribe `0xADE00EDA` en la última palabra del destino. Mientras siga ahí, los datos no han llegado; cuando cambia, `Pill_AvanzaPeticion` da la petición por terminada.

## Otros hallazgos
- `Imagen_CompruebaConcept` no busca archivos: si los bytes de un nombre suman 0x324 (con `Imagen_SumaNombre`) y las palabras de un bloque de 0x1C200 bytes suman 0xC1DA95E0, pone `g_concept_intacto = 1`. Es la comprobación de que `CONCEPT.TIM` no está modificado: ver `docs/SPRITES.md`.
- Los vídeos no están en PILL.BIG: se buscan por ruta propia (`\KAIN\ACT8.STR;1`, `\KAIN\TIMEA.STR;1`...).

## Pendiente
- Nombres de las 10 entradas que quedan.
- Para qué son los 39 `.VAE`: el ejecutable no pide ninguno. Los demás formatos están en `docs/SPRITES.md`, `docs/MAPAS.md` y `docs/AUDIO.md`.
