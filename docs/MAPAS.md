# Mapas .CMP y texturas de casillas .CTM (fase 6)

Comprobado con el PILL.BIG real.

## Compresión LZSS

`Lzss_Descomprime(src, tamaño, dst)` (en C, `src/Lzss.c`) es el descompresor LZSS clásico de Haruhiko Okumura:
- ventana de 4096 bytes (`g_lzss_ventana`) llena de espacios (0x20) en sus primeras 0xFEE posiciones, y escritura desde 0xFEE;
- un byte de banderas por cada 8 operaciones: 1 = byte literal; 0 = referencia de 2 bytes, con 12 bits de posición en la ventana y 4 de longitud (+3 bytes);
- se para al leer `tamaño` bytes.

La llaman `Mapa_CargaSeccion` y `Mapa_CargaTextura`.

## Archivos

Tanto `.CTM` como `.CMP` empiezan con 4 bytes que valen el tamaño del archivo menos 4, seguidos de los datos comprimidos con LZSS.

| Tipo | Cantidad | Al descomprimir | Comprobación |
|---|---|---|---|
| `GRPnnnnn.CTM` | 500 | un TIM de 8 bits (textura de casillas) | los 500 empiezan por `10 00 00 00` |
| `Mnnnnnnn.CMP` | 586 | el mapa (la estructura `Mapa`, más abajo) | los 586 tienen bien el tamaño y se descomprimen |

## Carga de zonas

`Mapa_CargaSeccion(mapa, sección, modo, música)` (en C, `src/Mapa_CargaSeccion.c`) carga una zona. La llaman 10 funciones. `modo` es `CARGA_NORMAL` (lo que cambia), `CARGA_TEXTURAS` (y todas las texturas otra vez) o `CARGA_TODO` (y la sección, aunque sea la que ya hay). `música` es `CANCION_SI_CAMBIA`, `CANCION_SIEMPRE` (la empieza aunque sea la misma) o `CANCION_APUNTA` (solo la apunta).
- El `.CMP` se descomprime directamente encima de `g_mapa`: es una sola estructura (ver más abajo).
- Guarda el mapa en `g_num_mapa` y la sección en `g_seccion`: el mapa y la sección actuales.
- Forma el nombre a partir de la plantilla `GAME/M0000000.CMP` : `M` + `0` + mapa en 4 cifras + sección en 2 cifras. Comprobado con los 586 mapas de PILL.BIG: 56 mapas distintos, el 1 con 40 secciones entre la 1 y la 78.
- En el mapa 1 marca la sección como visitada en la tabla de bytes `g_secciones_vistas` (probablemente el registro de zonas exploradas del mapa del mundo).
- Cambia de búfer de dibujo y detiene el audio en streaming si suena.
- `Mapa_PasaAVecina(dx, dy)` (en C) pasa a la sección vecina: las secciones de un mapa forman una cuadrícula de 10 de ancho (sección = fila × 10 + columna).
- `Mapa_CargaTextura(nombre, ...)` (en C, `src/Imagen_Lee.c`; la llama `Mapa_CargaSeccion`) carga una textura de casillas:
  1. clasifica el nombre en 4 grupos con `strcmp`: 1 = `GRP00043`, `GRP00044`; 2 = `GRP00034`; 3 = `GRP00124` a `GRP00128`; 4 = `GRP00079` a `GRP00081`;
  2. lo carga de PILL.BIG (prefijo `GAME/`), lo descomprime con el LZSS en `g_bufer_trabajo` (el tamaño comprimido sale de `g_pill_tamano`, el tamaño del último archivo leído) y recorre los 256 colores de la paleta del TIM;
  3. pone el bit de semitransparencia (0x8000) a ciertos colores: `0x1041` en todas; grupo 1: `0x35AD`; grupo 2: `0x0D61`, `0x25E7`, `0x19A4`, `0x0D21`; grupo 3: los colores 224 a 255; grupo 4: los colores 238 a 255 (probablemente agua y efectos parecidos, sin confirmar);
  4. sube la paleta y la imagen con `LoadClut` y `LoadTPage`.

Referencia externa (solo para leer: licencia GPL, no se copia nada): la herramienta BloodPill de Pavel Timofeyev describe los mismos formatos y la estructura de los mapas (`mapfile.h`). Sirve de guía para identificar en el ejecutable las estructuras de mapa, pero cada dato hay que comprobarlo con el código del juego.

## El formato del `.CMP`

Una vez descomprimido ocupa 0xF860 bytes y es la estructura `Mapa` de `include/variables.h`, que está en `g_mapa`
(0x800B86A8). Los tipos de cada tabla (`Objeto`, `Zona`, `Regla`...) están en el mismo archivo, campo a campo.

| Desde | Campo | Tamaño | Qué es | Quién lo usa |
|---|---|---|---|---|
| 0x0000 | `texturas` | 8 × 2 | número de `GRPnnnnn.CTM` de cada página de texturas (-1, ninguno) | `Mapa_CargaSeccion` |
| 0x0010 | `giros` | 8 × 8 | dos tramos de colores de cada paleta que van rotando, y cada cuánto | `Paleta_GiraTramo` |
| 0x0050 | `personajes` | 10 | sprite de cada plantilla (0xFF, ninguno) | `Sprite_CargaPersonajes` |
| 0x005C | `plantillas` | 10 × 0xA4 | de aquí se copian los que aparecen durante el juego | `Objeto_CreaDePlantilla` |
| 0x06C4 | `objetos` | 32 × 0xA4 | los personajes y objetos de la sección | `Objeto_AvanzaTodos` |
| 0x1B44 | `hojas` | 8 × 32 × 8 | dibujos sueltos de cada página: sitio y medidas | `Mapa_DibujaAltas` |
| 0x2344 | `relojes` | 100 × 0x18 | casillas que cambian solas cada cierto tiempo | `Senal_AvanzaRelojes` |
| 0x2CA4 | `reglas` | 20 × 12 | casillas que cambian el mapa: puertas y resortes | `Regla_Aplica` |
| 0x2D94 | `condiciones` | 8 × 4 | señales que tienen que cumplirse a la vez... | `Senal_CompruebaFinal` |
| 0x2DB4 | `senal_final` | 2 | ...y la que se enciende entonces | `Senal_CompruebaFinal` |
| 0x2DB8 | `zonas` | 255 × 0x1C | bloques que se empujan, se rompen o guardan cosas | `Zona_Dibuja` |
| 0x499C | `suelo` | 80 × 80 × 2 | la textura del suelo de cada casilla (-1, ninguna) | `Mapa_DibujaBajas` |
| 0x7B9C | `dibujos` | 80 × 80 × 2 | lo que va encima (-1, nada) | `Mapa_DibujaAltas` |
| 0xAD9C | `tipos` | 80 × 80 | qué hace cada casilla (tabla de abajo) | `Kain_PruebaCasilla` |
| 0xC69C | `especiales` | 255 × 16 | las casillas especiales | `Casilla_Activa` |
| 0xD68C | `especial` | 80 × 80 | número de la especial de cada casilla (0xFF, ninguna) | `Casilla_Activa` |
| 0xEF8C | `tesoros` | 4 | objetos que dan las recogidas de `RECOGIDA_TESORO` a `RECOGIDA_TESORO3`; para el cuarto no hay ninguna | `Inventario_RecogeDelSuelo` |
| 0xEF90 | `recogidas` | 50 × 12 | los objetos del suelo | `Escena_ApuntaRecogidas` |
| 0xF330 | `casillas_azar` | 6 × 4 | sitios a los que se salta al azar | `Objeto_PoneAlAzar` |
| 0xF348 | `luces_dibujos` | 8 × 2 | número de `EFF000nn.SDR` de cada clase de luz | `Sprite_CargaEfectos`, `Luz_Dibuja` |
| 0xF358 | `luces` | 64 × 0x14 | las luces: sitio, tamaño, color y parpadeo | `Luz_Ilumina` |
| 0xF859 | `interior` | 1 | si no es 0, está bajo techo: ni llueve ni se puede volar ni usar LITENING, el trueno suena más bajo y la luz no sigue al reloj | `Particula_MueveTiempo` |
| 0xF85A | `luz_r`, `luz_g`, `luz_b` | 3 | el color de la luz del mapa | `Luz_Rellena` |
| 0xF85D | `musica` | 1 | su canción | `Audio_Empieza` |
| 0xF85E | `particulas` | 1 | lo que cae del cielo (`TIEMPO_`) | `Particula_PreparaTiempo` |

Los tramos que no usa nadie son 0x2DB6 (2 bytes), 0xF1E8 (0x148) y 0xF858 (1). Que todo es una estructura se sabe,
además, porque el código pasa de una tabla a otra sumando a la misma dirección (`Zona_Dibuja`, `Zona_AbreHechas`).

### El dibujo de cada casilla

`suelo` y `dibujos` son `[x][y]`, 16 bits por casilla:

- **Suelo:** `valor >> 6` es la página de texturas (`g_huecos_pagina`, paleta `g_huecos_clut`); `valor & 7`, la columna, y
  `(valor & 0x3F) >> 3`, la fila, en trozos de 32 × 32 píxeles.
- **Encima, con el bit 0x8000:** un dibujo suelto: página `(valor & 0x3FF) >> 6` y número `valor & 0x1F` en `hojas`.
- **Encima, sin él:** una textura como las del suelo, con `valor & 0x3FF`, y además:

| Bit | Qué significa | Dónde |
|---|---|---|
| 0x0400 | los proyectiles chocan | `Efecto_ChocaEnPunto` |
| 0x0800 | un cuadro negro, sin textura | `Mapa_DibujaBajas` |
| 0x1000 | casilla alta: se dibuja con las que tiene encima, hasta la primera con alguno de los bits 0x7000 | `Mapa_DibujaAltas` |
| 0x2000 | en la capa de más arriba | `Mapa_DibujaBajas` |
| 0x4000 | en una capa intermedia | `Mapa_DibujaBajas` |

`Plano_DibujaZona` (`src/Plano_DibujaZona.c`) dibuja lo mismo en pequeño, 30 × 30 casillas.

### Qué hace cada tipo de casilla

`Kain_PruebaCasilla` dice si Kain puede entrar; `Kain_PisaSuelo` y `Kain_SufreSuelo`, lo que le pasa dentro (las tres en
`src/Kain_Movimiento.c`). Los nombres son los de `include/constantes.h`, con `CASILLA_` delante.

| Tipo | Nombre | Qué hace |
|---:|---|---|
| 0 | `LIBRE` | nada |
| 1 | `PARED` | no deja pasar |
| 2 | `AGUA` | quita 10; la niebla no lo nota |
| 3 | `QUEMA` | quita 30, también a la niebla |
| 4 | `HIERE` | quita 10; no lo notan la niebla ni el lobo mientras salta |
| 5 | `RECHAZA` | empuja hacia atrás y quita 5; se puede saltar por encima |
| 6 | `TRASLADA_HIERE` | quita 10 y lleva a una de las `casillas_azar` |
| 7 | `VUELO_PILARES` | vuelo a los Pilares, una sola vez |
| 8 | `PARED_BAJA` | pared, pero se puede saltar por encima |
| 9 | `TRASLADA` | lleva a una de las `casillas_azar` |
| 10 | `REJA_BAJA` | pared, salvo para la niebla; se puede saltar por encima |
| 11 | `CHARCO` | quita 5 al andar |
| 12 | `REJA` | pared, salvo para la niebla |
| 13 | `ALTAR` | ofrece vida a cambio de un objeto (`Kain_OfreceEnAltar`) |
| 14 | `FUENTE` | bebe de una fuente de sangre (`Kain_AgarraFuente`) |
| 15 | `MANCHA` | la que deja PUTRESCE (`Efecto_PreparaMancha`) |
| 16 | `ATRAPA_NIEBLA` | la niebla se queda parada en su centro |
| 17, 18 | `TIMEA`, `TIMEB` | ese vídeo y otra sección (`Juego_HaceTransicion`; [VIDEO.md](VIDEO.md)) |
| 19 | `RESBALA` | resbala |
| 20 a 43 | `EMPUJA` | empuja en una de 8 direcciones, con 3 fuerzas |
| 44 | `GUARDAR` | sitio para guardar la partida |
| 45 | `BALIZA` | baliza de murciélago: queda apuntada para viajar (caben 25) |
| 46 a 61 | `VIDEO` | un vídeo y otra sección, como 17 y 18 |
| 62 | `VUELO_MAPA5` | vuelo al mapa 5, sección 24, una sola vez |
| 80 | `ZONA` | pared; activa además la zona de delante. La pone el juego (`Zona_MarcaTodas`) |

### La luz de cada casilla

No viene en el archivo: son tres mapas de bytes de 81 por fila, rojo `g_luz_roja`, verde `g_luz_verde` y azul `g_luz_azul`, de 0
a 31. `Luz_Ilumina` (`src/Luz_Ilumina.c`) la sube en un rectángulo o en un haz, y nunca la baja; `Luz_PoneEnPoligono` la pone
en cada polígono.

### Casillas especiales

Lo que hace cada una está en `Casilla_Activa` y lo dice su `tipo`:

| Tipo | `ESPECIAL_` | Qué hace |
|---:|---|---|
| 1 | `VIAJE` | lleva a otro sitio |
| 3 | `VOZ` | dice una voz o enseña una imagen `VPxxxx.TIM`, solo la primera vez salvo que se pulse un botón |
| 4 | `REGLA` | aplica una regla de `reglas`, que cambia el dibujo de una casilla |
| 5 | `VIAJE_TRUCO` | como `VIAJE`, pero solo después del truco de los vídeos ([JUEGO.md](JUEGO.md)) |
| 6 | `VIAJE_DESTELLO` | como `VIAJE`, después de un destello |
| 7 | `IMAGEN` | como `VOZ`, con una imagen `MVP0xxxx.TIM` |

## El mapa de secciones que ve el jugador

`Plano_Prepara` carga `MAPNEW0.TIM` y `MAPNEW1.TIM`, y `Plano_TapaDesconocidas` (`src/Plano_TapaDesconocidas.c`) tapa encima lo que Kain no conoce. Es una cuadrícula de 10 × 9 secciones de 50 × 50 píxeles que empieza en (42, 20), en dos mitades de la VRAM: las filas 0 a 3 en (0, 0x100) y las 4 a 8 en (0x200, 0x100). `g_secciones_vistas` dice cuáles se conocen. Los bordes de lo tapado son irregulares: una franja de 1 a 10 píxeles que cambia línea a línea, con un poco de azar.

`Plano_Muestra` (`src/Plano_Muestra.c`) enseña los mapas: `PLANO_ZONA`, el de la zona en pequeño; `PLANO_VIAJE`, el de secciones para elegir un sitio al que viajar; `PLANO_SECCIONES`, el mismo para mirar.
