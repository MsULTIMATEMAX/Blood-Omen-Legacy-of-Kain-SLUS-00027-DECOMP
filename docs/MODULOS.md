# Los archivos de `src/`

Cómo se llaman, cuáles tienen varias funciones y qué prueba hay de que esas funciones estaban juntas en el original.

## Cómo se llaman

El ejecutable no trae los nombres de los archivos del juego: los hemos puesto en este proyecto, como los de las
funciones ([NOMBRES.md](NOMBRES.md)).

- **Con una sola función, se llama como ella:** `Kain_Destella` está en `src/Kain_Destella.c`.
- **Con varias, `Prefijo_Tema.c`:** el prefijo de la mayoría de sus funciones y de qué tratan (`src/Kain_Veneno.c`). Si tiene
  todas las de su prefijo, o casi, basta el prefijo (`src/Video.c`).

- **Los que solo tienen datos** (`Hechizo_Reglas.c`, `Kain_Dano.c`, `Batalla_Reglas.c`,
  `Malek_Disparos.c`, `Juego_Direcciones.c`, `Juego_Signos.c`, `Recogida_Salto.c`, `Zona_Despedida.c`,
  `Kain_Cuadros.c`, `Objeto_Cuadros.c`,
  `Escena_Tablas.c`, `Escena_Cuentas.c`, `Sprite_Tablas.c`, `Marcador_Partes.c`, `Hechizo_Cuadros.c`,
  `Juego_Transiciones.c`, `Partida_Avisos.c`, `Partida_Archivos.c`, `Sprite_Cargados.c`):
  tablas que no se sabe en qué archivo estaban. También son `Prefijo_Tema.c`.
  Con `#define SOLO_DATOS`, `tools/cc.sh` los compila con `-G0`. En el ejecutable, las tablas de hasta 8 bytes de esta zona van
  seguidas con las grandes, y con `-G8` se irían a `.sdata`: es una señal de que en el original se compilaron aparte.
  Desde 0x8008A55C, las tablas siguen el orden del código que las usa: ahí, las que caben están en su propio archivo
  (`Inventario_Menu.c`, `Particula_Sangre.c`, `Sprite_Lectura.c`, `Plano_DibujaParte.c`, `Video.c`, `Sonido.c`, `Reloj_PoneColorLuz.c`,
  `Partida_LeeNombre.c` y `Creditos.c`). Antes de esa
  dirección están mezcladas.
- **`Juego_Variables.c`** también tiene solo datos: las 344 variables sueltas con valor inicial (0x800A7BF0-0x800A7EC3). Ninguna
  función las lee con `$gp`, así que estaban en un archivo aparte.

Dos funciones comparten archivo solo si hay una prueba de que estaban juntas en el original, y si la hay, siempre lo
comparten. Sin prueba, cada una va en el suyo, aunque vayan seguidas y traten de lo mismo. El orden en el ejecutable está
en `config/main.yaml`.

## Cómo se sabe

El enlazador deja seguido el código de cada archivo. Por eso cada prueba ata a dos funciones y también a todas las que
hay entre ellas:

1. **Una función copiada dentro de otra (`inline`).** gcc 2.6 deja la función suelta y además la mete en las que la
   llaman, pero solo si están en el mismo archivo. Muchas de esas funciones sueltas no las llama ya nadie: eso las delata.
2. **Una variable leída con `$gp`.** El ensamblador de Sony (ASPSX) solo usa `$gp` (`%gp_rel`) con variables del propio
   archivo. Dos funciones que leen así la misma variable iban juntas.
3. **Una constante para dos funciones.** gcc guarda una sola copia de cada cadena o tabla local por archivo. Al revés
   también sirve: `POWERUP.TIM` está guardada siete veces, así que las funciones que la leen eran de siete archivos
   distintos.
4. **Los datos en otro orden que el código.** El enlazador pone los datos de los archivos en el mismo orden que su
   código. Si los de una función (cadenas, tablas o variables con valor inicial) van antes que los de otra anterior, eran
   del mismo archivo. Pasa a menudo, porque gcc escribe primero las cadenas y tablas de todas las funciones de un archivo,
   y después todas sus tablas de saltos.
5. **Un hueco de 4 bytes delante de una tabla de saltos.** gcc alinea esas tablas a 8 bytes, contados desde el principio
   de los datos de su archivo. Si delante hay un hueco, la tabla no es lo primero de su archivo, y lo que hay justo antes
   del hueco es del mismo.

`python3 tools/modulo.py revisa` busca estas pruebas en todo el juego, y no queda ningún archivo por juntar.

## Los que tienen varias funciones

`python3 tools/modulo.py tabla` pone al día la tabla. Las pruebas son las justas para atar de la primera función a la
última; puede haber más. El tramo es el demostrado: el archivo original podía empezar antes o acabar después. Lo que es
cada archivo se escribe aquí, y la herramienta lo copia en la cabecera del archivo.

| Archivo | Tramo | Funciones | Qué es | Prueba |
|---|---|---:|---|---|
| `src/Juego_Varios.c` | 0x800147E8-0x80015888 | 12 | preparar los gráficos, pasar de una parte de la historia a otra, los altares y el audio de cada vuelta | `Juego_ReparteBuferes` copiada en `Juego_PreparaGraficos`; los datos de `Imagen_CompruebaConcept` (0x800A7BDC) van antes que los de `Kain_OfreceEnAltar` (0x800A7BE0) |
| `src/Pantalla_Buferes.c` | 0x80015960-0x80015E34 | 3 | los dos búferes de dibujo | `Pantalla_PreparaBufer` copiada en `Pantalla_PreparaBuferes` |
| `src/Sprite_Personajes.c` | 0x800197A4-0x8001AAF8 | 18 | cargar los sprites de los personajes, de los efectos y de Kain, la pantalla de carga y las paletas que cambian solas | los datos de `Pantalla_PreparaCarga` (0x80010124) van antes que los de `Mapa_MiraTeleport` (0x80010148) |
| `src/Inventario_Menu.c` | 0x8001B8C0-0x8001D170 | 10 | el menú del inventario | `g_inventario_voz` con `$gp` en `Inventario_Abre` y `Inventario_AbreEquipo` |
| `src/Sprite_Lectura.c` | 0x8001F014-0x8002158C | 22 | la carga de los sprites ([SPRITES.md](SPRITES.md)) | `Paleta_Sube` copiada en `Marcador_CargaPartes`; `g_leido` con `$gp` en `Sprite_LeeBytes` y `Sprite_CargaHechizo` |
| `src/Kain_Movimiento.c` | 0x80026590-0x8002B6FC | 31 | Kain en el mapa: el mando, las casillas especiales, las señales, la cámara, el suelo, moverse, saltar y golpear | `Kain_EmpiezaDestello` copiada en `Kain_SufreSuelo`; los datos de `Kain_Mueve` (0x800107A4) van antes que los de `Casilla_Activa` (0x8001080C) |
| `src/Objeto_Movimiento.c` | 0x8002D308-0x80030494 | 20 | los personajes del mapa: moverse, elegir a dónde ir y atacar. `Objeto_Avanza` lleva a cada uno y llama a las demás | el mismo dato (0x80010D98) en `Objeto_DaPaso` y `Objeto_AcechaEnZona`; los datos de `Objeto_GolpeaDelante` (0x80010DF8) van antes que los de `Objeto_Avanza` (0x80010E08) |
| `src/Objeto_Apariciones.c` | 0x80030DE8-0x80032098 | 15 | los personajes que saltan de sitio, se copian, vuelven o desaparecen | `Objeto_ApuntaQuitado` copiada en `Objeto_Desaparece` |
| `src/Memoria_Ceros.c` | 0x800322E4-0x8003244C | 2 | borrar memoria y descomprimir ceros | `Memoria_Borra` copiada en `Sprite_DescomprimeCeros` |
| `src/Particula_Sangre.c` | 0x8003378C-0x80035DA8 | 11 | las partículas de los golpes: la sangre, los cuerpos que se deshacen o se rompen y la muerte de Kain | los datos de `Particula_AtiendeObjeto` (0x80010F2C) van antes que los de `Objeto_RecibeAtaque` (0x80010F54) |
| `src/Kain_Animacion.c` | 0x80037464-0x80039510 | 6 | la animación de Kain y su paso a otro cuerpo | `Kain_AnimaHachas` copiada en `Kain_Anima`; los datos de `Kain_EntraEnObjeto` (0x80010FB0) van antes que los de `Kain_Anima` (0x80010FC0) |
| `src/Marcador_Golpes.c` | 0x8003BE60-0x8003C054 | 2 | la pieza de arriba del marcador: los golpes seguidos y la sangre | `Marcador_DibujaGolpes` copiada en `Marcador_PreparaSangre` |
| `src/Kain_Veneno.c` | 0x8003C788-0x8003CD00 | 4 | el veneno y la barra de vida | `Marcador_PintaVeneno` copiada en `Kain_SufreVeneno` |
| `src/Depura_Contador.c` | 0x8003CD84-0x8003D190 | 7 | medidas de tiempo con el contador 1 de la consola, y el texto de depuración | `g_contador1_fin` con `$gp` en `Depura_DevuelveContador` y `Depura_MideBorra` |
| `src/Particula_Tiempo.c` | 0x8003D190-0x8003DB7C | 3 | el tiempo que hace: la lluvia, la nieve y el fuego | `g_tiempo_empezadas` con `$gp` en `Particula_PreparaTiempo` y `Particula_MueveTiempo` |
| `src/Inventario_ListaRapida.c` | 0x8003E6C4-0x8003F46C | 4 | la cruz de cinco objetos de las listas rápidas | el mismo dato (0x800110F4) en `Inventario_DibujaRapida` y `Inventario_DibujaMarcoRapida` |
| `src/Juego_Principio.c` | 0x8003F70C-0x8003F9CC | 2 | los valores al empezar una partida | `D_800A81F0` con `$gp` en `Plano_PoneValoresIniciales` y `Juego_PreparaPartida` |
| `src/Plano_Objetivos.c` | 0x800425DC-0x80042800 | 2 | las secciones del plano que se descubren y el objetivo de la historia | el mismo dato (0x800A800C) en `Plano_DescubreSecciones` y `Plano_PoneObjetivo` |
| `src/Hechizo_Acciones.c` | 0x80044CB8-0x80047408 | 26 | lo que hace cada hechizo u objeto que se usa, la muerte de Kain y los disparos en abanico | los datos de `Hechizo_CargaBeguile` (0x800112DC) van antes que los de `Hechizo_MataTodos` (0x800112E8) |
| `src/Efecto_Impactos.c` | 0x800481F8-0x80048FF0 | 6 | los proyectiles: avanzar, elegir a quién seguir y golpear | `Efecto_ChocaConObjeto` copiada en `Efecto_Avanza` |
| `src/Inventario_Hallazgos.c` | 0x8004CB1C-0x8004D630 | 8 | lo que Kain recoge o recibe: hechizos, objetos, equipo y formas | los datos de `Zona_Activa` (0x800113E8) van antes que los de `Inventario_RecogeDelSuelo` (0x800113F8) |
| `src/Batalla_Bandos.c` | 0x8004EAAC-0x8004ED94 | 3 | las batallas entre dos bandos del mapa 44 | `Batalla_EsDelBando1` copiada en `Batalla_Prepara` |
| `src/Objeto_Plantillas.c` | 0x8004EDF4-0x8004F46C | 2 | crear personajes a partir de una plantilla | `Objeto_CreaDePlantilla` copiada en `Objeto_CreaEnBorde` |
| `src/Video.c` | 0x8004F5BC-0x8004FDF4 | 9 | los vídeos ([VIDEO.md](VIDEO.md)) | `g_video_cuadros` con `$gp` en `Video_PoneExtra` y `Video_TomaCuadro` |
| `src/Sonido.c` | 0x8004FED8-0x800593B4 | 62 | el audio: efectos, voces y canciones ([AUDIO.md](AUDIO.md)) | `Sonido_CopiaASpu` copiada en `Sonido_CargaSuelto`; `g_spu_audio` con `$gp` en `Sonido_PreparaSpu` y `Audio_EnciendeVoz` |
| `src/Pill.c` | 0x800593B4-0x8005A4A8 | 18 | la lectura de `PILL.BIG` y las órdenes al CD ([PILL_BIG.md](PILL_BIG.md)) | los datos de `Pill_AvisoSector` (0x800A806C) van antes que los de `Pill_AvisoOrden` (0x800A8070); `g_cd_leyendo` con `$gp` en `func_8005A368` y `Pill_EmpiezaLectura` |
| `src/Jefe_Preparacion.c` | 0x8005A640-0x8005AA68 | 2 | preparar cada lucha del mapa 5 | la misma cadena, `NUPPIES.TIM`, en `Jefe_Prepara` y `Jefe_CargaImagen` |
| `src/Lzss.c` | 0x8005AA68-0x8005AC3C | 2 | el descompresor LZSS de los mapas `.CMP` y otros archivos ([MAPAS.md](MAPAS.md)) | `Lzss_LeeByte` copiada en `Lzss_Descomprime` |
| `src/Audio.c` | 0x8005AC3C-0x8005B924 | 9 | el audio en streaming: canciones y voces ([AUDIO.md](AUDIO.md)) | la tabla de saltos de `Audio_Rellena` (0x80011CC4) deja un hueco para ir alineada con los datos de `Audio_Empieza` |
| `src/Opciones_Menu.c` | 0x8005B9A8-0x8005BF40 | 2 | el menú de opciones | los datos de `Opciones_CargaMenu` (0x80011CE0) van antes que los de `Opciones_AbreMenu` (0x80011D00) |
| `src/Nupraptor_Corro.c` | 0x8005F1E4-0x80060258 | 9 | Nupraptor: el corro de efectos que gira a su alrededor, sus saltos y los golpes que recibe | `Nupraptor_ApagaEfectos` copiada en `Nupraptor_RecibeGolpe` |
| `src/Partida_Menus.c` | 0x800603B4-0x80068908 | 21 | los menús de guardar y cargar la partida y la pantalla de inicio ([PARTIDA.md](PARTIDA.md)) | `Partida_DibujaAviso` copiada en `Partida_PreguntaAviso`; `g_partida_suma` con `$gp` en `Partida_Copia` y `Partida_MenuCarga`; `Juego_CargaInicio` copiada en `Juego_MuestraInicio` |
| `src/Moebius.c` | 0x8006A720-0x8006AE68 | 7 | Moebius: los ayudantes que llama, sus frases y lo que deja al irse | la tabla de saltos de `Moebius_PoneEtapa` (0x80011F90) deja un hueco para ir alineada con los datos de `Moebius_LlamaAyudantes` |
| `src/Unspoken.c` | 0x8006CC98-0x8006D0C0 | 3 | la lucha contra el Unspoken | `g_unspoken_muerto` con `$gp` en `Unspoken_Avanza` y `Unspoken_Empieza` |
| `src/William.c` | 0x8006D240-0x8006D468 | 3 | la lucha contra William y su escena con Moebius | `g_william_fase` con `$gp` en `William_Empieza` y `William_Avanza` |
| `src/Tarjeta_Acceso.c` | 0x8006D4A0-0x8006E10C | 12 | las tarjetas de memoria: sus eventos, su estado, y leer y escribir la partida | `g_evento_hw_error` con `$gp` en `Tarjeta_AbreEventos` y `Tarjeta_PideEstado` |
| `src/Tarjeta_Archivos.c` | 0x8006E10C-0x8006E348 | 2 | dar formato a una tarjeta y leer su lista de archivos | la misma cadena, `bu00:`, en `Tarjeta_Formatea` y `Tarjeta_ListaArchivos` |
| `src/Creditos.c` | 0x8006F308-0x800705E8 | 9 | los créditos, la pantalla del final y el título de una partida guardada | `g_letra_pequena` con `$gp` en `Creditos_Muestra` y `Partida_EscribeNombre` |
| `src/Voz_Escenas.c` | 0x80070670-0x800752B4 | 5 | la cola de voces y las escenas habladas | `Voz_Encola` copiada en `Voz_SigueEscena` |

## Cómo juntar más

`python3 tools/modulo.py junta PRIMERA FIN NOMBRE "qué es"`, y después `python3 tools/cabecera.py`,
`python3 tools/nombres.py tabla` y `bash tools/baseline.sh`. FIN es la primera función que ya no entra. La herramienta
junta los `.c` en uno, borra los otros, arregla `config/main.yaml` y añade la fila a la tabla.
`python3 tools/modulo.py revisa` dice si alguna función no queda atada, y `tools/check_env.sh` lo comprueba siempre.

Para probar si una función va copiada en otra, marca la primera `inline`, quita su código de la segunda y pon una llamada
en su sitio: con `IDENTICO`, estaban juntas.
