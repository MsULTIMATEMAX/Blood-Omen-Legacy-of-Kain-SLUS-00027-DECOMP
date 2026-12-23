# Sprites .SHA / .SHD y CONCEPT.TIM (fase 5)

Comprobado con el PILL.BIG real.

## Contenedor .SHA / .SHD

Lo lee `Sprite_LeeAbierto(destino_pixeles, destino_fichas, tipo)` desde el búfer de 8 KB de PILL.BIG (`g_bufer_lectura`; posición en `g_leido`).

| Parte | Tamaño | Destino en memoria |
|---|---|---|
| `n`: número de cuadros | 4 | devuelto por la función |
| `d`: tamaño de los píxeles | 4 | `g_sprite_tamano` |
| La marca de cada cuadro, un byte, redondeado a múltiplo de 4 (solo `.SHA`) | `n` → múltiplo de 4 | según `tipo`: -2 → `g_kain_marcas`; -3 → la pila; 0 o más → `g_personajes_sprite + tipo × 0x23C` (con `n - 1` en `g_plantillas_cuadros` y `d` en `g_plantillas_bytes`); -1 → no hay |
| Paleta: 256 colores × 3 bytes (RGB) | 0x300 | `g_paleta_rgb` |
| Origen x, y | 2 + 2 | se resta de los bytes 6 y 7 de cada ficha |
| Fichas de cuadro | `n` × 8 | `destino_fichas` |
| Píxeles comprimidos | `d` | `destino_pixeles`; si no caben en el búfer, el resto se lee directamente con `Pill_LeeSectores` |

Ficha de cuadro (8 bytes):

| Posición | Contenido | Evidencia |
|---|---|---|
| +0 | posición del cuadro dentro de los píxeles | crece de un cuadro al siguiente y es menor que `d` en los 215 archivos |
| +4 | ancho (en píxeles, probablemente) | múltiplo de 16 en los 24.507 cuadros |
| +5 | alto (probablemente) | |
| +6, +7 | posición x, y (se le resta el origen al cargar) | `Sprite_LeeAbierto` |

Comprobación: `8 + extra + 0x300 + 4 + n × 8 + d` es exactamente el tamaño del archivo en los 200 `.SHA` (extra = `n` redondeado a 4) y en los 15 `.SHD` (extra = 0).
Los píxeles van comprimidos: ocupan unos 0,26 bytes por píxel (máximo 0,54).

## Compresión de los píxeles

Píxeles de **4 bits** (16 colores; el color 0 es transparente), comprimidos con un RLE de dos códigos:

| Bytes | Resultado |
|---|---|
| `00 n` | `n` bytes a 0x00 (2 × `n` píxeles transparentes) |
| `FF n` | `n` bytes a 0xFF (2 × `n` píxeles del color 15) |
| cualquier otro | se copia tal cual (2 píxeles; el de la izquierda en el nibble bajo) |

Se descomprime hasta tener `ancho × alto / 2` bytes.

| Función | Papel | Evidencia |
|---|---|---|
| `Sprite_SubeCuadro(base, ficha, ?, modo)` | Descomprime un cuadro con los dos códigos y lo sube a la VRAM con `LoadImage` en (832, 0) | `modo` 0: `ancho × alto / 2` bytes y ancho en VRAM `ancho / 4` (4 bits); otro: `ancho × alto` y `ancho / 2` (8 bits). Búfer `g_bufer_trabajo`. La llaman 11 funciones. |
| `Sprite_SubeCuadroCeros` | Igual pero solo con `00 n` | La usan los sprites que no son personajes: objetos del suelo (`Luz_Dibuja`), efectos (`Objeto_Dibuja`, `Plano_LateObjetivo`) y lo que se dibuja sobre Kain (`Hechizo_DibujaDetras`, `Hechizo_DibujaDelante`, `Hechizo_DibujaBeguile`). |

Comprobación con el PILL.BIG real: con el RLE de `00`/`FF` en 4 bits, **24.506 de los 24.507 cuadros consumen exactamente sus bytes comprimidos** y dan exactamente `ancho × alto / 2` bytes. El que falta es un cuadro de alto 0 (`CHAR0118.SHA`, cuadro 9).
- Tres cuadros de `CHAR0138.SHA` (0, 1 y 11) solo cuadran con 256 píxeles más de ancho (256, 256 y 272): el byte del ancho se queda corto. El juego lee el ancho como un byte, así que en el juego esos cuadros saldrían mal; puede que no se usen.
- Los cuadros convertidos a imagen se reconocen: `CHAR0000.SHA` es un personaje caminando con su sombra y `PSPELL00.SHD` es Kain lanzando un hechizo. Para verlos: `python3 tools/sha.py ruta/a/PILL.BIG CHAR0000.SHA build/char0000.png` (la imagen es del juego: no va a git).
- **La marca de cada cuadro** de los `.SHA` vale 0 (22.998 cuadros) o 1 (609): el 1 está en los cuadros en los que llega el golpe. La miran `Kain_Avanza` (`g_kain_marcas`) y `Objeto_Avanza` (`marcas` de su sprite).

## Paleta

Cada sprite usa los **colores 0-15** de la paleta de su archivo. Los demás son relleno: blanco (`f8f8f8`) o ceros. El color 15 es siempre `09 11 24` (azul oscuro): la sombra.

| Función | Papel | Evidencia |
|---|---|---|
| `Paleta_SubeConSombra(rect, ?, modo)` | Convierte los 256 colores RGB a 15 bits de la PlayStation (`r >> 3`, `g >> 3`, `b >> 3`) y los sube con `LoadClut` | El negro de un color que no es el 0 pasa a `0x0421` (en la PlayStation `0x0000` es transparente). Al color 15 y al 255 les pone el bit de semitransparencia (`0x8000`), salvo con `PALETA_SIN_SOMBRA`, que deja el 15 a cero. `modo` (`PALETA_`) dice qué otros colores lo llevan: ninguno, todos o, con la niebla, del 1 al 11. Si la fila está en x = 0, sube otra copia en x + 256 con todos los colores semitransparentes. |
| `Paleta_SubeAGrupo(n, ?, modo, grupo)` | Elige la fila de la paleta (256 × 1) | `GRUPO_KAIN`: (768, 208), más una copia sin sombra en (768, 209). `GRUPO_PERSONAJES`: (0, 240 + n). `GRUPO_CARTAS`, `GRUPO_HECHIZOS` y `GRUPO_LUCES`: (768, 0xD3 + n), (768, 0xDA + n) y (768, 0xE9 + n). |
| `Juego_PreparaPoligonos` | Pone la paleta en los polígonos | Kain: `clut` `0x3430` = (768, 208); 6 polígonos más con `0x3470` = (768, 209). Los 10 huecos de personajes (tabla `g_personajes_sprite`, 0x23C bytes por hueco): `0x3C00 + 0x40 × n` = (0, 240 + n). |

Como la fila de la paleta se sube en la misma x que usa el polígono, un sprite de 4 bits usa sus 16 primeras entradas. `KAINWOLF.SHA` es oscuro de verdad: sus 16 colores van del negro al gris, con algún rojo y marrón.

| Archivos | Cantidad | Cargador |
|---|---|---|
| `CHARnnnn.SHA` | 196 | `Sprite_CargaPersonaje` |
| `KAINWOLF.SHA`, `DISGUISE.SHA`, `MIST.SHA`, `WKAIN.SHA` | 4 | `Sprite_LeeKain` |
| `PSPELLnn.SHD` | 15 | `Sprite_LeeConjuro` (`tipo` = -1; el número sale de los campos +0x7C y +0x86 de `g_kain`) |

## Los demás archivos de dibujos

Sale del código que los lee; no está comprobado con los archivos.

| Archivos | Qué llevan | Función |
|---|---|---|
| `.SDR` (204) | Lo mismo que un `.SHD`: hechizos, luces (`EFF000nn`), cartas (`PCARDnn`, `SCARDnn`)... | `Sprite_LeeAbierto` con `tipo` = -1 |
| `.SDT` (2) | `n`, `d`, paleta, fichas y píxeles, sin origen | `Sprite_CargaEntero` (`MAPGLOW`) |
| `.SDP` (4) | `n`, `d`, paleta, `n` fichas de 0x308 bytes y píxeles. Cada ficha trae su propia paleta de 256 colores y, detrás, la posición, el ancho y el alto del cuadro (`Imagen`) | `Sprite_LeeConPaletas` (`ST_ITEMS`, `STATOBJS`) y `Sprite_CargaConPaletas` (`VIDEOS`) |
| `VORTITEM.ALL` | Un `.SDP` con los dibujos del inventario y tres `.SDT` con sus iconos (objetos, equipo y hechizos) | `Inventario_CargaIconos` |
| `VORTOUT.ALL` | Cuatro `.SDT`: los golpes, la sangre, la salpicadura y el tramo de energía del marcador | `Marcador_CargaPartes` |
| `VORTTIM.ALL` y `GAM.ALL` | Cuatro y dos imágenes TIM | `Inventario_CargaImagenes` y `Marcador_CargaImagenes` |

## CONCEPT.TIM

- TIM estándar de 24 bits (modo 3), sin paleta, 320 × 240 píxeles, que va a la VRAM en x = 960.
- Lo carga `Pantalla_MuestraFija(n)` (en C, `src/Pantalla_MuestraFija.c`): pantallas fijas `ATRACTNS.TIM`, `FEATURE.TIM`, `CONCEPT.TIM` y `KAINLOG2.TIM` (`FIJA_`). Llama a `Imagen_Lee` (lector de TIM, tipo `ImagenTIM`) y sube la imagen a (0, 0), 480 × 240.
- `Juego_CargaInicio` (en C) sube del mismo modo `STARTUP3.TIM` (320 × 72 en (0, 256)) y `STARTUP2.TIM` (320 × 240 en (320, 256)).
- Imágenes de los menús (en C): los avisos `ERROR_1.TIM` a `ERROR_14.TIM` (`Partida_MuestraAviso`), el menú de las tarjetas de memoria `SLOTSTUF.TIM` y `WAITING.TIM` con los fondos `NEWLOAD.TIM`, `NEWSAVE.TIM` y `NEWDEL.TIM` (`Partida_DibujaMenu`), el de opciones `HIOPTION.TIM` y `LOOPTION.TIM` (`Opciones_CargaMenu`) y el del volumen `HIVOLUME.TIM` y `LOVOLUME.TIM` (`Opciones_CargaVolumen`).
- Imágenes de los créditos (`Creditos_CargaFondo`, en C): las letras `CRDSMALL.TIM` y `CRDLARGE.TIM`, los fondos `CRDBK000.TIM` a `CRDBK009.TIM` y, al acabar la partida, `VICTORY1.TIM`, `VICTORY2.TIM` o `GAMEOVER.TIM`.
- **La comprobación de `Imagen_CompruebaConcept`** (desde `Imagen_Lee`) es la de esta imagen:
  - la suma de los bytes del nombre debe ser 0x324 (`"CONCEPT.TIM"` suma 0x324; `FEATURE.TIM` también);
  - las palabras de 32 bits de los primeros 0x1C200 bytes de píxeles (tras la cabecera TIM de 0x14 bytes) deben sumar 0xC1DA95E0, y lo hacen con el `CONCEPT.TIM` real.
  - Si las dos se cumplen, pone `g_concept_intacto = 1`.
  - Para qué: Kain empieza la partida con `FORMA_PROLOGO` y, cuando muere en ella, `Kain_PoneValoresIniciales` solo lo pasa a `FORMA_ESPADA` (vampiro) si la marca vale 1. Con la imagen cambiada se quedaría como estaba. Parece una protección contra copias retocadas.
