# Nombres del juego

Generado con `python3 tools/nombres.py tabla` a partir de `config/nombres.txt`: no se edita a mano.

**Todos estos nombres los hemos puesto en este proyecto.** Los originales no se conocen: el ejecutable no trae símbolos. Un nombre se pone solo cuando hay pruebas de lo que hace, y las pruebas están en el comentario de cada función (`src/`) o variable (`include/variables.h`). Lo que no se sabe sigue como `func_XXXXXXXX`, `D_XXXXXXXX` o `unkXX`. Los nombres de la PsyQ y de la BIOS son los de Sony (`config/symbol_addrs.txt`).

| | Con nombre | En total |
|---|---:|---:|
| Funciones | 765 (99 %) | 770 |
| Variables | 827 (94 %) | 879 |

Cada función está en el archivo de `src/` que se llama como ella, salvo que la última columna diga otro: son los que tienen varias funciones (`docs/MODULOS.md`).

## Prefijos

| Prefijo | Qué agrupa |
|---|---|
| `Juego_` | El bucle del juego, su arranque y sus valores iniciales |
| `Pantalla_` | Los dos búferes de dibujo y las pantallas de imagen fija |
| `Mando_` | La lectura del mando |
| `Azar_` | Los números al azar |
| `Memoria_` | Copiar y borrar memoria |
| `Pill_` | PILL.BIG, el archivo con los recursos del juego, y las lecturas del CD |
| `Lzss_` | La descompresión de los mapas |
| `Imagen_` | Las imágenes TIM |
| `Paleta_` | Las paletas de colores |
| `Sprite_` | Los sprites .SHA, .SHD y .SDR |
| `Poligono_` | Ayudas para los polígonos con textura |
| `Luz_` | La luz de cada casilla |
| `Reloj_` | La hora del juego, el día y la noche |
| `Mapa_` | Cargar y dibujar las secciones del mapa |
| `Camara_` | La esquina del mapa que se ve |
| `Plano_` | El mapa que consulta el jugador |
| `Kain_` | El jugador, cómo se mueve, golpea, cambia de forma y muere |
| `Escena_` | La lista de lo que se dibuja en cada vuelta, de atrás adelante |
| `Objeto_` | Los personajes y los objetos de la sección |
| `Efecto_` | Los proyectiles y los efectos en marcha |
| `Hechizo_` | Lo que hace cada hechizo u objeto que se usa |
| `Particula_` | Las nubes de partículas y el tiempo que hace |
| `Casilla_` | Las casillas especiales |
| `Regla_` | Las casillas que cambian el mapa, como puertas y resortes |
| `Senal_` | Las señales del mapa, un bit cada una, que mueven reglas, relojes y casillas |
| `Recogida_` | Lo que hay por el suelo para recoger, vida, energía y objetos |
| `Zona_` | Las zonas del mapa que se empujan, se golpean o se abren |
| `Batalla_` | Las batallas entre dos bandos del mapa 44 |
| `Jefe_` | Las luchas del mapa 5, lo que es común a varias |
| `Nupraptor_` | La lucha contra Nupraptor, en la sección 0 |
| `Malek_` | La lucha contra Malek, en la sección 1 |
| `DeJoule_` | La lucha contra DeJoule y Bane, en la sección 20, lo de DeJoule |
| `Bane_` | La misma lucha, lo de Bane |
| `Azimuth_` | La lucha contra Azimuth, en la sección 2 |
| `Elzevir_` | La lucha contra Elzevir, en la sección 7 |
| `William_` | William, en las secciones 21 y 31 |
| `Moebius_` | La lucha contra Moebius, en las secciones 3 a 6 y 16 |
| `Mortanius_` | La lucha contra Mortanius, en la sección 10 |
| `Unspoken_` | La última lucha, contra Unspoken (Mortanius transformado), en la sección 12 |
| `Marcador_` | La vida, la energía y lo elegido, a la derecha de la pantalla |
| `Inventario_` | El inventario, lo que tiene Kain y las listas rápidas |
| `Audio_` | El audio en streaming, canciones y voces |
| `Voz_` | La cola de voces por decir |
| `Sonido_` | Los efectos de sonido |
| `Video_` | Los vídeos .STR |
| `Tarjeta_` | La tarjeta de memoria |
| `Partida_` | La partida guardada y sus menús |
| `Opciones_` | El menú de opciones y sus pantallas |
| `Creditos_` | Los créditos y sus letras |
| `Resultados_` | La pantalla de resultados |
| `Depura_` | Textos y medidas de depuración |
| `g_` | Variables globales |

## `Juego_`: El bucle del juego, su arranque y sus valores iniciales

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x80012FD0 | `Juego_Ejecuta` | el juego entero, pantalla de inicio y partida, una y otra vez. La llama main |  |
| 0x80013FEC | `Juego_AtiendeBotones` | lo que hacen los botones en cada vuelta de la partida |  |
| 0x800147C0 | `Juego_CalculaPaginas` | calcula las páginas de textura del inventario y del marcador |  |
| 0x800147E8 | `Juego_ReparteBuferes` | reparte los búferes grandes entre los punteros de la carga de gráficos | `Juego_Varios.c` |
| 0x80014950 | `Juego_HaceTransicion` | funde a blanco, pone un vídeo que aún no se ha visto y coloca a Kain donde sigue la historia | `Juego_Varios.c` |
| 0x80015554 | `Juego_BorraPartida` | da a Kain sus valores iniciales y borra lo hecho en el mundo. Nadie la llama | `Juego_Varios.c` |
| 0x80015650 | `Juego_PreparaGraficos` | prepara los gráficos al arrancar | `Juego_Varios.c` |
| 0x8001ADDC | `Juego_HaceTruco` | trucos del mando (TRUCO_), todos los vídeos, toda la vida o toda la energía |  |
| 0x800246F4 | `Juego_PreparaPoligonos` | prepara al empezar las páginas de textura y los polígonos de Kain, los personajes y las cosas del suelo |  |
| 0x8003F760 | `Juego_PreparaPartida` | punteros, tablas y polígonos del principio de la partida | `Juego_Principio.c` |
| 0x8004C1EC | `Juego_BorraHechos` | pone a cero las siete tablas de bits de lo que ya se ha hecho |  |
| 0x80067D90 | `Juego_CargaInicio` | sube las imágenes de la pantalla de inicio, STARTUP2.TIM y STARTUP3.TIM. En línea en Juego_MuestraInicio | `Partida_Menus.c` |
| 0x80067ED0 | `Juego_DibujaInicio` | dibuja la pantalla de inicio con una opción resaltada | `Partida_Menus.c` |
| 0x80068324 | `Juego_MuestraInicio` | pantalla de inicio con tres opciones, empezar, opciones y vídeos | `Partida_Menus.c` |
| 0x80075798 | `Juego_PoneEtapa` | deja a Kain como en la etapa n de la partida, con su vida, magia y objetos. Parece para pruebas |  |
| 0x800766C0 | `Juego_PoneValoresIniciales` | valor inicial de unas 310 variables y 16 tablas |  |

## `Pantalla_`: Los dos búferes de dibujo y las pantallas de imagen fija

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8001463C | `Pantalla_MuestraFija` | muestra una de las cuatro imágenes fijas de 480 x 240 (FIJA_) |  |
| 0x80014748 | `Pantalla_Borra` | borra a negro la pantalla en los dos búferes |  |
| 0x80014CDC | `Pantalla_BorraVram` | borra a negro toda la VRAM | `Juego_Varios.c` |
| 0x80014D38 | `Pantalla_BorraBuferes` | borra a negro la zona de los dos búferes de la VRAM | `Juego_Varios.c` |
| 0x80015960 | `Pantalla_PreparaBufer` | prepara un búfer de dibujo. En línea en Pantalla_PreparaBuferes | `Pantalla_Buferes.c` |
| 0x80015A4C | `Pantalla_DibujaFondos` | dibuja el fondo y el sprite de los dos búferes | `Pantalla_Buferes.c` |
| 0x80015AF4 | `Pantalla_PreparaBuferes` | prepara los dos búferes de dibujo y sus entornos | `Pantalla_Buferes.c` |
| 0x80017504 | `Pantalla_PreparaBloque` | ajusta los dos entornos de dibujo de un bloque a un recuadro y prepara sus primitivas |  |
| 0x80017644 | `Pantalla_PreparaPoligonos` | prepara las dos tablas de 200 POLY_GT4 de un búfer, opacas y semitransparentes |  |
| 0x8001898C | `Pantalla_DibujaTabla` | dibuja una tabla de ordenación |  |
| 0x8001A078 | `Pantalla_PoneTrozoCarga` | copia a los dos búferes un trozo de 32 x 16 de la imagen de carga. Nadie la llama | `Sprite_Personajes.c` |
| 0x8001A6B0 | `Pantalla_AnimaCarga` | dibuja la imagen de carga, que se mueve al girar sus dos paletas | `Sprite_Personajes.c` |
| 0x8001A9E8 | `Pantalla_PreparaCarga` | carga las imágenes de carga, LOADING0.TIM y LOADING1.TIM | `Sprite_Personajes.c` |
| 0x8001AAF8 | `Pantalla_LimpiaTablas` | limpia las tablas de ordenación de los dos búferes |  |
| 0x80041878 | `Pantalla_MuestraVP` | muestra una imagen VPxxxx.TIM a pantalla completa, con su voz, hasta que se pulse un botón |  |
| 0x80041B6C | `Pantalla_MuestraBatalla` | muestra una imagen BATTLE0n.TIM |  |
| 0x80041C9C | `Pantalla_BorraVista` | borra a negro los 240 x 240 píxeles del juego, sin el marcador |  |
| 0x800423F4 | `Pantalla_CopiaAlOtro` | copia la zona de dibujo actual al otro búfer. Nadie la llama |  |
| 0x800424B0 | `Pantalla_CopiaVisible` | copia la pantalla que se ve a la zona de dibujo actual |  |
| 0x8004250C | `Pantalla_CambiaBufer` | cambia de búfer de dibujo, tras esperar al dibujo y al barrido |  |
| 0x80042574 | `Pantalla_CambiaBufer2` | como Pantalla_CambiaBufer, con el segundo entorno de dibujo |  |
| 0x80042EC0 | `Pantalla_PreparaVelo` | prepara el rectángulo negro semitransparente que cubre la pantalla |  |
| 0x80046790 | `Pantalla_QuitaVelo` | aclara poco a poco el velo después de una transición | `Hechizo_Acciones.c` |
| 0x80047408 | `Pantalla_PreparaFondos` | calcula la página de los fondos y los dibuja |  |
| 0x8004BF3C | `Pantalla_EsperaSegundos` | espera unos segundos, a 60 fotogramas por segundo. Nadie la llama |  |
| 0x80075434 | `Pantalla_PreparaMVP` | prepara el sprite de Pantalla_MuestraMVP |  |
| 0x80075488 | `Pantalla_MuestraMVP` | muestra una imagen MVP0xxxx.TIM sobre el juego, con su voz, hasta que se pulse un botón |  |

## `Mando_`: La lectura del mando

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8001ABE4 | `Mando_Lee` | lee el mando y busca las secuencias de botones |  |
| 0x8002A418 | `Mando_Direccion` | dirección que marca la cruz del mando (DIR_), DIR_NINGUNA si no está pulsada | `Kain_Movimiento.c` |

## `Azar_`: Los números al azar

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x800158B8 | `Azar_Entre` | número al azar entre dos, ambos incluidos |  |
| 0x8004AF2C | `Azar_LlenaTabla` | llena la tabla de la memoria rápida con 1024 números al azar de 0 a 100 |  |
| 0x8004AF7C | `Azar_DeTabla` | siguiente número de la tabla, de 0 a 100 |  |

## `Memoria_`: Copiar y borrar memoria

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x800321CC | `Memoria_CopiaPalabras` | copia bytes de 4 en 4, los dos sitios alineados. Nadie la llama |  |
| 0x80032234 | `Memoria_Rellena` | rellena memoria con un byte |  |
| 0x800322E4 | `Memoria_Borra` | pone bytes a 0 | `Memoria_Ceros.c` |
| 0x8003244C | `Memoria_Copia` | copia bytes como mejor permita su alineación. Nadie la llama |  |

## `Pill_`: PILL.BIG, el archivo con los recursos del juego, y las lecturas del CD

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x800593B4 | `Pill_AvisoOrden` | aviso del CD al terminar una orden, si falló, marca la petición actual con PETICION_FALLA | `Pill.c` |
| 0x80059410 | `Pill_AvanzaPeticion` | hace avanzar la petición de lectura actual, sin esperar | `Pill.c` |
| 0x80059638 | `Pill_PideLectura` | apunta una petición de lectura de PILL.BIG y devuelve su número | `Pill.c` |
| 0x80059830 | `Pill_Abre` | busca PILL.BIG en el disco y lee su índice | `Pill.c` |
| 0x800599C0 | `Pill_LeeSeguido` | copia en el destino los bytes siguientes de PILL.BIG, y alguno de más (docs/PILL_BIG.md) | `Pill.c` |
| 0x80059B2C | `Pill_PideArchivo` | pide la lectura de un archivo por su nombre, sin esperar. Nadie la llama | `Pill.c` |
| 0x80059C38 | `Pill_HaTerminado` | atiende las lecturas pendientes y dice si una petición ya ha terminado | `Pill.c` |
| 0x80059C80 | `Pill_CargaArchivo` | carga un archivo por su nombre y espera a que termine | `Pill.c` |
| 0x80059E18 | `Pill_HashGrupo` | pasa 4 letras de un nombre a mayúsculas y las junta en una palabra, para el hash. En línea en Pill_HashNombre | `Pill.c` |
| 0x80059ED8 | `Pill_HashNombre` | hash del nombre de un archivo, el que busca el índice | `Pill.c` |
| 0x80059FD0 | `Pill_BuscaArchivo` | busca un archivo de la carpeta GAME en el índice y devuelve su posición, o -1 | `Pill.c` |
| 0x8005A1C0 | `Pill_MueveLector` | lleva el lector del CD a una posición de PILL.BIG, sin esperar | `Pill.c` |
| 0x8005A33C | `Pill_MuestraCola` | nadie la llama y ya no enseña nada, en los prototipos escribía las lecturas pendientes (Queue) | `Pill.c` |
| 0x8005A374 | `Pill_AvisoSector` | aviso del CD con cada sector leído, que copia al destino | `Pill.c` |
| 0x8005A424 | `Pill_EmpiezaLectura` | empieza a leer sectores del CD | `Pill.c` |
| 0x8005A4A8 | `Pill_LiberaPrimera` | marca como libre la primera petición de lectura |  |
| 0x8005A4BC | `Pill_LeeSectores` | lee sectores del CD y espera, con dos reintentos |  |
| 0x8005A5A4 | `Pill_ErrorFatal` | muestra el aviso de error de lectura del CD y termina |  |
| 0x8005A5DC | `Pill_ReiniciaCD` | reinicia la librería del CD y vuelve a poner los avisos |  |

## `Lzss_`: La descompresión de los mapas

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8005AA68 | `Lzss_LeeByte` | siguiente byte de los datos comprimidos, o -1 al acabarse. En línea en Lzss_Descomprime | `Lzss.c` |
| 0x8005AA90 | `Lzss_Descomprime` | descompresor LZSS clásico (Okumura) | `Lzss.c` |

## `Imagen_`: Las imágenes TIM

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8001580C | `Imagen_CompruebaConcept` | comprueba que CONCEPT.TIM no está modificada, por la suma de su nombre y de sus píxeles | `Juego_Varios.c` |
| 0x80015888 | `Imagen_SumaNombre` | suma las letras de un nombre |  |
| 0x8001AE5C | `Imagen_Carga` | carga una imagen TIM de PILL.BIG y la sube a la VRAM con su paleta |  |
| 0x8001B1B8 | `Imagen_Lee` | lee una imagen TIM de PILL.BIG en la memoria |  |
| 0x8001C308 | `Imagen_Sube` | sube a la VRAM una imagen TIM ya leída | `Inventario_Menu.c` |
| 0x8007537C | `Imagen_CargaPowerup` | carga POWERUP.TIM, con el audio en pausa |  |

## `Paleta_`: Las paletas de colores

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8001A3A0 | `Paleta_SecaFuente` | oscurece de golpe los colores de la sangre de la fuente | `Sprite_Personajes.c` |
| 0x8001A454 | `Paleta_SecaPoco` | oscurece un color más de la sangre de la fuente | `Sprite_Personajes.c` |
| 0x8001A538 | `Paleta_LateRojo` | hace latir el rojo de un color de una paleta | `Sprite_Personajes.c` |
| 0x8001A624 | `Paleta_GiraFila220` | gira un puesto 21 colores de la fila 220 de la VRAM | `Sprite_Personajes.c` |
| 0x8001A8D4 | `Paleta_GiraTramo` | gira un puesto un tramo de colores de una paleta de texturas del mapa | `Sprite_Personajes.c` |
| 0x8001EEAC | `Paleta_SubeRGB` | pasa a 15 bits una paleta RGB de 256 colores y la sube, en tono sepia si se pide |  |
| 0x8001F014 | `Paleta_Sube` | pasa a 15 bits la paleta del sprite cargado y la sube | `Sprite_Lectura.c` |
| 0x8001F0A4 | `Paleta_Convierte` | pasa a 15 bits la paleta del sprite cargado, sin subirla. En línea en Marcador_CargaPartes | `Sprite_Lectura.c` |
| 0x8003A018 | `Paleta_CopiaQuieta` | copia la paleta del marcador a la fila 230 antes de que lata, y con esa copia se dibujan las casillas ya usadas |  |
| 0x8003C5CC | `Paleta_Tine` | copia n colores tal cual, más verdes o en gris |  |
| 0x800422F8 | `Paleta_CopiaSemitransparentes` | hace copias semitransparentes de las 8 paletas del mapa |  |
| 0x8004B670 | `Paleta_SubeConSombra` | como Paleta_Sube, con el color 15 de sombra y los colores semitransparentes que diga el modo (PALETA_) |  |
| 0x8004B80C | `Paleta_SubeAGrupo` | sube la paleta del sprite cargado a la fila de su grupo (GRUPO_) |  |

## `Sprite_`: Los sprites .SHA, .SHD y .SDR

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x800198B0 | `Sprite_OlvidaPersonajes` | borra la lista de personajes cargados, para que se carguen todos | `Sprite_Personajes.c` |
| 0x800198D8 | `Sprite_CargaPersonajes` | carga los sprites de los 10 personajes de la sección, desde el primero que ha cambiado | `Sprite_Personajes.c` |
| 0x80019AB8 | `Sprite_CargaEfectos` | carga los sprites EFF000nn.SDR de los efectos de la sección | `Sprite_Personajes.c` |
| 0x80019DC4 | `Sprite_CargaPersonaje` | carga el sprite CHARnnnn.SHA de un personaje, con su paleta | `Sprite_Personajes.c` |
| 0x80019FA0 | `Sprite_CargaKain` | carga el sprite de Kain con su arma y su armadura, y su paleta | `Sprite_Personajes.c` |
| 0x8001A028 | `Sprite_CargaForma` | carga el sprite de una de las formas de Kain, y su paleta | `Sprite_Personajes.c` |
| 0x8001F114 | `Sprite_RestaOrigen` | resta el origen a la posición de cada ficha de cuadro. En línea en Sprite_LeeAbierto | `Sprite_Lectura.c` |
| 0x8001F238 | `Sprite_SubeCuadroSprt` | descomprime un cuadro, lo sube a la VRAM y da su tamaño a un SPRT | `Sprite_Lectura.c` |
| 0x8001F2D8 | `Sprite_LeeBytes` | copia bytes del búfer de lectura de 8 KB y avanza | `Sprite_Lectura.c` |
| 0x8001F324 | `Sprite_LeeBytesGrande` | copia bytes del búfer de trabajo de 64 KB y avanza. En línea en Sprite_CargaConPaletas y Sprite_LeeConPaletas | `Sprite_Lectura.c` |
| 0x8001F370 | `Sprite_AbreArchivo` | abre un archivo de PILL.BIG para leerlo en orden | `Sprite_Lectura.c` |
| 0x8001F3CC | `Sprite_CargaArchivo` | abre un archivo y carga su sprite en los sitios que se le dicen | `Sprite_Lectura.c` |
| 0x8001F464 | `Sprite_LeeForma` | lee el sprite .SHD de una forma de Kain, lobo, niebla, murciélago o disfraz | `Sprite_Lectura.c` |
| 0x8001F5BC | `Sprite_LeeKain` | lee el sprite de Kain según su arma, su armadura o su forma | `Sprite_Lectura.c` |
| 0x8001F8A8 | `Sprite_LeeConjuro` | lee el sprite PSPELLnm.SHD o ASPELLnm.SHD de Kain al lanzar un hechizo | `Sprite_Lectura.c` |
| 0x800206B4 | `Sprite_CargaEntero` | carga entero un sprite con fichas de 8 bytes | `Sprite_Lectura.c` |
| 0x800208E4 | `Sprite_CargaCartas` | carga los dibujos de las tres cartas, PCARDnn.SDR y SCARDnn.SDR | `Sprite_Lectura.c` |
| 0x80020B94 | `Sprite_CargaConPaletas` | carga entero un sprite cuyas fichas llevan cada una su paleta, de 0x308 bytes | `Sprite_Lectura.c` |
| 0x80020D80 | `Sprite_LeeConPaletas` | lee las fichas con paleta de un archivo, y sus píxeles si caben en 64 KB | `Sprite_Lectura.c` |
| 0x80020EE4 | `Sprite_LeeAbierto` | lee el sprite del archivo ya abierto, con sus fichas, su paleta y sus píxeles | `Sprite_Lectura.c` |
| 0x800212A0 | `Sprite_CargaProyectil` | carga el .SDR del hechizo elegido si es de los que se lanzan, como STUN o FLAY | `Sprite_Lectura.c` |
| 0x80021368 | `Sprite_CargaGlobmiss` | carga GLOBMISS.SDR y dos filas de su paleta | `Sprite_Lectura.c` |
| 0x80021460 | `Sprite_CargaHechizo` | carga el .SDR del hechizo elegido si actúa sobre Kain, como LIGHT o REPEL | `Sprite_Lectura.c` |
| 0x80032370 | `Sprite_DescomprimeCeros` | descomprime píxeles en los que solo se agrupan los ceros | `Memoria_Ceros.c` |
| 0x8004B1F4 | `Sprite_SubeCuadroCeros` | descomprime un cuadro en el que solo se agrupan los ceros y lo sube a la VRAM |  |
| 0x8004B36C | `Sprite_SubeCuadro` | descomprime un cuadro de un sprite y lo sube a la VRAM |  |
| 0x8004B58C | `Sprite_SubeCuadroEn` | descomprime un cuadro y lo sube a un sitio de su página de textura |  |
| 0x8004B624 | `Sprite_CalculaPosiciones` | calcula dónde empiezan los píxeles de cada cuadro a partir de sus tamaños. Nadie la llama |  |
| 0x8004C4F8 | `Sprite_CargaTexto` | carga TEXT.SDR y prepara su polígono. No la llama nadie |  |

## `Poligono_`: Ayudas para los polígonos con textura

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x80021A00 | `Poligono_DibujaGrisFT4` | dibuja un POLY_FT4 con un tono de gris y lo deja como estaba |  |
| 0x80021A68 | `Poligono_DibujaGrisGT4` | dibuja un POLY_GT4 con un tono de gris y lo deja como estaba |  |
| 0x80024D9C | `Poligono_IniciaFT4` | inicia un POLY_FT4 con su semitransparencia y su sombreado |  |
| 0x80024DF4 | `Poligono_IniciaGT4` | inicia un POLY_GT4 con su semitransparencia y su sombreado |  |
| 0x80024E4C | `Poligono_IniciaSprt` | inicia un SPRT con su textura, su posición y su tamaño |  |
| 0x80035DA8 | `Poligono_GiraFT4` | gira un POLY_FT4 alrededor de su centro |  |
| 0x8004AFE0 | `Poligono_DaTamanoFT4` | da a un POLY_FT4 su tamaño en la textura y en la pantalla |  |
| 0x8004B058 | `Poligono_DaTamanoGT4` | da a un POLY_GT4 su tamaño en la textura y en la pantalla |  |
| 0x8004B0D0 | `Poligono_PreparaFT4` | inicia un POLY_FT4 con su página de textura |  |
| 0x8004B148 | `Poligono_PreparaGT4` | inicia un POLY_GT4 con su página de textura y sus colores |  |
| 0x8004B8E4 | `Poligono_VolteaFT4` | voltea de izquierda a derecha un POLY_FT4 |  |
| 0x8004B974 | `Poligono_VolteaGT4` | voltea de izquierda a derecha un POLY_GT4 |  |
| 0x8004BA04 | `Poligono_AgrandaFT4` | agranda o encoge un POLY_FT4 alrededor de su centro. Nadie la llama |  |
| 0x8004BAD8 | `Poligono_AgrandaGT4` | agranda o encoge un POLY_GT4 alrededor de su centro |  |
| 0x8004BBAC | `Poligono_ColocaCuadroFT4` | coloca en la pantalla un POLY_FT4 con el tamaño y el origen de un cuadro de sprite |  |
| 0x8004BC9C | `Poligono_ColocaCuadroGT4` | coloca en la pantalla un POLY_GT4 con el tamaño y el origen de un cuadro de sprite |  |
| 0x8004BD98 | `Poligono_ColocaFT4` | coloca en la pantalla un POLY_FT4 según la vista y la escala |  |
| 0x8004BE68 | `Poligono_ColocaGT4` | coloca en la pantalla un POLY_GT4 según la vista y la escala |  |

## `Luz_`: La luz de cada casilla

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x80015E34 | `Luz_Rellena` | rellena la luz de todas las casillas con el color del mapa |  |
| 0x80015F34 | `Luz_AcercaAlFondo` | acerca la luz de las casillas de la vista al color del mapa |  |
| 0x800161F4 | `Luz_PoneEnPoligono` | pone en las esquinas de un polígono la luz de su casilla y las vecinas |  |
| 0x800162EC | `Luz_PoneEnSprite` | pone en las esquinas de un sprite la luz de su casilla, o el gris de la armadura espectral de Kain |  |
| 0x800165B0 | `Luz_RellenaAlAzar` | da una luz a un cuadrado de casillas, a unas dos de cada tres. Nadie la llama |  |
| 0x8001670C | `Luz_RellenaCuadrado` | da una luz a un cuadrado de casillas. Nadie la llama |  |
| 0x800167F0 | `Luz_Ilumina` | sube la luz de un rectángulo o de un haz de casillas, sin bajar la que ya haya |  |
| 0x80017238 | `Luz_CuentaParpadeo` | avanza, cada dos vueltas, el contador de las luces que parpadean |  |
| 0x800172C4 | `Luz_IluminaCercanas` | pone la luz de las luces encendidas cerca de la vista, y enciende las que tenían espera |  |
| 0x80017450 | `Luz_IluminaTodas` | pone la luz de todas las luces encendidas, para el plano de la zona |  |
| 0x800225BC | `Luz_Dibuja` | dibuja una luz del mapa, con su sprite EFF o echando humo |  |
| 0x8002749C | `Luz_CambiaGrupo` | enciende, apaga o invierte las luces de una señal. En línea en Senal_Cambia | `Kain_Movimiento.c` |
| 0x8002BFE4 | `Luz_BuscaApagada` | busca una luz apagada que se pueda encender en una casilla |  |
| 0x8002C060 | `Luz_Enciende` | enciende una luz y hace esperar a las de al lado |  |

## `Reloj_`: La hora del juego, el día y la noche

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8005D7B0 | `Reloj_PoneColorLuz` | elige el color de la luz del mapa según la hora |  |
| 0x8005DA98 | `Reloj_PoneTramo` | clasifica la hora en uno de los cuatro tramos del día |  |
| 0x8005DB44 | `Reloj_Avanza` | avanza el reloj del juego, con las tormentas y los cambios de cada tramo |  |

## `Mapa_`: Cargar y dibujar las secciones del mapa

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x80015928 | `Mapa_PoneValoresIniciales` | empieza sin mapa y con la última casilla de fuera en su valor inicial |  |
| 0x800176C8 | `Mapa_CalculaPaginas` | calcula las 8 páginas de textura de las casillas |  |
| 0x80017760 | `Mapa_Dibuja` | dibuja el mapa en el búfer que no se ve. Nadie la llama |  |
| 0x80017814 | `Mapa_DibujaBajas` | calcula la vista y dibuja el suelo y las casillas bajas |  |
| 0x800181D0 | `Mapa_DibujaAltas` | dibuja las casillas altas, por filas |  |
| 0x800189AC | `Mapa_CargaSeccion` | carga una sección de un mapa y la deja lista para jugar |  |
| 0x800197A4 | `Mapa_MiraTeleport` | mira si en esta sección no se puede usar TELEPORT | `Sprite_Personajes.c` |
| 0x80019D34 | `Mapa_PasaAVecina` | pasa a la sección vecina del mapa actual | `Sprite_Personajes.c` |
| 0x8001A308 | `Mapa_SecaFuente` | si la fuente de sangre de la sección ya se ha bebido, la quita y oscurece su paleta | `Sprite_Personajes.c` |
| 0x8001B4E4 | `Mapa_CargaTextura` | carga una textura de casillas GRPnnnnn.CTM |  |
| 0x8002789C | `Mapa_AplicaSenales` | pone el mapa como dicen las señales, puertas, reglas y luces | `Kain_Movimiento.c` |

## `Camara_`: La esquina del mapa que se ve

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x80028DC4 | `Camara_SigueAKain` | acerca la cámara a Kain, más deprisa cuanto más lleva andando | `Kain_Movimiento.c` |
| 0x80028FF0 | `Camara_Coloca` | coloca la cámara según la posición y la dirección de Kain | `Kain_Movimiento.c` |
| 0x800291AC | `Camara_Recorta` | no deja que la cámara se salga del mapa | `Kain_Movimiento.c` |
| 0x8002BD54 | `Camara_GuardaAnterior` | guarda la cámara de esta vuelta como la anterior |  |
| 0x800369CC | `Camara_Sacude` | un paso de la sacudida de la pantalla |  |

## `Plano_`: El mapa que consulta el jugador

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8003F46C | `Plano_DibujaBalizas` | dibuja en el plano las balizas de murciélago ya vistas y la que se elige |  |
| 0x8003F70C | `Plano_PoneValoresIniciales` | valores iniciales del plano | `Juego_Principio.c` |
| 0x8003F9CC | `Plano_Muestra` | muestra el plano de la zona, o el de secciones para mirar o para elegir a dónde viajar |  |
| 0x80040698 | `Plano_TapaDesconocidas` | tapa en el plano las secciones que Kain no conoce |  |
| 0x800412D0 | `Plano_Prepara` | carga las imágenes del plano, MAPNEW0.TIM y MAPNEW1.TIM |  |
| 0x80041444 | `Plano_DibujaParte` | copia a la pantalla la parte del plano que se ve |  |
| 0x80041CF0 | `Plano_PreparaZona` | fondo negro y toda la luz, para dibujar la zona en el plano |  |
| 0x80041DB8 | `Plano_DibujaZona` | dibuja en pequeño la zona donde está Kain |  |
| 0x800425DC | `Plano_DescubreSecciones` | marca como conocidas las secciones de una lista | `Plano_Objetivos.c` |
| 0x8004276C | `Plano_PoneObjetivo` | cambia el objetivo de la historia al n, si el que hay es anterior | `Plano_Objetivos.c` |
| 0x80042800 | `Plano_SubePaleta` | sube los colores de las marcas, con el rojo y el azul cambiados para el objetivo |  |
| 0x80042910 | `Plano_LateObjetivo` | hace latir la marca del objetivo y la del destino elegido |  |

## `Kain_`: El jugador, cómo se mueve, golpea, cambia de forma y muere

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x80013D18 | `Kain_GastaEnergia` | gasta la energía de la forma que lleva y, sin ella, la recupera poco a poco |  |
| 0x80014DEC | `Kain_OfreceEnAltar` | en CASILLA_ALTAR, si el jugador acepta AVISO_ALTAR, cambia vida por objetos, o el cuerpo ajeno por 99 | `Juego_Varios.c` |
| 0x80015094 | `Kain_EmpiezaSacrificio` | al ofrecer un cuerpo ajeno pone en marcha el altar, que se dibuja sobre Kain | `Juego_Varios.c` |
| 0x80024FA0 | `Kain_Dibuja` | dibuja a Kain con todo lo que lleva encima |  |
| 0x80025474 | `Kain_DibujaRastro` | dibuja a Kain con las copias que deja al moverse |  |
| 0x80026590 | `Kain_EmpiezaDestello` | empieza el destello con que Kain salta de sitio, 96 vueltas. En línea en Kain_SufreSuelo y Casilla_Activa | `Kain_Movimiento.c` |
| 0x800265BC | `Kain_AtiendeMando` | lee el mando y hace con Kain lo que toca en esta vuelta | `Kain_Movimiento.c` |
| 0x800272A8 | `Kain_Viaja` | lleva a Kain a otra casilla, sección o mapa | `Kain_Movimiento.c` |
| 0x80027E98 | `Kain_PoneValoresIniciales` | Kain y las variables de la partida al empezar | `Kain_Movimiento.c` |
| 0x80027FFC | `Kain_EmpiezaPrologo` | deja a Kain como al principio, sin poderes, con 20 de vida de 50 y FORMA_PROLOGO | `Kain_Movimiento.c` |
| 0x80028160 | `Kain_EntraEnVecina` | coloca a Kain en el borde contrario al pasar a la sección vecina | `Kain_Movimiento.c` |
| 0x80028358 | `Kain_PreparaSalto` | mira si puede saltar 3 o 4 casillas hacia delante y reserva la última | `Kain_Movimiento.c` |
| 0x80028684 | `Kain_PisaSuelo` | lo que hace el suelo de la casilla en la que está, empujar, resbalar o poner un vídeo | `Kain_Movimiento.c` |
| 0x800289D8 | `Kain_PruebaCasilla` | lo que pasa al ir a entrar en una casilla. Devuelve 0 si se puede | `Kain_Movimiento.c` |
| 0x80029290 | `Kain_AvanzaSolo` | un paso del ataque en que Kain avanza sin el mando | `Kain_Movimiento.c` |
| 0x8002949C | `Kain_DaPaso` | un paso en una dirección, y pasar a la sección vecina al salir del mapa | `Kain_Movimiento.c` |
| 0x80029DAC | `Kain_SufreSuelo` | lo que hace a Kain el suelo que pisa, según el tipo de su casilla | `Kain_Movimiento.c` |
| 0x8002A4C0 | `Kain_Avanza` | una vuelta de Kain y de todos los objetos | `Kain_Movimiento.c` |
| 0x8002A5A8 | `Kain_GolpeaDelante` | golpea a los objetos de las tres casillas de delante | `Kain_Movimiento.c` |
| 0x8002A990 | `Kain_GolpeaAlrededor` | golpea a los objetos de las casillas de alrededor | `Kain_Movimiento.c` |
| 0x8002AB2C | `Kain_GolpeaObjeto` | el golpe de Kain a un objeto, o su muerte | `Kain_Movimiento.c` |
| 0x8002B1E8 | `Kain_IntentaActivar` | aplica la regla de la casilla de delante si Kain no está en el borde del mapa. En línea en Kain_Mueve | `Kain_Movimiento.c` |
| 0x8002B238 | `Kain_Mueve` | mueve a Kain según el mando | `Kain_Movimiento.c` |
| 0x8002B6FC | `Kain_ActivaDelante` | aplica la regla de la casilla de delante, si es ESPECIAL_REGLA y lleva ACTIVA_DELANTE |  |
| 0x8002B7CC | `Kain_AgarraFuente` | en la casilla de una fuente de sangre, Kain empieza a beber de ella |  |
| 0x8002B8B8 | `Kain_OyeCercano` | pone en la cola la voz del personaje que Kain tiene delante |  |
| 0x8002B92C | `Kain_Agarra` | agarra a un objeto que está cerca, aturdido o encadenado |  |
| 0x8002BA00 | `Kain_BuscaCercano` | busca el objeto más cercano delante de Kain |  |
| 0x8002BB70 | `Kain_PoneEnCasilla` | lleva a Kain a una casilla y centra la cámara |  |
| 0x8002BCAC | `Kain_PoneEnPunto` | lleva a Kain a un punto del mapa |  |
| 0x8002BD9C | `Kain_Destella` | un paso del destello de Kain al viajar |  |
| 0x8003052C | `Kain_RecibeGolpe` | un objeto golpea a Kain |  |
| 0x80030ACC | `Kain_CompruebaVida` | si Kain se queda sin vida, empieza su muerte |  |
| 0x80037464 | `Kain_AnimaHachas` | el giro de las hachas, que es su golpe 5. Kain sigue andando mientras gira | `Kain_Animacion.c` |
| 0x8003751C | `Kain_Anima` | avanza un cuadro la animación de Kain según lo que hace | `Kain_Animacion.c` |
| 0x800386A0 | `Kain_AnimaCambio` | avanza la animación del cambio de forma y, al acabar, le pone la nueva | `Kain_Animacion.c` |
| 0x80038CB0 | `Kain_CalculaCuadros` | calcula dónde empieza cada animación en los sprites de la forma de Kain | `Kain_Animacion.c` |
| 0x80038E58 | `Kain_EntraEnObjeto` | Kain pasa a mover a un personaje, su cuerpo se queda donde estaba | `Kain_Animacion.c` |
| 0x80039510 | `Kain_VuelveASuCuerpo` | Kain deja de mover a otro personaje |  |
| 0x800396EC | `Kain_CalculaCuadrosAjenos` | calcula dónde empieza cada animación en el sprite del personaje en cuyo cuerpo entra Kain |  |
| 0x800399E4 | `Kain_CreaDoble` | crea un objeto con el dibujo y la paleta de Kain, que se deshace en trozos |  |
| 0x8003C988 | `Kain_BajaVeneno` | quita una parte del veneno | `Kain_Veneno.c` |
| 0x8003C9DC | `Kain_SufreVeneno` | el veneno quita 10 de vida cada 240 vueltas | `Kain_Veneno.c` |
| 0x80045704 | `Kain_DibujaTeleport` | dibuja a Kain mientras se desvanece con TELEPORT | `Hechizo_Acciones.c` |
| 0x800458CC | `Kain_PoneAlAzar` | pone a Kain en una de las casillas de salto de la sección | `Hechizo_Acciones.c` |
| 0x80045B40 | `Kain_AlargaRastro` | añade una copia más al rastro, hasta cinco. No la llama nadie | `Hechizo_Acciones.c` |
| 0x80045FA0 | `Kain_Muere` | un paso de la muerte de Kain, o RESTORE lo levanta si le queda alguno | `Hechizo_Acciones.c` |
| 0x80049374 | `Kain_CambiaForma` | toma la forma de lobo, niebla, murciélago o disfraz, o la deja |  |
| 0x800496DC | `Kain_PreparaMurcielagos` | coloca los seis murciélagos del vuelo |  |
| 0x800497BC | `Kain_MueveMurcielagos` | un paso de los seis murciélagos y, cuando salen de la vista, el viaje |  |
| 0x8004A2B8 | `Kain_DibujaHumo` | el humo que sube de Kain |  |
| 0x8004A55C | `Kain_DibujaOndas` | la franja animada donde Kain se hunde en CASILLA_AGUA y CASILLA_CHARCO |  |
| 0x8004AA48 | `Kain_DibujaAparece` | dibuja a Kain apareciendo, 128 vueltas |  |
| 0x8004AAD8 | `Kain_DibujaParpadeo` | dibuja a Kain parpadeando mientras no se le puede herir |  |
| 0x8004AB58 | `Kain_SueltaParticulas` | deshace en partículas el cuadro actual de Kain |  |
| 0x8004AE58 | `Kain_EmpiezaVueloForzado` | corta lo que hace y lo convierte en murciélago, para un viaje de la historia |  |
| 0x8004D9B4 | `Kain_RecibeEfecto` | un proyectil golpea a Kain |  |
| 0x800690B8 | `Kain_DaGolpeado` | número del objeto al que llega el golpe de Kain, en 3 x 3 casillas. No la llama nadie |  |
| 0x8006AB50 | `Kain_EstaCerca` | dice si Kain está a menos de unas casillas de un punto | `Moebius.c` |
| 0x8007405C | `Kain_DejaPiezas` | en los Pilares, deja las piezas que trae | `Voz_Escenas.c` |

## `Escena_`: La lista de lo que se dibuja en cada vuelta, de atrás adelante

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8002158C | `Escena_Dibuja` | dibuja lo que hay en el mapa de atrás adelante, fila a fila |  |
| 0x80021B0C | `Escena_ArmaLista` | apunta lo que se ve en la vista y lo ordena por su altura en la pantalla |  |
| 0x80021EDC | `Escena_ApuntaZonas` | apunta en la lista las zonas que se ven |  |
| 0x80022054 | `Escena_ApuntaRecogidas` | apunta en la lista las cosas del suelo que se ven |  |
| 0x80022160 | `Escena_ApuntaEfectos` | apunta en la lista los efectos que se ven |  |
| 0x80022398 | `Escena_ApuntaLuces` | apunta en la lista las luces con dibujo que se ven |  |
| 0x800224B4 | `Escena_Compara` | orden de la lista, por y y después por x |  |

## `Objeto_`: Los personajes y los objetos de la sección

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x80015600 | `Objeto_Retira` | quita a un personaje al acabar su escena, que se desvanece | `Juego_Varios.c` |
| 0x80025848 | `Objeto_Dibuja` | dibuja un objeto con su paleta, su luz y su efecto |  |
| 0x80025C4C | `Objeto_DibujaConParticulas` | dibuja un objeto que se deshace en partículas, según su campo efecto |  |
| 0x80025E5C | `Objeto_DibujaSegunTipo` | elige cómo se dibuja un objeto según su tipo y su fase, y lo deja disparar |  |
| 0x80026088 | `Objeto_DibujaRealce` | lo dibuja más claro si le da un rayo o le quedan vueltas de realce |  |
| 0x80026288 | `Objeto_DibujaNormal` | lo dibuja sin más, o desvaneciéndose si ya está quitado |  |
| 0x8002630C | `Objeto_DibujaParpadeo` | dibuja el cuadro fijo que parpadea al rematarlo |  |
| 0x800264C0 | `Objeto_QuitaParticulas` | quita el objeto que usa un sistema de partículas |  |
| 0x8002C578 | `Objeto_TocaAKain` | dice si su dibujo toca el rectángulo de Kain |  |
| 0x8002C76C | `Objeto_TocaCuadroKain` | dice si su dibujo toca el cuadro de Kain |  |
| 0x8002CC5C | `Objeto_MarcaCasillas` | vuelve a marcar en el mapa la casilla de cada personaje y la de Kain |  |
| 0x8002CDB4 | `Objeto_OlvidaDestinos` | borra los destinos de todos. No la llama nadie |  |
| 0x8002CE08 | `Objeto_AvanzaTodos` | una vuelta de todos los objetos y efectos |  |
| 0x8002D308 | `Objeto_DaPaso` | un paso de un personaje hacia su destino | `Objeto_Movimiento.c` |
| 0x8002D820 | `Objeto_MiraCasilla` | qué encuentra un objeto en una casilla, y el daño si es Kain | `Objeto_Movimiento.c` |
| 0x8002DA38 | `Objeto_DaDireccion` | dirección desde un personaje hacia un punto | `Objeto_Movimiento.c` |
| 0x8002DB04 | `Objeto_DaDireccionCasilla` | dirección de una casilla vista desde un objeto. No la llama nadie | `Objeto_Movimiento.c` |
| 0x8002DBBC | `Objeto_Gira` | lo gira un paso hacia una dirección. No la llama nadie | `Objeto_Movimiento.c` |
| 0x8002DCA4 | `Objeto_Avanza` | una vuelta de un personaje, según su estado | `Objeto_Movimiento.c` |
| 0x8002EB70 | `Objeto_PersigueSiVe` | elige destino, a Kain si lo ve y si no su ruta | `Objeto_Movimiento.c` |
| 0x8002EEE0 | `Objeto_PersigueKain` | elige destino, siempre a Kain, o se queda si huye | `Objeto_Movimiento.c` |
| 0x8002F0FC | `Objeto_PersigueCercano` | elige destino, lo más cercano entre los personajes y Kain | `Objeto_Movimiento.c` |
| 0x8002F2B0 | `Objeto_PersigueSenalado` | elige destino, el más cercano de los personajes que se pueden seguir | `Objeto_Movimiento.c` |
| 0x8002F3AC | `Objeto_AcechaEnZona` | elige destino, escondido hasta que Kain entra en su zona | `Objeto_Movimiento.c` |
| 0x8002FA10 | `Objeto_EligeAtaque` | decide si usa su primer ataque, el segundo o ninguno | `Objeto_Movimiento.c` |
| 0x8002FCD8 | `Objeto_MiraADestino` | dice si mira más o menos hacia su destino | `Objeto_Movimiento.c` |
| 0x8002FD8C | `Objeto_EstaAlineado` | dice si su destino queda justo en la dirección en que mira, para disparar | `Objeto_Movimiento.c` |
| 0x8002FEBC | `Objeto_PuedeCrear` | dice si aún puede crear otro con ATAQUE_CREA | `Objeto_Movimiento.c` |
| 0x8002FEF4 | `Objeto_AlcanzaDestino` | dice si su alcance, en la dirección en que mira, llega a su destino | `Objeto_Movimiento.c` |
| 0x8002FF88 | `Objeto_EmpiezaAtaque` | empieza un ataque y sus esperas | `Objeto_Movimiento.c` |
| 0x80030008 | `Objeto_GolpeaAlrededor` | golpea lo que tiene alrededor | `Objeto_Movimiento.c` |
| 0x800301FC | `Objeto_GolpeaDelante` | golpea lo que tiene delante | `Objeto_Movimiento.c` |
| 0x80030494 | `Objeto_QuitaVida` | quita vida a un personaje, que puede morir |  |
| 0x800309FC | `Objeto_VuelveASuZona` | elige la dirección para no salir de su zona |  |
| 0x80030C68 | `Objeto_SigueEnMapa` | dice si un personaje no está apuntado como quitado |  |
| 0x80030C94 | `Objeto_RevisaQuitados` | al entrar en una sección, quita los que ya no están o los deja más débiles |  |
| 0x80030DE8 | `Objeto_ApuntaQuitado` | apunta o borra que un personaje ya no está | `Objeto_Apariciones.c` |
| 0x80030E64 | `Objeto_DibujaAparece` | lo dibuja cada vez más claro, hasta que se ve del todo | `Objeto_Apariciones.c` |
| 0x80030F24 | `Objeto_DibujaDesvanece` | lo dibuja cada vez más transparente. En línea en Objeto_DibujaSaltoAzar y Objeto_DibujaSaltoKain | `Objeto_Apariciones.c` |
| 0x80030FF0 | `Objeto_PoneAlAzar` | lo pone en una de las casillas de salto de la sección. En línea en Objeto_SaltaAlAzar | `Objeto_Apariciones.c` |
| 0x80031080 | `Objeto_PoneJuntoAKain` | lo pone en la casilla vecina de Kain que manda su ataque. En línea en Objeto_SaltaJuntoAKain | `Objeto_Apariciones.c` |
| 0x800311A8 | `Objeto_DibujaSaltoAzar` | dibuja FASE_VA_AL_AZAR y FASE_LLEGA_AL_AZAR, cuando salta a una casilla al azar | `Objeto_Apariciones.c` |
| 0x800312E0 | `Objeto_DibujaSaltoKain` | dibuja FASE_VA_A_KAIN y FASE_LLEGA_A_KAIN, cuando salta junto a Kain | `Objeto_Apariciones.c` |
| 0x80031418 | `Objeto_SaltaAlAzar` | ATAQUE_SALTA_AL_AZAR, salta a una casilla de salto y vuelve a verse | `Objeto_Apariciones.c` |
| 0x80031528 | `Objeto_SaltaJuntoAKain` | ATAQUE_SALTA_A_KAIN, salta junto a Kain y vuelve a verse | `Objeto_Apariciones.c` |
| 0x800316B8 | `Objeto_PoneEnCasilla` | lleva a un personaje a una casilla | `Objeto_Apariciones.c` |
| 0x80031734 | `Objeto_CreaCopia` | crea un personaje a partir de la plantilla de otro | `Objeto_Apariciones.c` |
| 0x800318F8 | `Objeto_Reaparece` | vuelve a poner en juego un personaje | `Objeto_Apariciones.c` |
| 0x80031A04 | `Objeto_CreaCerca` | crea otro a dos casillas o menos (ATAQUE_CREA) | `Objeto_Apariciones.c` |
| 0x80031B98 | `Objeto_QuitaTipo` | vacía el mapa de quién hay en cada casilla y quita los de un tipo | `Objeto_Apariciones.c` |
| 0x80031C1C | `Objeto_Desaparece` | un personaje muere o desaparece, y se apunta que ya no está | `Objeto_Apariciones.c` |
| 0x80032098 | `Objeto_QuitaSegunHora` | quita los que solo salen de día o solo de noche |  |
| 0x8003378C | `Objeto_RecibeAtaque` | hiere a un personaje con un ataque, sus partículas, su sonido y su luz | `Particula_Sangre.c` |
| 0x80036144 | `Objeto_DibujaLlamas` | dibuja hasta 50 llamas sobre un objeto que arde |  |
| 0x80036CC4 | `Objeto_Anima` | un paso de la animación de un personaje |  |
| 0x80038A5C | `Objeto_CalculaCuadros` | calcula dónde empieza cada animación en los sprites de una plantilla | `Kain_Animacion.c` |
| 0x80039968 | `Objeto_PoneEmpujado` | pone a un personaje en el estado de empujado |  |
| 0x80039984 | `Objeto_DaCuadroGolpeado` | número del primer cuadro de ANIM_EMPUJADO, la de cuando lo golpean |  |
| 0x80043C24 | `Objeto_Dispara` | en el cuadro justo de su ataque lanza su proyectil |  |
| 0x800459B4 | `Objeto_MuevePorPaso` | lo mueve según el cuadro de su animación, hacia delante o hacia atrás | `Hechizo_Acciones.c` |
| 0x8004C290 | `Objeto_DesvaneceQuitado` | desvanece el cuerpo que queda y, en las batallas, trae a otro |  |
| 0x8004C434 | `Objeto_DesvaneceDespellejado` | desvanece al que murió por FLAY, con su cuadro de GLOBMISS.SDR |  |
| 0x8004EDF4 | `Objeto_CreaDePlantilla` | crea un objeto en un píxel a partir de una plantilla | `Objeto_Plantillas.c` |
| 0x8004EEFC | `Objeto_CreaEnBorde` | crea un personaje en el borde de lo que se ve | `Objeto_Plantillas.c` |
| 0x8004F46C | `Objeto_EligeGolpe` | dice cuál de sus dos golpes alcanza a su destino, como Objeto_EligeAtaque con solo ATAQUE_CERCA |  |
| 0x8006AE68 | `Objeto_MandaA` | lo manda andando hacia un píxel, en una dirección |  |
| 0x8006AEDC | `Objeto_EmpiezaCaida` | lo pone en OBJETO_CAE desde el primer cuadro, mirando abajo |  |
| 0x8006B8F0 | `Objeto_CentraEnCasilla` | lo pone en el centro de su casilla |  |
| 0x8006B91C | `Objeto_BuscaHueco` | busca un hueco para otro objeto y lo deja en g_hueco y g_hueco_numero |  |
| 0x800752B4 | `Objeto_PreparaEscena` | lo deja quieto mirando abajo y bloquea el mando |  |
| 0x800752F4 | `Objeto_PoneCuadroInicial` | le pone el primer cuadro de su animación |  |

## `Efecto_`: Los proyectiles y los efectos en marcha

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8002C960 | `Efecto_TocaAKain` | dice si el dibujo de un efecto toca el cuadro de Kain |  |
| 0x8002CAB4 | `Efecto_TocaObjeto` | dice si el dibujo de un efecto toca el de un objeto |  |
| 0x80036570 | `Efecto_PreparaChispas` | prepara las 20 chispas de un choque |  |
| 0x800367A0 | `Efecto_DibujaChispas` | mueve y dibuja las chispas de un choque |  |
| 0x80044440 | `Efecto_Dibuja` | dibuja un efecto según su estado |  |
| 0x8004698C | `Efecto_PoneMancha` | pone una mancha de PUTRESCE en un hueco libre | `Hechizo_Acciones.c` |
| 0x800469D8 | `Efecto_PreparaMancha` | la mancha de PUTRESCE, que alcanza a los de al lado y ocupa 3 x 3 casillas | `Hechizo_Acciones.c` |
| 0x80046C08 | `Efecto_AnimaMancha` | la mancha crece, dura 0x708 vueltas y se borra | `Hechizo_Acciones.c` |
| 0x80047460 | `Efecto_LanzaKain` | Kain lanza el hechizo elegido |  |
| 0x80047684 | `Efecto_LanzaPoseido` | Kain lanza el proyectil del personaje al que mueve |  |
| 0x800479D8 | `Efecto_GolpeaDelante` | golpea lo que hay en la casilla de delante. No la llama nadie |  |
| 0x80047D68 | `Efecto_ChocaEnPunto` | mira si un efecto choca en un punto |  |
| 0x80047F6C | `Efecto_ChocaAlrededor` | mira si un efecto choca con algo de las casillas de alrededor |  |
| 0x800481F8 | `Efecto_ChocaConObjeto` | un efecto choca con un personaje | `Efecto_Impactos.c` |
| 0x800484D0 | `Efecto_GolpeaObjeto` | un efecto golpea a un personaje, y según cuál sea decide cómo muere | `Efecto_Impactos.c` |
| 0x800486D8 | `Efecto_BuscaObjetivo` | el proyectil elige a quién seguir y gira hacia él | `Efecto_Impactos.c` |
| 0x80048B10 | `Efecto_GolpeaZona` | golpea a los personajes de las 7 x 7 casillas de alrededor | `Efecto_Impactos.c` |
| 0x80048C98 | `Efecto_Avanza` | un paso de un proyectil, y lo que pasa al chocar | `Efecto_Impactos.c` |
| 0x80048FF0 | `Efecto_Rebota` | REPEL devuelve un proyectil al doble de velocidad |  |
| 0x8004AB98 | `Efecto_GiraHaciaObjetivo` | gira el dibujo de un proyectil hacia donde va |  |
| 0x8004D8F8 | `Efecto_PreparaTodos` | vacía la lista de efectos y prepara sus polígonos |  |
| 0x8004D978 | `Efecto_QuitaDeKain` | quita los efectos que ha lanzado Kain |  |
| 0x8004DC14 | `Efecto_LanzaObjeto` | un personaje lanza un proyectil |  |
| 0x8004E21C | `Efecto_GolpeaAlSalir` | si Kain está pegado al que lanza, el proyectil le da nada más salir |  |
| 0x8004E31C | `Efecto_Anima` | un paso de un proyectil y su cuadro |  |
| 0x8004E5B0 | `Efecto_SigueLanzamiento` | lleva el proyectil con Kain mientras lo lanza y lo suelta al acabar |  |

## `Hechizo_`: Lo que hace cada hechizo u objeto que se usa

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x80013FCC | `Hechizo_ApagaTodos` | al acabarse la energía apaga las formas que gastan, BEGUILE y LIGHT |  |
| 0x8003E9B0 | `Hechizo_Elige` | carga el sprite del hechizo elegido y ajusta a Kain | `Inventario_ListaRapida.c` |
| 0x80042D7C | `Hechizo_VaciaPropio` | vacía el efecto que va sobre Kain |  |
| 0x80042DCC | `Hechizo_BorraPoligono` | borra el polígono del efecto que se dibuja sobre Kain |  |
| 0x80042DF4 | `Hechizo_PreparaPoligonos` | prepara los polígonos de los rayos y del dibujo de detrás y delante de Kain |  |
| 0x80042E78 | `Hechizo_LlenaEnergia` | ENERBANK, llena la energía |  |
| 0x80042F68 | `Hechizo_Usa` | usa el hechizo o el objeto elegido, si hay energía o cargas |  |
| 0x8004330C | `Hechizo_HaceTeleport` | TELEPORT, lleva a Kain a la sección 11 del mapa 6 |  |
| 0x80043394 | `Hechizo_DibujaDetras` | dibuja los efectos que van detrás de Kain |  |
| 0x800435FC | `Hechizo_DibujaDelante` | dibuja los efectos que van delante de Kain |  |
| 0x800446FC | `Hechizo_PreparaRayos` | LITENING, prepara los 8 rayos |  |
| 0x80044CB8 | `Hechizo_MataTodos` | DEATHMIX y BLSHOWER, dejan sin vida a todos los personajes que se ven | `Hechizo_Acciones.c` |
| 0x80044EC4 | `Hechizo_MueveRayos` | LITENING, un paso de los 8 rayos | `Hechizo_Acciones.c` |
| 0x8004565C | `Hechizo_TineKain` | cambia la paleta de Kain mientras dura el efecto que lleva encima | `Hechizo_Acciones.c` |
| 0x80045950 | `Hechizo_CargaTeleport` | carga la sección 11 del mapa 6 y sube la vida al menos a la mitad | `Hechizo_Acciones.c` |
| 0x80045AA8 | `Hechizo_CuraVida` | RESTORE, un tercio de la vida máxima | `Hechizo_Acciones.c` |
| 0x80045AE4 | `Hechizo_CuraVeneno` | ANTITOXN, quita el veneno | `Hechizo_Acciones.c` |
| 0x80045AF8 | `Hechizo_ParalizaObjeto` | SLOWCHAR, el personaje no se mueve durante 600 vueltas | `Hechizo_Acciones.c` |
| 0x80045B98 | `Hechizo_FrenaObjetos` | STOPTIME, los personajes van a un cuarto de su velocidad (FRENA_) | `Hechizo_Acciones.c` |
| 0x80045DF8 | `Hechizo_PoseeDoble` | SPWRACK, Kain mueve al personaje, con el doble de vida y de fuerza | `Hechizo_Acciones.c` |
| 0x80045E6C | `Hechizo_RemataObjeto` | SPDEATH, acaba con un personaje al que ha dejado sin vida | `Hechizo_Acciones.c` |
| 0x80045EE0 | `Hechizo_PoseeObjeto` | CONTROL, Kain mueve al personaje y gasta la energía al alcanzarlo | `Hechizo_Acciones.c` |
| 0x80045F80 | `Hechizo_AturdeObjeto` | STUN, deja aturdido a un personaje | `Hechizo_Acciones.c` |
| 0x800471A0 | `Hechizo_PreparaBeguile` | prepara la animación de BEGUILE.SDR | `Hechizo_Acciones.c` |
| 0x80047254 | `Hechizo_DibujaBeguile` | dibuja la animación de BEGUILE.SDR sobre Kain | `Hechizo_Acciones.c` |
| 0x8004737C | `Hechizo_CargaBeguile` | carga BEGUILE.SDR | `Hechizo_Acciones.c` |
| 0x80047C94 | `Hechizo_EmpiezaPropio` | empieza la animación de un hechizo que actúa sobre Kain |  |
| 0x80048288 | `Hechizo_AlcanzaObjeto` | lo que hace cada hechizo al alcanzar a un personaje | `Efecto_Impactos.c` |
| 0x80049024 | `Hechizo_AnimaPropio` | anima el hechizo sobre Kain y al acabar hace lo que toca |  |

## `Particula_`: Las nubes de partículas y el tiempo que hace

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x800325E8 | `Particula_PreparaTiles` | prepara las dos listas de 768 TILE, una para los cuerpos y otra para la sangre |  |
| 0x80032660 | `Particula_PreparaDeSprite` | hace partículas con los píxeles de un sprite |  |
| 0x800330E0 | `Particula_PreparaSangre` | pone la sangre de un objeto, del color que manda su campo sangre |  |
| 0x80033C90 | `Particula_MueveSangre` | mueve y dibuja la sangre que salta | `Particula_Sangre.c` |
| 0x80033FD8 | `Particula_MueveCuerpo` | mueve y dibuja los píxeles en que se deshace un cuerpo, o Kain | `Particula_Sangre.c` |
| 0x80034824 | `Particula_MueveTrozos` | mueve, gira y dibuja los seis trozos de 48 x 48 de un cuerpo | `Particula_Sangre.c` |
| 0x80034D08 | `Particula_LlevaAKain` | lleva la sangre hasta Kain. Devuelve 1 cuando ha llegado toda | `Particula_Sangre.c` |
| 0x800351C0 | `Particula_HayPixelEnCuadrado` | dice si un cuadrado del cuadro tiene algún píxel. No la llama nadie | `Particula_Sangre.c` |
| 0x8003525C | `Particula_HayPixel` | dice si un bloque de 2 x 2 píxeles del cuadro tiene algo | `Particula_Sangre.c` |
| 0x800352E0 | `Particula_TomaColor` | da a una partícula el color de su píxel en el cuadro | `Particula_Sangre.c` |
| 0x800353E0 | `Particula_DaOrigen` | sitio en la pantalla del cuadro de un objeto, de donde salen sus partículas | `Particula_Sangre.c` |
| 0x8003548C | `Particula_Avanza` | un paso de un sistema de partículas según su tipo. Devuelve 1 si ha acabado | `Particula_Sangre.c` |
| 0x80035A90 | `Particula_AtiendeObjeto` | un paso de las partículas de un objeto y lo que le pasa cuando acaban | `Particula_Sangre.c` |
| 0x80035F10 | `Particula_DibujaKain` | dibuja las de Kain mientras se apagan. No la llama nadie |  |
| 0x80036C10 | `Particula_QuitaTodas` | acaba con todos los objetos que se deshacen y suelta los cuatro sistemas |  |
| 0x8003D190 | `Particula_PreparaTiempo` | prepara las partículas del tiempo que hace en la sección | `Particula_Tiempo.c` |
| 0x8003D1E0 | `Particula_EmpiezaTiempo` | crea al azar las gotas, los copos o las brasas que caen | `Particula_Tiempo.c` |
| 0x8003D59C | `Particula_MueveTiempo` | un paso de la lluvia, la nieve o el fuego, con sus rayos | `Particula_Tiempo.c` |
| 0x8003DB7C | `Particula_AnimaLlama` | una de las ocho llamas que caen con TIEMPO_FUEGO, una de ellas sobre Kain |  |
| 0x8004A7F0 | `Particula_DibujaHumo` | una columna de humo, en cualquier sitio |  |
| 0x8004AFA0 | `Particula_ReservaSistema` | reserva uno de los cuatro sistemas de partículas, o devuelve -1 |  |

## `Casilla_`: Las casillas especiales

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x80026E58 | `Casilla_Activa` | lo que hace una casilla especial, viajar, hablar, enseñar una imagen o aplicar una regla | `Kain_Movimiento.c` |
| 0x8002DB68 | `Casilla_DaDireccion` | dirección de un punto visto desde otro | `Objeto_Movimiento.c` |
| 0x8004C0E0 | `Casilla_ApuntaHecha` | apunta que Kain ya usó una casilla especial |  |
| 0x8004C11C | `Casilla_MarcaHechas` | al cargar la sección, marca las casillas especiales ya usadas |  |
| 0x8006B6CC | `Casilla_BuscaCercaDeKain` | busca al azar una casilla libre a r o menos de Kain, cinco intentos |  |

## `Regla_`: Las casillas que cambian el mapa, como puertas y resortes

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8002734C | `Regla_Aplica` | aplica una regla, cambia la casilla y avisa a su señal | `Kain_Movimiento.c` |
| 0x80027B8C | `Regla_RevisaLuna` | aplica las reglas que dependen de la noche y de la luna | `Kain_Movimiento.c` |
| 0x80027D00 | `Regla_EstaPuesta` | dice si una regla está aplicada | `Kain_Movimiento.c` |
| 0x8002C33C | `Regla_AplicaNumero` | aplica las reglas que tienen un número |  |

## `Senal_`: Las señales del mapa, un bit cada una, que mueven reglas, relojes y casillas

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8002753C | `Senal_Cambia` | apaga, enciende o invierte una señal y mueve lo que depende de ella | `Kain_Movimiento.c` |
| 0x80027D2C | `Senal_EstaPuesta` | dice si una señal está encendida | `Kain_Movimiento.c` |
| 0x80027D58 | `Senal_CompruebaFinal` | enciende la señal final de la sección si se cumplen sus condiciones, con SKEY2 | `Kain_Movimiento.c` |
| 0x8002C12C | `Senal_AvanzaRelojes` | avanza los relojes que cambian casillas a ratos |  |
| 0x8002C49C | `Senal_AcabaRelojes` | al salir de la sección, da por acabados los relojes en marcha que no se repiten |  |

## `Recogida_`: Lo que hay por el suelo para recoger, vida, energía y objetos

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x800224FC | `Recogida_Dibuja` | dibuja una cosa del suelo según lo que da |  |
| 0x80022CC8 | `Recogida_DibujaObjeto` | dibuja un objeto del inventario, que da vueltas |  |
| 0x80023048 | `Recogida_DibujaEnergia` | dibuja uno de los cinco que dan energía, con su luz de color |  |
| 0x800233D4 | `Recogida_BalanceaEnergia` | un paso del balanceo de los que dan energía |  |
| 0x80023544 | `Recogida_DibujaVida` | dibuja uno de los tres que dan vida, con luz roja |  |
| 0x80023800 | `Recogida_BalanceaVida` | un paso del balanceo de los que dan vida |  |
| 0x80023970 | `Recogida_GiraObjeto` | un paso de la vuelta que dan los objetos, que se estrechan y se ensanchan |  |
| 0x80023AF0 | `Recogida_DibujaEnergiaMax` | dibuja el que sube la energía máxima, con luz que cambia de color |  |
| 0x80023EB0 | `Recogida_MueveEnergiaMax` | un paso de la subida y el color del que da energía máxima |  |
| 0x80024098 | `Recogida_DibujaVidaMax` | dibuja el que sube la vida máxima, con luz amarilla |  |
| 0x8002431C | `Recogida_MueveVidaMax` | un paso de la subida del que da vida máxima |  |
| 0x8002446C | `Recogida_DibujaSinLuz` | como Recogida_DibujaVida, sin luz ni balanceo. Nadie la llama |  |
| 0x80024F04 | `Recogida_PreparaPoligono` | prepara los dos polígonos de una clase de cosa del suelo |  |
| 0x8004BF90 | `Recogida_QuitaHechas` | quita del suelo lo que Kain ya había recogido |  |

## `Zona_`: Las zonas del mapa que se empujan, se golpean o se abren

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x800227E8 | `Zona_Dibuja` | dibuja una zona del mapa, que puede estar cayendo |  |
| 0x8004A0D0 | `Zona_Golpea` | Kain golpea una zona que se rompe |  |
| 0x8004BFFC | `Zona_AbreHechas` | al cargar la sección, abre las zonas que ya se abrieron |  |
| 0x8004C5C8 | `Zona_Empuja` | empuja un paso el bloque de una zona |  |
| 0x8004C9E8 | `Zona_Busca` | busca la zona de una casilla, y si a Kain le falta nivel para moverla |  |
| 0x8004D4E4 | `Zona_Activa` | abre una zona y saca lo que guarda | `Inventario_Hallazgos.c` |
| 0x8004D630 | `Zona_BuscaDelante` | busca la zona que Kain tiene delante |  |
| 0x8004D814 | `Zona_MarcaTodas` | marca en el mapa las zonas que siguen cerradas |  |

## `Batalla_`: Las batallas entre dos bandos del mapa 44

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8004EAAC | `Batalla_EsDelBando1` | dice si un tipo de personaje es del bando 1 en la batalla. En línea en Batalla_Prepara | `Batalla_Bandos.c` |
| 0x8004EAE4 | `Batalla_Empieza` | los primeros de cada bando, según la batalla. En línea en Batalla_Prepara | `Batalla_Bandos.c` |
| 0x8004EBD0 | `Batalla_Prepara` | reparte las plantillas en dos bandos, les da refuerzos y trae a los primeros | `Batalla_Bandos.c` |
| 0x8004ED94 | `Batalla_CreaPrimero` | crea el primero en medio de la vista |  |

## `Jefe_`: Las luchas del mapa 5, lo que es común a varias

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8005A640 | `Jefe_Prepara` | prepara la lucha de una sección del mapa 5 | `Jefe_Preparacion.c` |
| 0x8005A998 | `Jefe_CargaImagen` | carga la imagen de la lucha, NUPPIES.TIM con Nupraptor y MALEKS.TIM con Malek | `Jefe_Preparacion.c` |
| 0x8005EE98 | `Jefe_DibujaAparece` | dibuja un efecto que aparece, primero sumado al fondo. Lo usan Nupraptor y DeJoule |  |
| 0x8005EF24 | `Jefe_DibujaDesvanece` | dibuja un efecto que se desvanece. Lo usan Nupraptor y DeJoule |  |

## `Nupraptor_`: La lucha contra Nupraptor, en la sección 0

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8005DE5C | `Nupraptor_Avanza` | un paso de la lucha, lanza la fila o el corro que toca |  |
| 0x8005DF28 | `Nupraptor_LanzaFila` | pone una fila de nueve efectos de un lado a otro de la sala |  |
| 0x8005E2A4 | `Nupraptor_MueveFila` | un paso de un efecto de la fila, que cruza la sala y golpea a Kain |  |
| 0x8005EC74 | `Nupraptor_DibujaFila` | coloca y dibuja un efecto de la fila, con su luz |  |
| 0x8005EFAC | `Nupraptor_DaVueltaFilas` | las filas en marcha dan la vuelta cuando Nupraptor cambia de lado |  |
| 0x8005F0DC | `Nupraptor_FilaTocaAKain` | dice si Kain está en una casilla |  |
| 0x8005F114 | `Nupraptor_GolpeaConFila` | golpe a Kain de un efecto de la fila, 5 o 10 de vida |  |
| 0x8005F1E4 | `Nupraptor_ApagaEfectos` | apaga las filas y los corros. En línea en Nupraptor_RecibeGolpe | `Nupraptor_Corro.c` |
| 0x8005F24C | `Nupraptor_LanzaCorro` | pone cuatro efectos alrededor de Nupraptor | `Nupraptor_Corro.c` |
| 0x8005F390 | `Nupraptor_MueveCorro` | un efecto del corro, que gira alrededor de Nupraptor y luego sale recto | `Nupraptor_Corro.c` |
| 0x8005F934 | `Nupraptor_DibujaCorro` | coloca y dibuja un efecto del corro, con su luz | `Nupraptor_Corro.c` |
| 0x8005FAE4 | `Nupraptor_CorroTocaAKain` | dice si Kain está en una casilla y hace sonar su herida | `Nupraptor_Corro.c` |
| 0x8005FB3C | `Nupraptor_GolpeaConCorro` | golpe a Kain de un efecto del corro, 20 de vida | `Nupraptor_Corro.c` |
| 0x8005FC50 | `Nupraptor_DibujaSalto` | dibuja a Nupraptor mientras se desvanece y aparece en otra casilla, y pasa de fase | `Nupraptor_Corro.c` |
| 0x8005FFAC | `Nupraptor_EmpujaAKain` | empuja a Kain hacia atrás. En línea en Nupraptor_RecibeGolpe | `Nupraptor_Corro.c` |
| 0x8006001C | `Nupraptor_RecibeGolpe` | lo que hace Nupraptor cuando Kain lo golpea, salta de sitio cinco veces y a la sexta cae | `Nupraptor_Corro.c` |

## `Malek_`: La lucha contra Malek, en la sección 1

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x80046DB4 | `Malek_PoneProyectil` | pone en Malek los datos de uno de sus dos disparos, el abanico o el solo | `Hechizo_Acciones.c` |
| 0x80046E5C | `Malek_DisparaAbanico` | Malek lanza tres proyectiles en abanico, o uno | `Hechizo_Acciones.c` |
| 0x80069024 | `Malek_Avanza` | un paso de Malek mientras lucha |  |
| 0x80069224 | `Malek_Empieza` | pone a cero las cuentas de la lucha |  |
| 0x80069260 | `Malek_AtiendeGolpe` | cuenta los empujones, al tercero cae y a la tercera caída cambia de fase |  |
| 0x800694E8 | `Malek_RepiteAtaque` | repite su ataque hacia Kain, una vez más por cada caída |  |
| 0x80069634 | `Malek_SigueFase` | cuando ya ha caído tres veces, vuelve a su sitio y prepara el barrido |  |
| 0x80069858 | `Malek_EmpiezaBarrido` | prepara su último ataque y pasa al siguiente objetivo de la historia |  |
| 0x80069984 | `Malek_AnimaBarrido` | dos filas que crecen a los lados y bajan por la sala |  |
| 0x80069DA0 | `Malek_GolpeaBarrido` | golpe de las dos filas a Kain, 15 de vida, y a los demás objetos |  |

## `DeJoule_`: La lucha contra DeJoule y Bane, en la sección 20, lo de DeJoule

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8006C368 | `DeJoule_LanzaCorro` | pone ocho efectos alrededor de DeJoule, o dieciséis la segunda vez |  |
| 0x8006C50C | `DeJoule_MueveCorro` | un efecto del corro, que gira alrededor de DeJoule y la protege |  |
| 0x8006C7D4 | `DeJoule_DibujaCorro` | coloca y dibuja un efecto del corro, con su luz |  |
| 0x8006C928 | `DeJoule_CorroTocaAKain` | dice si Kain está en una casilla |  |
| 0x8006C960 | `DeJoule_GastaProyectil` | quita el proyectil de Kain que da en el corro |  |
| 0x8006C9E0 | `DeJoule_GastaCorro` | apaga el efecto del corro al que da un proyectil |  |
| 0x8006CA60 | `DeJoule_GolpeaConCorro` | golpe a Kain de un efecto del corro, 20 de vida |  |
| 0x8006CB50 | `DeJoule_RecibeGolpe` | lo que hace DeJoule cuando Kain la golpea, la primera vez recupera la vida y pone otro corro, y a la segunda cae |  |
| 0x8006CC3C | `DeJoule_ApagaCorro` | apaga todos los efectos del corro |  |
| 0x8006CC74 | `DeJoule_EnciendeCorro` | vuelve a encender los efectos del corro |  |

## `Bane_`: La misma lucha, lo de Bane

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8004A6A4 | `Bane_DibujaOndas` | la franja animada donde Bane se hunde en uno de sus charcos (CASILLA_CHARCO) |  |
| 0x8006BF78 | `Bane_Avanza` | Bane salta por la sala y deja un charco donde cae |  |
| 0x8006C0F0 | `Bane_PoneCharco` | pone un charco (CASILLA_CHARCO) y arregla los bordes de los de al lado |  |

## `Azimuth_`: La lucha contra Azimuth, en la sección 2

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x80069F30 | `Azimuth_DibujaSalto` | dibuja a Azimuth mientras se desvanece y pasa al otro lado de la sala |  |
| 0x8006A050 | `Azimuth_DibujaAparece` | dibuja a uno que aparece y lo deja listo. No la llama nadie |  |
| 0x8006A0A8 | `Azimuth_LlamaAyudante` | trae a un demonio morado a una de cuatro casillas, si hay menos de dos |  |
| 0x8006A1F4 | `Azimuth_DibujaCaidaAyudante` | dibuja a un ayudante que cae, se aclara y se desvanece |  |
| 0x8006A380 | `Azimuth_CreaAyudante` | crea al ayudante a partir de una plantilla |  |
| 0x8006A4C8 | `Azimuth_EsquivaEfectos` | si se le acerca un proyectil a cuatro casillas, salta al otro lado |  |

## `Elzevir_`: La lucha contra Elzevir, en la sección 7

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8006B9FC | `Elzevir_Avanza` | Elzevir va a por Kain y, si falta alguno de sus cuatro ayudantes, vuelve a su sitio a levantarlo |  |
| 0x8006BBB4 | `Elzevir_AvanzaAyudante` | el osito sigue a Kain 600 vueltas y revienta |  |
| 0x8006BCCC | `Elzevir_LevantaMuerto` | hace levantarse a uno de los cuatro muñecos |  |
| 0x8006BDDC | `Elzevir_LlamaAyudante` | cuando Kain golpea a Elzevir, sale un osito y la señal 0x26D se enciende 30 vueltas |  |
| 0x8006BF3C | `Elzevir_RevientaAyudante` | el osito cae y, con v a 1, sujeta a Kain hasta que le da |  |

## `William_`: William, en las secciones 21 y 31

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8006D240 | `William_Empieza` | coloca a William y a Moebius, que hablan en la sección 31 | `William.c` |
| 0x8006D29C | `William_AvisaCaida` | cuando William acaba de caer, enciende la señal 0x5FE | `William.c` |
| 0x8006D2DC | `William_Avanza` | en la sección 31, espera a que callen las voces, y entonces Moebius desaparece y William se va | `William.c` |

## `Moebius_`: La lucha contra Moebius, en las secciones 3 a 6 y 16

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8006A588 | `Moebius_Avanza` | un paso de la lucha |  |
| 0x8006A720 | `Moebius_LlamaAyudantes` | si Kain se acerca, dice su voz y trae a los ayudantes de la sección | `Moebius.c` |
| 0x8006A95C | `Moebius_SeVa` | sin ayudantes y con Kain cerca se desvanece y enciende su señal, y en la última sección vuelve a salir para el golpe final | `Moebius.c` |
| 0x8006ABB0 | `Moebius_CuentaObjetos` | cuenta los objetos que quedan en la sección | `Moebius.c` |
| 0x8006AC18 | `Moebius_PreparaAyudantes` | dónde salen los ayudantes de las secciones 5, 6 y 16 | `Moebius.c` |
| 0x8006ACEC | `Moebius_Habla` | dice las frases de Moebius en las dos primeras secciones, cuando Kain se acerca | `Moebius.c` |
| 0x8006ADF0 | `Moebius_PoneEtapa` | qué etapa de la lucha es cada sección, de -2 a 2 | `Moebius.c` |

## `Mortanius_`: La lucha contra Mortanius, en la sección 10

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8006AF38 | `Mortanius_Avanza` | un paso de la lucha |  |
| 0x8006B058 | `Mortanius_LlamaPrimeros` | trae a los dos primeros ayudantes cuando Kain se acerca |  |
| 0x8006B1FC | `Mortanius_LlamaMas` | los dos primeros, por turno, traen a otros esqueletos, cuatro a la vez y diez en total |  |
| 0x8006B364 | `Mortanius_CuentaAyudantes` | cuenta los esqueletos que quedan |  |
| 0x8006B3CC | `Mortanius_LuchaSolo` | la segunda fase, pone copias suyas junto a Kain y, si cae, se levanta dos veces |  |
| 0x8006B7E8 | `Mortanius_DaRadio` | según lo cerca que está de Kain, acorta la espera y da el radio de su próxima copia |  |
| 0x8006B9A8 | `Mortanius_Empieza` | pone las cuentas de la lucha |  |

## `Unspoken_`: La última lucha, contra Unspoken (Mortanius transformado), en la sección 12

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8006CC98 | `Unspoken_Avanza` | un paso de la lucha, se esconde, aparece junto a Kain y lo ataca | `Unspoken.c` |
| 0x8006CF9C | `Unspoken_SeEsconde` | mientras está escondido no se ve ni se le puede golpear | `Unspoken.c` |
| 0x8006D07C | `Unspoken_Empieza` | pone las cuentas de la lucha | `Unspoken.c` |
| 0x8006D0C0 | `Unspoken_SacudeVista` | en el cuadro 49 de su animación, sacude el tamaño de la vista |  |

## `Marcador_`: La vida, la energía y lo elegido, a la derecha de la pantalla

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8001E44C | `Marcador_DibujaRetrato` | dibuja a Kain con su arma y su armadura, STWADmn.TIM |  |
| 0x80020004 | `Marcador_CargaPartes` | carga VORTOUT.ALL, los cuadros de las partes que se mueven | `Sprite_Lectura.c` |
| 0x80039BA0 | `Marcador_PreparaSprites` | prepara los ocho SPRT con que se dibuja |  |
| 0x80039D38 | `Marcador_CalculaPaginas` | calcula sus seis páginas de textura y los DR_MODE de las tres primeras |  |
| 0x80039E90 | `Marcador_DibujaFranja` | dibuja la franja izquierda de la pantalla |  |
| 0x80039F0C | `Marcador_CargaImagenes` | carga las imágenes del marcador, GAME/GAM.ALL y las que se animan (MARCADOR_) |  |
| 0x8003A068 | `Marcador_SubePaletaTramo` | sube la paleta de los tramos de energía, con los seis últimos colores semitransparentes |  |
| 0x8003A0C0 | `Marcador_Atiende` | una vuelta del marcador |  |
| 0x8003A1E4 | `Marcador_RevisaCambios` | mira qué partes han cambiado |  |
| 0x8003A4FC | `Marcador_DibujaCambios` | dibuja las partes que han cambiado |  |
| 0x8003A5F0 | `Marcador_CopiaFranja` | copia el marcador de un búfer al otro |  |
| 0x8003A650 | `Marcador_SigueGolpes` | mueve la pieza de arriba según los golpes seguidos que lleva Kain |  |
| 0x8003A724 | `Marcador_PoneVida` | calcula la altura de la barra de vida |  |
| 0x8003A854 | `Marcador_PoneVidaMax` | calcula la altura del tope de la vida |  |
| 0x8003A8B4 | `Marcador_PoneEnergia` | calcula la altura de la barra de energía |  |
| 0x8003A904 | `Marcador_PoneEnergiaMax` | calcula los tramos de la barra de energía |  |
| 0x8003A950 | `Marcador_MueveVida` | acerca un paso la barra de vida a su altura |  |
| 0x8003A9E8 | `Marcador_SubeVidaMax` | sube un paso el tope de la vida |  |
| 0x8003AA18 | `Marcador_MueveEnergia` | acerca un paso la barra de energía a su altura |  |
| 0x8003AA90 | `Marcador_SubeEnergiaMax` | añade un tramo a la barra de energía |  |
| 0x8003AB14 | `Marcador_EmpiezaTramo` | empieza la animación del tramo de energía que ha cambiado |  |
| 0x8003AB70 | `Marcador_AnimaPartes` | avanza las partes que se mueven y dibuja las que cambian de cuadro |  |
| 0x8003AD6C | `Marcador_TineSangre` | tiñe la sangre que cae, verde con veneno y gris con la negra |  |
| 0x8003AF84 | `Marcador_DibujaTramo` | dibuja un tramo de la barra de energía mientras se mueve |  |
| 0x8003B3BC | `Marcador_DibujaSalpicadura` | dibuja la salpicadura de la sangre al llegar abajo |  |
| 0x8003B76C | `Marcador_PintaVida` | pinta una línea más, o una menos, de la barra de vida |  |
| 0x8003B864 | `Marcador_PintaVidaMax` | hace crecer el tubo de la vida hasta su máximo |  |
| 0x8003BA0C | `Marcador_DibujaTapa` | dibuja la tapa del tubo de la vida |  |
| 0x8003BA84 | `Marcador_DibujaReloj` | dibuja la hora y la fase de la luna |  |
| 0x8003BC5C | `Marcador_PintaEnergia` | pinta una línea de la barra de energía |  |
| 0x8003BDC4 | `Marcador_EmpiezaSangre` | empieza la sangre que cae en la barra de vida |  |
| 0x8003BDE8 | `Marcador_RepiteSalpicadura` | vuelve a empezar la salpicadura mientras cae sangre |  |
| 0x8003BE28 | `Marcador_DibujaPieEnergia` | dibuja el pie de la barra de energía |  |
| 0x8003BE60 | `Marcador_DibujaGolpes` | dibuja la pieza de arriba, la de los golpes seguidos | `Marcador_Golpes.c` |
| 0x8003BEEC | `Marcador_PreparaSangre` | dibuja la pieza de arriba y sube a la VRAM el cuadro de la sangre | `Marcador_Golpes.c` |
| 0x8003C054 | `Marcador_BorraSangre` | repinta el fondo donde caía la sangre |  |
| 0x8003C14C | `Marcador_DibujaSangre` | dibuja la sangre que cae con el sitio y el tamaño de su cuadro |  |
| 0x8003C214 | `Marcador_ColocaSangre` | recorta la sangre que cae donde empieza el tubo de la vida |  |
| 0x8003C438 | `Marcador_DibujaSangreDentro` | dibuja la sangre que ya cae por dentro del tubo |  |
| 0x8003C50C | `Marcador_GuardaPaletas` | guarda las paletas de la sangre y de la vida antes de teñirlas |  |
| 0x8003C788 | `Marcador_PintaVeneno` | tiñe la barra de vida según el veneno que queda | `Kain_Veneno.c` |
| 0x8003C868 | `Marcador_SubeVeneno` | sube la franja del veneno por la barra de vida. En línea en Kain_SufreVeneno | `Kain_Veneno.c` |
| 0x8003EBB8 | `Marcador_DibujaElegido` | dibuja el hechizo u objeto elegido | `Inventario_ListaRapida.c` |
| 0x80068908 | `Marcador_Reinicia` | deja el marcador como al empezar la partida |  |

## `Inventario_`: El inventario, lo que tiene Kain y las listas rápidas

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x80014D94 | `Inventario_DaVarios` | da varias veces el mismo objeto. En línea en Kain_OfreceEnAltar | `Juego_Varios.c` |
| 0x8001B8C0 | `Inventario_Abre` | el inventario, de principio a fin | `Inventario_Menu.c` |
| 0x8001BEC0 | `Inventario_Vacia` | deja a Kain solo con lo que tiene al empezar | `Inventario_Menu.c` |
| 0x8001BFD8 | `Inventario_CalculaPaginas` | calcula las páginas de textura del inventario | `Inventario_Menu.c` |
| 0x8001C16C | `Inventario_CargaImagenes` | carga GAME/VORTTIM.ALL | `Inventario_Menu.c` |
| 0x8001C3DC | `Inventario_PreparaIconos` | da a los tres iconos del inventario sus tres secuencias de cuadros | `Inventario_Menu.c` |
| 0x8001C51C | `Inventario_ReparteIconos` | carga los iconos del inventario y reparte sus fichas y sus píxeles | `Inventario_Menu.c` |
| 0x8001C5A4 | `Inventario_PreparaPrimitivas` | prepara los sprites del inventario | `Inventario_Menu.c` |
| 0x8001C8A4 | `Inventario_AbreLista` | la lista de objetos o la de hechizos | `Inventario_Menu.c` |
| 0x8001CD20 | `Inventario_AbreEquipo` | la lista de armas y armaduras | `Inventario_Menu.c` |
| 0x8001D170 | `Inventario_AbreFicha` | la ficha de un objeto, ITEMnn.TIM, con su voz |  |
| 0x8001D650 | `Inventario_EligeHueco` | deja elegir en qué hueco de la lista rápida se pone un objeto |  |
| 0x8001D900 | `Inventario_DibujaHuecos` | dibuja los cuatro huecos de una lista rápida |  |
| 0x8001DB7C | `Inventario_MueveCursor` | mueve el cursor de una lista de la que se ven tres líneas |  |
| 0x8001DC2C | `Inventario_DibujaLista` | dibuja los tres objetos que se ven de una lista |  |
| 0x8001DF2C | `Inventario_LeeLista` | dice qué hay en un sitio de una de las tres listas |  |
| 0x8001DF7C | `Inventario_RefrescaPantalla` | vuelve a dibujar el fondo del inventario |  |
| 0x8001E144 | `Inventario_DibujaElegido` | dibuja el sprite de la lista elegida, detrás de su icono |  |
| 0x8001E1FC | `Inventario_AnimaIconos` | avanza y dibuja los iconos que se están moviendo |  |
| 0x8001E35C | `Inventario_DibujaIconos` | dibuja quietos los iconos que no se mueven |  |
| 0x8001E58C | `Inventario_DibujaKain` | dibuja a Kain con su armadura y su arma, INV_WADn.TIM e INVWEAPn.TIM |  |
| 0x8001E7C8 | `Inventario_SubeRapida` | sube a la VRAM el dibujo del objeto elegido en una lista rápida, en color y en gris |  |
| 0x8001E9A8 | `Inventario_DibujaCantidad` | dibuja cuántos quedan de un objeto |  |
| 0x8001EC18 | `Inventario_DibujaFlechas` | dibuja las flechas de los lados de la lista, encendidas si hay más objetos hacia ese lado |  |
| 0x8001ED10 | `Inventario_DibujaPiezas` | dibuja las piezas que Kain ha dejado en los Pilares |  |
| 0x8001EFC0 | `Inventario_SubeImagen` | sube a la VRAM los píxeles de un objeto |  |
| 0x8001F154 | `Inventario_DibujaIcono` | dibuja un icono en su sitio | `Sprite_Lectura.c` |
| 0x8001F9C4 | `Inventario_CargaIconos` | carga VORTITEM.ALL, los dibujos de los objetos y de los iconos | `Sprite_Lectura.c` |
| 0x8003DF84 | `Inventario_AbreRapida` | abre una de las listas rápidas, en cruz, durante la partida |  |
| 0x8003E590 | `Inventario_PreparaRapida` | prepara los sprites de la lista rápida |  |
| 0x8003E658 | `Inventario_CargaRapida` | carga STATOBJS.SDP, los dibujos de la lista rápida |  |
| 0x8003E6C4 | `Inventario_DibujaRapida` | dibuja los cinco objetos de una lista rápida | `Inventario_ListaRapida.c` |
| 0x8003EF0C | `Inventario_DibujaMarcoRapida` | dibuja el marco de una lista rápida | `Inventario_ListaRapida.c` |
| 0x8004CB1C | `Inventario_RecogeDelSuelo` | Kain recoge el objeto del suelo de su casilla | `Inventario_Hallazgos.c` |
| 0x8004CDFC | `Inventario_Da` | da a Kain lo que dice un número, hechizo, objeto, equipo o forma | `Inventario_Hallazgos.c` |
| 0x8004CEF8 | `Inventario_DaHechizo` | da un hechizo a Kain | `Inventario_Hallazgos.c` |
| 0x8004CF90 | `Inventario_DaObjeto` | da un objeto a Kain, hasta 99 | `Inventario_Hallazgos.c` |
| 0x8004D338 | `Inventario_DaEquipo` | da un arma o una armadura a Kain | `Inventario_Hallazgos.c` |
| 0x8004D3C0 | `Inventario_DaForma` | da una forma a Kain | `Inventario_Hallazgos.c` |
| 0x8004D400 | `Inventario_PoneEnRapida` | pone algo al principio de una lista rápida | `Inventario_Hallazgos.c` |
| 0x8004D754 | `Inventario_TieneObjeto` | dice si Kain tiene un objeto |  |
| 0x8004D7B4 | `Inventario_TieneEquipo` | dice si Kain tiene un arma o una armadura |  |

## `Audio_`: El audio en streaming, canciones y voces

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x80015138 | `Audio_Atiende` | atiende el audio una vez por vuelta, sigue la carga, apaga poco a poco y pasa a la voz siguiente | `Juego_Varios.c` |
| 0x8004FF20 | `Audio_CalculaVolumenes` | calcula los volúmenes de voces y música con los ajustes | `Sonido.c` |
| 0x80059114 | `Audio_PreparaVozUnVolumen` | como Audio_PreparaVoz, con un solo volumen. Nadie la llama | `Sonido.c` |
| 0x80059184 | `Audio_PreparaVoz` | prepara la voz 21 de la SPU, la del audio en streaming | `Sonido.c` |
| 0x80059314 | `Audio_EnciendeVoz` | prepara la voz 21 de la SPU y la hace sonar | `Sonido.c` |
| 0x8005AC3C | `Audio_Empieza` | pone en marcha una canción SONGnn.VAG o una voz AVnnnn.FAG o DESnn.FAG | `Audio.c` |
| 0x8005B024 | `Audio_Pausa` | deja acabar la voz que suena y, si no acaba, corta el audio | `Audio.c` |
| 0x8005B130 | `Audio_Calla` | apaga la voz 21 de la SPU y su interrupción, sin olvidar lo que sonaba | `Audio.c` |
| 0x8005B190 | `Audio_Reanuda` | empieza la voz siguiente de la cola o reanuda el audio cortado | `Audio.c` |
| 0x8005B2A0 | `Audio_PoneVolumen` | volumen izquierdo y derecho del audio en streaming | `Audio.c` |
| 0x8005B2DC | `Audio_AvisoSpu` | interrupción de la SPU, pide rellenar la otra mitad del búfer | `Audio.c` |
| 0x8005B374 | `Audio_Desvanece` | empieza a bajar la música hasta apagarla en unos segundos | `Audio.c` |
| 0x8005B3FC | `Audio_Prepara` | prepara el búfer, la interrupción y la voz del audio en streaming | `Audio.c` |
| 0x8005B46C | `Audio_Rellena` | sigue la carga del audio en streaming, paso a paso | `Audio.c` |
| 0x8005B924 | `Audio_Detiene` | detiene el audio en streaming y olvida lo que sonaba |  |

## `Voz_`: La cola de voces por decir

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8004C194 | `Voz_ApuntaAviso` | apunta que un aviso ya se ha dicho |  |
| 0x8004C1C8 | `Voz_FaltaAviso` | dice si un aviso aún no se ha dicho |  |
| 0x80054160 | `Voz_PoneDes` | detiene el audio y pone la voz DESnn.FAG | `Sonido.c` |
| 0x800705E8 | `Voz_EsperaCola` | espera a que se digan todas las voces de la cola |  |
| 0x80070670 | `Voz_Encola` | mete una voz en la cola, si no es la última que se metió | `Voz_Escenas.c` |
| 0x8007076C | `Voz_EncolaAviso` | mete en la cola uno de los avisos que solo se dicen una vez | `Voz_Escenas.c` |
| 0x80070A04 | `Voz_EncolaDeSeccion` | mete en la cola las voces de la sección en la que se entra | `Voz_Escenas.c` |
| 0x80074E74 | `Voz_SigueEscena` | los pasos de las escenas con voces, según g_voz_escena | `Voz_Escenas.c` |

## `Sonido_`: Los efectos de sonido

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8004FED8 | `Sonido_CopiaASpu` | copia datos a la memoria de la SPU y espera. En línea en las de sonido que cargan | `Sonido.c` |
| 0x8004FFB4 | `Sonido_TocaEnVoz` | toca un efecto en una voz de la SPU. En línea en Sonido_Toca | `Sonido.c` |
| 0x8005008C | `Sonido_CambiaVoz` | cambia el volumen y el tono de una voz. Nadie la llama | `Sonido.c` |
| 0x800500D0 | `Sonido_ApagaVoz` | apaga una voz de la SPU. Nadie la llama | `Sonido.c` |
| 0x800500F8 | `Sonido_SuenaVoz` | dice si la voz actual está sonando. Nadie la llama | `Sonido.c` |
| 0x80050128 | `Sonido_ApagaTodo` | apaga las voces 0 a 16, las de los efectos | `Sonido.c` |
| 0x8005018C | `Sonido_Toca` | toca un efecto en la voz siguiente, más bajo si alguien habla | `Sonido.c` |
| 0x800502D4 | `Sonido_ReparteMemoria` | reparte la memoria de la SPU entre los 45 efectos | `Sonido.c` |
| 0x80050380 | `Sonido_CargaEfecto` | carga un .VAG de PILL.BIG como el efecto n. En línea en Sonido_CargaTrueno y Sonido_CargaCafe | `Sonido.c` |
| 0x8005051C | `Sonido_SubeSiguiente` | sube a la SPU el efecto siguiente de un archivo con varios. En línea en Sonido_CargaTodos y Sonido_CargaPocos | `Sonido.c` |
| 0x80050658 | `Sonido_CargaEfectoAparte` | como Sonido_CargaEfecto, con otro búfer. No la llama nadie | `Sonido.c` |
| 0x800507E8 | `Sonido_CargaTrueno` | carga como SONIDO_TRUENO uno de los truenos THN1.VAG a THN4.VAG | `Sonido.c` |
| 0x80050A1C | `Sonido_TocaCafe` | toca el efecto 44 (SONIDO_TRUENO) en los créditos, con COFFEE.VAG ya cargado | `Sonido.c` |
| 0x80050B60 | `Sonido_CargaCafe` | carga COFFEE.VAG en el sitio de SONIDO_TRUENO | `Sonido.c` |
| 0x80050D34 | `Sonido_CargaTodos` | carga los 44 efectos de ALL.VAG | `Sonido.c` |
| 0x800535B4 | `Sonido_CargaPocos` | carga los 11 efectos de SMALL.VAG y un trueno. Nadie la llama | `Sonido.c` |
| 0x80054054 | `Sonido_TocaInv` | carga y toca INVnn.VAG | `Sonido.c` |
| 0x800541A4 | `Sonido_TocaGolpeGrave` | toca MALEHIT1 o MALEHIT2, más grave, en un punto del mapa | `Sonido.c` |
| 0x800543D8 | `Sonido_TocaGolpeMujer` | toca FHIT1 o FHIT2 en un punto del mapa | `Sonido.c` |
| 0x8005460C | `Sonido_TocaGolpeHombre` | toca MALEHIT1 o MALEHIT2 en un punto del mapa | `Sonido.c` |
| 0x80054840 | `Sonido_TocaMaldeath` | toca MALDEATH, una muerte, en un punto del mapa | `Sonido.c` |
| 0x800549A8 | `Sonido_TocaMdeath` | toca MDEATH, una muerte, en un punto del mapa | `Sonido.c` |
| 0x80054B10 | `Sonido_TocaDemr` | toca DEMR en un punto del mapa | `Sonido.c` |
| 0x80054C78 | `Sonido_TocaSkey` | toca SKEY2 | `Sonido.c` |
| 0x80054DBC | `Sonido_TocaGolpeObjeto` | el sonido de un personaje al recibir un golpe, según su clase y su tipo | `Sonido.c` |
| 0x80054F48 | `Sonido_TocaGrunido` | toca GROWL1 o GROWL2, el gruñido del lobo | `Sonido.c` |
| 0x80055178 | `Sonido_TocaChoque` | el golpe de Kain contra algo que no se rompe, según su arma | `Sonido.c` |
| 0x800553F0 | `Sonido_CalculaVolumen` | volumen de cada lado según la distancia a Kain, o 0 si no se oye | `Sonido.c` |
| 0x800554B0 | `Sonido_TocaTorch` | a veces, el grito de un personaje de CLASE_TORCH, FTORCH1 en las mujeres (los tipos 0x6B a 0x70, que también se quejan con voz de mujer) y TORCH1 o TORCH2 en los demás | `Sonido.c` |
| 0x80055884 | `Sonido_TocaSnor` | toca SNOR05 a veces, donde está un personaje | `Sonido.c` |
| 0x80055AC0 | `Sonido_TocaMuerteObjeto` | el sonido de un personaje al morir, según su clase y su tipo | `Sonido.c` |
| 0x80055C2C | `Sonido_TocaEn` | toca un efecto en un punto del mapa | `Sonido.c` |
| 0x80055E3C | `Sonido_TocaPitch` | toca un efecto con un tono dado | `Sonido.c` |
| 0x80055F84 | `Sonido_TocaBats` | toca BATS. Nadie la llama | `Sonido.c` |
| 0x800560C8 | `Sonido_TocaArmaObjeto` | el sonido y la luz del arma de un personaje, según su tipo | `Sonido.c` |
| 0x8005667C | `Sonido_TocaArmaTipo` | el sonido y la luz del arma de un tipo de personaje, junto a Kain | `Sonido.c` |
| 0x80056A3C | `Sonido_TocaArmaKain` | el sonido del arma de Kain | `Sonido.c` |
| 0x80056EE4 | `Sonido_TocaLlama` | toca FLAMESW o FLAMESW2 | `Sonido.c` |
| 0x80057114 | `Sonido_TocaFlay` | toca FLAY en un punto del mapa | `Sonido.c` |
| 0x8005731C | `Sonido_TocaVictoria` | toca VAE o KLAUGH, el grito o la risa de Kain | `Sonido.c` |
| 0x8005754C | `Sonido_TocaExplosion` | toca EXPLODE donde está un efecto | `Sonido.c` |
| 0x80057764 | `Sonido_TocaFlayEfecto` | toca FLAY donde está un efecto, si su tipo lo lleva | `Sonido.c` |
| 0x80057BF4 | `Sonido_TocaRecogida` | el sonido al recoger un objeto del suelo, PYRAMID o CHOIR2 | `Sonido.c` |
| 0x80057E3C | `Sonido_TocaZombie` | toca ZOMBIE2 en un punto del mapa | `Sonido.c` |
| 0x80058044 | `Sonido_TocaSuck` | toca SUCK, Kain al beber sangre | `Sonido.c` |
| 0x80058188 | `Sonido_TocaTrueno` | toca el trueno cargado | `Sonido.c` |
| 0x800583B4 | `Sonido_TocaTruenoLejano` | toca el trueno cargado, más bajo y más grave | `Sonido.c` |
| 0x80058590 | `Sonido_TocaLatidoEn` | toca HEARTB, un latido, en un punto del mapa | `Sonido.c` |
| 0x80058798 | `Sonido_TocaLatido` | toca HEARTB, un latido | `Sonido.c` |
| 0x800588DC | `Sonido_TocaLatidoKain` | toca HEARTB, más agudo cuanto menos vida le queda a Kain | `Sonido.c` |
| 0x80058A64 | `Sonido_TocaMissile` | toca MISSILE en un punto del mapa | `Sonido.c` |
| 0x80058C6C | `Sonido_TocaClic` | toca CLICK | `Sonido.c` |
| 0x80058DB0 | `Sonido_TocaUnlock` | toca UNLOCK, al abrir algo | `Sonido.c` |
| 0x80058EF4 | `Sonido_TocaHeridaKain` | toca KAINHIT, KAINHIT2 o KAINHIT3, o el gruñido si es lobo | `Sonido.c` |
| 0x80059064 | `Sonido_PreparaSpu` | inicia la SPU y reserva su memoria | `Sonido.c` |
| 0x800590F4 | `Sonido_CierraSpu` | cierra la SPU. Nadie la llama | `Sonido.c` |
| 0x800591F4 | `Sonido_CargaSuelto` | carga un .VAG de PILL.BIG en la zona de la SPU del audio en streaming | `Sonido.c` |

## `Video_`: Los vídeos .STR

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8004F5BC | `Video_PoneExtra` | reproduce uno de los cuatro vídeos sueltos, PAN46, ACTIVIS, LOGO o SKLOGO | `Video.c` |
| 0x8004F5FC | `Video_Pone` | reproduce un vídeo de la lista (VIDEO_) | `Video.c` |
| 0x8004F63C | `Video_PoneVuelo` | pone el vídeo de la llegada volando a uno de los ocho destinos del plano | `Video.c` |
| 0x8004F67C | `Video_Reproduce` | reproduce un vídeo por su nombre | `Video.c` |
| 0x8004F96C | `Video_PreparaZonas` | prepara los búferes del vídeo y sus dos zonas de pantalla | `Video.c` |
| 0x8004F9D4 | `Video_PreparaLectura` | prepara el MDEC y el anillo, y empieza a leer el vídeo | `Video.c` |
| 0x8004FA5C | `Video_AvisoTira` | aviso del MDEC, sube una tira y pide la siguiente | `Video.c` |
| 0x8004FC54 | `Video_DecodificaCuadro` | espera el cuadro siguiente y lo decodifica | `Video.c` |
| 0x8004FCDC | `Video_TomaCuadro` | toma del anillo el cuadro siguiente | `Video.c` |
| 0x8004FDF4 | `Video_EsperaCuadro` | espera a que el cuadro esté completo en la pantalla |  |
| 0x8004FE8C | `Video_EmpiezaCD` | lleva el CD a una posición y empieza a leer en streaming |  |

## `Tarjeta_`: La tarjeta de memoria

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8006059C | `Tarjeta_DaCifraSjis` | la cifra n en Shift-JIS de dos bytes, el 0 es 0x824F. En línea en Partida_Copia | `Partida_Menus.c` |
| 0x800605B0 | `Tarjeta_LeeCifraSjis` | pasa una cifra de Shift-JIS a número. En línea en Partida_Copia y Partida_EligeArchivo | `Partida_Menus.c` |
| 0x8006D468 | `Tarjeta_Inicia` | prepara la librería de las tarjetas de memoria |  |
| 0x8006D4A0 | `Tarjeta_AbreEventos` | abre los 8 eventos de la tarjeta | `Tarjeta_Acceso.c` |
| 0x8006D598 | `Tarjeta_CierraEventos` | cierra los 8 eventos de la tarjeta. Nadie la llama | `Tarjeta_Acceso.c` |
| 0x8006D610 | `Tarjeta_MiraRanuras` | mira las dos ranuras y guarda cómo están. En línea en Partida_Lee y Partida_Escribe | `Tarjeta_Acceso.c` |
| 0x8006D670 | `Tarjeta_MiraPuerto` | dice si en una tarjeta hay partida, hay sitio o hay un error | `Tarjeta_Acceso.c` |
| 0x8006D934 | `Tarjeta_ActivaEventos` | activa los 8 eventos de la tarjeta | `Tarjeta_Acceso.c` |
| 0x8006D9AC | `Tarjeta_DesactivaEventos` | desactiva los 8 eventos de la tarjeta | `Tarjeta_Acceso.c` |
| 0x8006DB90 | `Tarjeta_EsperaSw` | espera uno de los cuatro eventos SwCARD y dice cuál. En línea en Tarjeta_PideEstado | `Tarjeta_Acceso.c` |
| 0x8006DC04 | `Tarjeta_EsperaHw` | espera uno de los cuatro eventos HwCARD y dice cuál. En línea en Tarjeta_PideEstado | `Tarjeta_Acceso.c` |
| 0x8006DCB4 | `Tarjeta_ConsultaEventos` | consulta los 8 eventos de la tarjeta, para vaciarlos. En línea en Tarjeta_PideEstado | `Tarjeta_Acceso.c` |
| 0x8006DD2C | `Tarjeta_PideEstado` | pide el estado de la tarjeta de un puerto | `Tarjeta_Acceso.c` |
| 0x8006E10C | `Tarjeta_Formatea` | da formato a la tarjeta de una ranura | `Tarjeta_Archivos.c` |
| 0x8006E180 | `Tarjeta_ListaArchivos` | lee la lista de archivos de la tarjeta elegida | `Tarjeta_Archivos.c` |

## `Partida_`: La partida guardada y sus menús

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x80060258 | `Partida_LeeNombre` | pasa a letras normales el título de una partida guardada |  |
| 0x800603B4 | `Partida_DibujaAviso` | dibuja un aviso con una de sus opciones marcada y cambia de búfer. En línea en Partida_PreguntaAviso | `Partida_Menus.c` |
| 0x800605C4 | `Partida_Copia` | pasa la partida al bloque de la tarjeta o la recupera de él | `Partida_Menus.c` |
| 0x80063FB4 | `Partida_PreguntaAviso` | deja elegir una de las opciones del aviso que se ve | `Partida_Menus.c` |
| 0x80064644 | `Partida_MuestraAviso` | carga un aviso ERROR_n.TIM y devuelve la opción elegida | `Partida_Menus.c` |
| 0x80064AD8 | `Partida_DibujaEntrada` | dibuja una entrada de la lista de archivos | `Partida_Menus.c` |
| 0x80065298 | `Partida_EligeEntrada` | mueve el cursor por la lista de archivos hasta elegir uno | `Partida_Menus.c` |
| 0x80066340 | `Partida_EligeTarjeta` | mira las dos tarjetas y elige la que se usa | `Partida_Menus.c` |
| 0x80066780 | `Partida_EligeArchivo` | lee y dibuja la lista de archivos y deja elegir uno | `Partida_Menus.c` |
| 0x80066E44 | `Partida_DibujaCartel` | dibuja un cartel de WAITING.TIM en el centro de la pantalla | `Partida_Menus.c` |
| 0x80067078 | `Partida_DibujaFondo` | copia el fondo del menú y pone encima el recorte de una esquina | `Partida_Menus.c` |
| 0x80067190 | `Partida_DibujaMenu` | dibuja el menú de guardar, cargar o borrar | `Partida_Menus.c` |
| 0x8006749C | `Partida_Reemplaza` | borra un archivo de la tarjeta y guarda la partida en su lugar | `Partida_Menus.c` |
| 0x8006777C | `Partida_MenuGuarda` | menú de guardar la partida | `Partida_Menus.c` |
| 0x80067CC4 | `Partida_PreparaPoligonos` | prepara los tres polígonos de los menús | `Partida_Menus.c` |
| 0x80067E90 | `Partida_DibujaFranja` | dibuja la franja del marcador y cambia los entornos de dibujo | `Partida_Menus.c` |
| 0x80068008 | `Partida_MenuCarga` | menú de cargar una partida | `Partida_Menus.c` |
| 0x80068D74 | `Partida_EligeNombre` | inventa las 5 letras finales del nombre del archivo, sin repetir ninguno |  |
| 0x80068F6C | `Partida_CalculaSuma` | suma de control de la partida |  |
| 0x80068FF0 | `Partida_AvanzaCrc` | añade un byte a un CRC-16 |  |
| 0x8006D758 | `Partida_Lee` | lee la partida de la tarjeta, o solo su cabecera | `Tarjeta_Acceso.c` |
| 0x8006DA24 | `Partida_Escribe` | escribe la partida en la tarjeta | `Tarjeta_Acceso.c` |
| 0x800705A0 | `Partida_EscribeNombre` | escribe en la pantalla el título de una partida guardada | `Creditos.c` |

## `Opciones_`: El menú de opciones y sus pantallas

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8005B9A8 | `Opciones_AbreMenu` | menú de opciones | `Opciones_Menu.c` |
| 0x8005BE60 | `Opciones_CargaMenu` | carga las imágenes del menú de opciones | `Opciones_Menu.c` |
| 0x8005BF40 | `Opciones_DibujaMenu` | dibuja el menú de opciones con la elegida resaltada |  |
| 0x8005C0A8 | `Opciones_AbreVolumen` | menú del volumen de voces y música |  |
| 0x8005C4D8 | `Opciones_CargaVolumen` | carga las imágenes del menú del volumen |  |
| 0x8005C5DC | `Opciones_DibujaBarra` | dibuja la barra de un volumen |  |
| 0x8005C7E4 | `Opciones_DibujaVolumen` | dibuja las tres opciones del menú del volumen |  |
| 0x8005CA50 | `Opciones_AbreVideos` | menú para volver a ver los vídeos |  |
| 0x8005CE74 | `Opciones_CargaVideos` | carga las imágenes del menú de vídeos, VIDEOS.SDP |  |
| 0x8005CFDC | `Opciones_DibujaVideo` | dibuja la imagen del vídeo elegido |  |
| 0x8005D09C | `Opciones_DibujaSalir` | dibuja la opción de salir del menú de vídeos, resaltada o no |  |
| 0x8005D110 | `Opciones_AbreBotones` | menú para elegir los botones |  |
| 0x8005D4B8 | `Opciones_CargaBotones` | carga las imágenes del menú de botones |  |
| 0x8005D598 | `Opciones_DibujaBotones` | dibuja el menú de botones con la fila elegida resaltada |  |
| 0x8005D6E4 | `Opciones_AsignaBoton` | da un botón a la acción elegida, y cambia el de la que lo tuviera |  |

## `Creditos_`: Los créditos y sus letras

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8006F308 | `Creditos_Muestra` | los créditos, o la pantalla del final de la partida | `Creditos.c` |
| 0x8006F6B8 | `Creditos_DibujaFrases` | dibuja las frases que suben por la pantalla | `Creditos.c` |
| 0x8006F7C0 | `Creditos_AnadeFrase` | pone en pantalla la frase siguiente | `Creditos.c` |
| 0x8006F9C8 | `Creditos_EscribeTexto` | escribe un texto con las letras de los créditos | `Creditos.c` |
| 0x8006FBCC | `Creditos_DibujaLetra` | dibuja una letra con uno de los tres tipos | `Creditos.c` |
| 0x8006FD7C | `Creditos_CargaFondo` | carga los tipos de letra y el fondo | `Creditos.c` |
| 0x800701BC | `Creditos_MideTexto` | ancho en píxeles de un texto | `Creditos.c` |
| 0x8007022C | `Creditos_RellenaDatos` | pone en las frases las cifras de la partida y el rango | `Creditos.c` |

## `Resultados_`: La pantalla de resultados

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8006E348 | `Resultados_Muestra` | calcula y muestra la pantalla de resultados |  |
| 0x8006E514 | `Resultados_Carga` | carga las imágenes de la pantalla de resultados |  |
| 0x8006E5E8 | `Resultados_Dibuja` | dibuja la pantalla de resultados con sus cifras |  |

## `Depura_`: Textos y medidas de depuración

| Dirección | Función | Qué hace | Archivo |
|---|---|---|---|
| 0x8001A198 | `Depura_MuestraTexto` | escribe un texto en una franja negra y espera un botón si se pide | `Sprite_Personajes.c` |
| 0x80032174 | `Depura_CargaFuente` | carga la fuente de depuración de la PsyQ y abre su ventana |  |
| 0x8003CD00 | `Depura_AbreContador` | prepara el contador 1 y su evento. Nadie la llama |  |
| 0x8003CD60 | `Depura_ArrancaContador` | arranca el contador 1. Nadie la llama |  |
| 0x8003CD84 | `Depura_DevuelveContador` | para el contador 1 y devuelve su valor. Nadie la llama | `Depura_Contador.c` |
| 0x8003CDBC | `Depura_MuestraEstado` | escribe los cuadros por segundo, el mapa, la casilla de Kain y la hora. Nadie la llama | `Depura_Contador.c` |
| 0x8003CFF0 | `Depura_GuardaContador` | guarda el valor del contador 1. Nadie la llama | `Depura_Contador.c` |
| 0x8003D01C | `Depura_BorraContador` | pone a cero el contador 1. Nadie la llama | `Depura_Contador.c` |
| 0x8003D040 | `Depura_ParaContador` | lee el contador 1 y lo para. Nadie la llama | `Depura_Contador.c` |
| 0x8003D074 | `Depura_MideMemset` | mide lo que tarda memset. Nadie la llama | `Depura_Contador.c` |
| 0x8003D104 | `Depura_MideBorra` | mide lo que tarda Memoria_Borra. Nadie la llama | `Depura_Contador.c` |

## Variables

| Dirección | Variable | Qué es |
|---|---|---|
| 0x80089310 | `g_personajes_cargados` | tipo de personaje de cada plantilla que ya está cargado |
| 0x8008931C | `g_avance_x` | lo que se avanza en x en cada dirección, 256 en recto y 181 en diagonal, para multiplicar por la velocidad (Kain_DaPaso, Objeto_DaPaso) |
| 0x80089340 | `g_avance_y` | lo que se avanza en y en cada dirección, 256 en recto y 181 en diagonal, para multiplicar por la velocidad |
| 0x80089364 | `g_paso_x` | paso en x de cada una de las 8 direcciones |
| 0x80089388 | `g_paso_y` | paso en y de cada una de las 8 direcciones |
| 0x800893AC | `g_huecos_x` | sitio en la VRAM de cada hueco de texturas, en x |
| 0x800893CC | `g_huecos_y` | sitio en la VRAM de cada hueco de texturas, en y |
| 0x800893EC | `g_huecos_modo` | mezcla de cada hueco de texturas al ser semitransparente (MEZCLA_) |
| 0x8008940C | `g_huecos_grupo` | grupo de texturas que hay cargado en cada uno de los 8 huecos de la VRAM |
| 0x8008941C | `g_llamas_paso` | paso de la animación de cada llama del cuerpo que arde, de 0 a 39 |
| 0x80089450 | `g_sacude_tabla` | entre qué dos valores se mueve la vista en cada paso del temblor |
| 0x80089458 | `g_batalla_refuerzos` | cuántos refuerzos le quedan a cada bando al empezar, por modo |
| 0x80089468 | `g_bando1_tipos` | tipos de personaje que son del bando 1 |
| 0x80089470 | `g_direccion_signos` | dirección (DIR_) según el signo de cada diferencia, que se da como suma de los LADO_ (Objeto_DaDireccion) |
| 0x8008947C | `g_personajes_pixeles` | píxeles del sprite de cada plantilla |
| 0x800894A4 | `g_despelleja_cuadros` | cuadro de cada paso de la muerte con FLAY (Objeto_Dibuja) |
| 0x8008950C | `g_murcielagos_sitio` | sitio al que vuelve cada murciélago, x e y respecto a Kain |
| 0x80089518 | `g_murcielagos_aleteo` | cuadro de cada paso del aleteo de los murciélagos |
| 0x80089520 | `g_parte_anima` | 1 mientras se anima cada parte del marcador, los golpes, la sangre, la salpicadura y los tramos |
| 0x8008952C | `g_tramos_y` | dónde empieza cada uno de los tramos de la barra de energía |
| 0x80089554 | `g_tramos_alto` | alto de cada uno de los tramos de la barra de energía |
| 0x8008957C | `g_rapidas` | las tres listas rápidas, de cinco sitios, hechizos, objetos y formas |
| 0x8008958C | `g_hechizo_propio` | qué hace cada hechizo, CONJURO_PROPIO los que actúan sobre Kain y CONJURO_LANZA los que se lanzan |
| 0x800895A4 | `g_hechizo_datos` | alcance, daño y espera de los hechizos que se lanzan |
| 0x80089654 | `g_hechizo_coste` | energía que cuesta cada hechizo |
| 0x8008966C | `g_hechizo_cargas` | cargas que quedan de cada objeto que se usa |
| 0x80089690 | `g_parte_lista_golpes` | orden de los cuadros de los golpes en el marcador (g_parte_orden) |
| 0x8008969C | `g_parte_lista_sangre` | orden de los cuadros de la sangre del marcador |
| 0x800896C0 | `g_parte_lista_salpicadura` | orden de los cuadros de la salpicadura del marcador |
| 0x800896D4 | `g_parte_lista_tramos` | orden de los cuadros de cada tramo nuevo de la barra de energía |
| 0x8008973C | `g_parte_sprite` | sprite de cada clase de parte del marcador |
| 0x8008974C | `g_parte_orden` | lista con el orden de los cuadros de cada clase de parte |
| 0x8008975C | `g_parte_paso` | paso de la animación de cada parte |
| 0x80089768 | `g_parte_fin` | último paso de la animación de cada parte |
| 0x80089774 | `g_parte_dibujado` | paso de cada parte que ya está subido a la VRAM |
| 0x80089780 | `g_lanza_primero` | primer cuadro del proyectil en la mano de Kain, por proyectil y dirección (Efecto_SigueLanzamiento) |
| 0x800897B4 | `g_propio_cuadros` | cuadro de cada paso de los hechizos que se dibujan sobre Kain, por su tipo (Hechizo_AnimaPropio) |
| 0x800899A8 | `g_propio_ultimo` | último paso de la animación de cada hechizo que se dibuja sobre Kain |
| 0x800899B4 | `g_vuelo_primero` | primer cuadro en vuelo de los proyectiles de los personajes, desde PROYECTIL_AZIMUTH (Efecto_Anima) |
| 0x800899EC | `g_botones_elegidos` | los cuatro botones del menú de botones (BOTON_) |
| 0x800899FC | `g_botones_dibujo` | dibujo del botón puesto a cada acción, fila de la imagen (Opciones_DibujaBotones) |
| 0x80089A0C | `g_lanza_pasos` | pasos de la animación de lanzar cada proyectil |
| 0x80089A18 | `g_lanza_cuadros` | cuadro de cada paso de la animación de lanzar un proyectil, 0 ninguno |
| 0x80089B28 | `g_proyectil_desde` | a cuántos píxeles de quien lo lanza sale cada proyectil, x e y, por clase y dirección |
| 0x80089E20 | `g_proyectil22_desde` | a cuántos píxeles de quien lo lanza sale el proyectil 0x22, por dirección de quien lo lanza y del proyectil |
| 0x80089EC0 | `g_luces_paso` | paso de la animación de cada luz (Luz_Dibuja) |
| 0x80089F00 | `g_salto_x` | por dónde va en cada paso una recogida que salta fuera de algo, en x, por dirección |
| 0x80089FB4 | `g_salto_y` | por dónde va en cada paso una recogida que salta fuera de algo, en y |
| 0x80089FF0 | `g_despedida_x` | por dónde va en cada paso una zona que sale despedida, en x, de 0 a -30 píxeles (Zona_Dibuja) |
| 0x8008A070 | `g_despedida_y` | por dónde va en cada paso una zona que sale despedida, en y, baja 16 píxeles y rebota dos veces |
| 0x8008A0F0 | `g_giro_cuenta` | cuadros que faltan para que roten los dos tramos de colores de cada paleta |
| 0x8008A110 | `g_sistemas_usados` | 1 en los sistemas de partículas que se han dibujado en esta vuelta |
| 0x8008A120 | `g_proyectiles_datos` | datos de los dos disparos del abanico, alcance, velocidad y daño (Malek_PoneProyectil) |
| 0x8008A13C | `g_partida_nombre1` | nombre del archivo de la partida en la ranura 1 |
| 0x8008A15C | `g_partida_nombre2` | nombre del archivo de la partida en la ranura 2 |
| 0x8008A17C | `g_tarjeta_cabecera` | cabecera de las partidas en la tarjeta, con el título y el icono (Partida_Copia) |
| 0x8008A27C | `g_destinos_plano_x` | sitio de cada destino del vuelo en el plano, en x |
| 0x8008A290 | `g_destinos_plano_y` | sitio de cada destino del vuelo en el plano, en y |
| 0x8008A2A4 | `g_resultados` | los siete valores de la pantalla de resultados (RESULTADO_) |
| 0x8008A2C0 | `g_transicion_mapa` | mapa al que lleva cada transición (Juego_HaceTransicion) |
| 0x8008A2D4 | `g_transicion_seccion` | sección a la que lleva cada transición |
| 0x8008A2E8 | `g_transicion_x` | casilla x en la que queda Kain tras cada transición, -1 donde estaba |
| 0x8008A2FC | `g_transicion_y` | casilla y en la que queda Kain tras cada transición |
| 0x8008A310 | `g_trucos_botones` | las secuencias de botones de los trucos, acabadas en -1 |
| 0x8008A3D0 | `g_aviso_opciones` | cuántas opciones tiene cada aviso ERROR_n.TIM (Partida_PreguntaAviso) |
| 0x8008A3E0 | `g_aviso_ancho` | ancho de cada aviso |
| 0x8008A3F0 | `g_aviso_alto` | alto de cada aviso |
| 0x8008A400 | `g_aviso_opcion_u` | u en la imagen de la opción marcada, por aviso y opción |
| 0x8008A454 | `g_aviso_opcion_v` | v en la imagen de la opción marcada, por aviso y opción |
| 0x8008A4A8 | `g_aviso_opcion_x` | sitio de la opción dentro del aviso, en x |
| 0x8008A4D4 | `g_aviso_opcion_y` | sitio de la opción dentro del aviso, en y |
| 0x8008A500 | `g_aviso_x` | sitio de cada aviso en la pantalla, en x |
| 0x8008A510 | `g_aviso_y` | sitio de cada aviso en la pantalla, en y |
| 0x8008A520 | `g_aviso_respuesta` | número de respuesta de cada opción, lo que devuelve Partida_PreguntaAviso (RESPUESTA_) |
| 0x8008A54C | `g_aviso_primera` | opción marcada al empezar cada aviso |
| 0x8008A55C | `g_icono0_entra` | cuadros del icono de los objetos al aparecer (Inventario_PreparaIconos) |
| 0x8008A5A4 | `g_icono0_queda` | cuadros del icono de los objetos mientras está |
| 0x8008A5CC | `g_icono0_sale` | cuadros del icono de los objetos al irse |
| 0x8008A614 | `g_icono1_entra` | cuadros del icono del equipo al aparecer |
| 0x8008A65C | `g_icono1_queda` | cuadros del icono del equipo mientras está |
| 0x8008A684 | `g_icono1_sale` | cuadros del icono del equipo al irse |
| 0x8008A6C8 | `g_icono2_entra` | cuadros del icono de los hechizos al aparecer |
| 0x8008A730 | `g_icono2_queda` | cuadros del icono de los hechizos mientras está |
| 0x8008A78C | `g_icono2_sale` | cuadros del icono de los hechizos al irse |
| 0x8008A7F4 | `g_nombre_armaduras` | principio del nombre del sprite de Kain según su armadura, BLK_ BON_ CHA_ SKN_ (Sprite_LeeKain) |
| 0x8008A808 | `g_nombre_formas` | final del nombre del sprite de Kain según el arma, REG MAC AXE FLM SOL |
| 0x8008A81C | `g_nombre_hechizos` | nombre del sprite de cada hechizo que se dibuja sobre Kain (Sprite_CargaHechizo) |
| 0x8008A870 | `g_nombre_proyectiles` | nombre del sprite de cada hechizo que se lanza (Sprite_CargaProyectil) |
| 0x8008A8C4 | `g_formas_dano` | daño de Kain por forma y golpe de la serie (Kain_GolpeaObjeto) |
| 0x8008A934 | `g_sangre_sitio` | de dónde sale la sangre de cada tipo de personaje, x e y |
| 0x8008AAD8 | `g_personajes_lista_anda` | orden de los cuadros de los personajes al andar |
| 0x8008AF60 | `g_personajes_lista_ataca` | orden de los cuadros de los personajes en sus tres ataques |
| 0x8008C844 | `g_personajes_lista_empujado` | orden de los cuadros de los personajes cuando los empujan, uno solo |
| 0x8008C848 | `g_personajes_lista_quieto` | orden de los cuadros de los personajes quietos, uno solo |
| 0x8008C84C | `g_personajes_lista_sitio` | orden de los cuadros de los personajes al hacer lo suyo sin moverse (ANIM_SITIO) |
| 0x8008D83C | `g_personajes_lista_aturdido` | orden de los cuadros de los personajes aturdidos |
| 0x8008D8D4 | `g_personajes_lista_cae` | orden de los cuadros de los personajes al caer |
| 0x8008EA68 | `g_animaciones` | de cada animación de los personajes, cuántos cuadros tiene (filas 0 a 8) y cuántos pasos dura cada uno (filas 9 a 17) |
| 0x8008F170 | `g_listas_bytes` | bytes que ocupa cada animación en las nueve listas de orden de los personajes (Objeto_CalculaCuadros) |
| 0x8008F17C | `g_listas` | las nueve listas con el orden de los cuadros de los personajes |
| 0x8008F1A0 | `g_tipos_animaciones` | de cada tipo de personaje, el número de sus nueve animaciones en g_animaciones |
| 0x8008F8A8 | `g_kain_lista_anda` | orden de los cuadros de Kain al andar, una fila por animación |
| 0x8008F9E8 | `g_kain_lista_golpes` | orden de los cuadros de los golpes y los hechizos de Kain, una fila por animación |
| 0x80090348 | `g_hachas_cuadros` | cuadro de cada paso del giro de las hachas, por dirección |
| 0x80090820 | `g_kain_lista_agarra` | orden de los cuadros de Kain al agarrar a otro |
| 0x800908B0 | `g_kain_lista_empuja` | orden de los cuadros de Kain al empujar |
| 0x800908E0 | `g_kain_lista_muere` | orden de los cuadros de Kain al morir |
| 0x80090940 | `g_kain_anim_cuadros` | cuadros de cada animación de Kain, como g_animaciones con los personajes (Kain_CalculaCuadros) |
| 0x80090D28 | `g_kain_anim_pasos` | pasos de cada animación de Kain |
| 0x80091110 | `g_golpes_pasos` | pasos de cada golpe de Kain, por forma y golpe de la serie (Kain_Anima) |
| 0x80091148 | `g_conjuro_pasos` | pasos de la animación de lanzar un hechizo, por Kain->tipo_hechizo (Kain_Anima) |
| 0x8009114C | `g_conjuro_primero` | primer cuadro de la animación de lanzar un hechizo, por Kain->tipo_hechizo y dirección |
| 0x80091174 | `g_kain_listas_bytes` | como g_listas_bytes, de las listas de Kain (Kain_CalculaCuadros) |
| 0x80091180 | `g_kain_listas` | las nueve listas con el orden de los cuadros de Kain |
| 0x800911A4 | `g_golpes_cuadros` | cuadros de cada golpe, uno por paso |
| 0x80091280 | `g_conjuro_cuadros` | cuadros de la animación de lanzar un hechizo, uno por paso, por Kain->tipo_hechizo |
| 0x80091288 | `g_formas_animaciones` | número de cada una de las diez animaciones de Kain en cada forma |
| 0x800912F8 | `g_cambio_cuadros` | cuadro de cada paso del cambio de forma, 1 lobo, 2 niebla, 3 murciélago y 4 disfraz (Kain_AnimaCambio) |
| 0x800913C0 | `g_cambio_pasos` | pasos de cada cambio de forma |
| 0x800913C8 | `g_plano_mapas_x` | sitio en el plano de los ocho mapas especiales, en x |
| 0x800913D8 | `g_plano_mapas_y` | sitio en el plano de los ocho mapas especiales, en y |
| 0x800913E8 | `g_destinos_dy` | lo que se corrige la y de cada destino en el plano |
| 0x800913F4 | `g_videos_cuadros` | cuántos cuadros tiene cada vídeo de la historia, por VIDEO_ |
| 0x8009143C | `g_videos_vuelo_cuadros` | cuántos cuadros tiene el vídeo de la llegada a cada sitio, por DESTINO_ |
| 0x8009145C | `g_videos_nombre` | nombre en el disco de cada vídeo de la historia, por VIDEO_ |
| 0x800914A4 | `g_videos_vuelo_nombre` | nombre en el disco del vídeo de la llegada a cada sitio, por DESTINO_ |
| 0x800914C4 | `g_videos_extra_nombre` | nombre en el disco de cada vídeo extra, por EXTRA_ |
| 0x800914D4 | `g_videos_extra_cuadros` | cuántos cuadros tiene cada vídeo extra, por EXTRA_ |
| 0x800914E4 | `g_efectos_tamano` | bytes de cada efecto de sonido |
| 0x80091598 | `g_reloj_colores` | color de la luz para cada hora, tres tablas con luna llena y tres sin ella |
| 0x800917D8 | `g_letras_sjis` | los 95 caracteres ASCII, en dos bytes Shift-JIS (Partida_LeeNombre) |
| 0x80091898 | `g_letras_ancho` | anchos de las letras de ! a Z, dos juegos de 58 y uno de 68, que llega a la ~ (Creditos_MideTexto) |
| 0x80091950 | `g_frases_final` | frases de la pantalla final |
| 0x80091AF4 | `g_frases_creditos` | frases de los créditos |
| 0x800A7BD8 | `g_voz_pausa` | vueltas de silencio antes de la voz siguiente de la cola |
| 0x800A7BDC | `g_concept_intacto` | 1 si CONCEPT.TIM no está cambiado (Imagen_CompruebaConcept). Si lo está, Kain no pasa de FORMA_PROLOGO a FORMA_ESPADA |
| 0x800A7BF4 | `g_kain` | puntero a Kain, el jugador |
| 0x800A7BF8 | `g_forma_sprite` | adónde van los píxeles y las fichas del sprite de la forma de Kain (Sprite_LeeForma) |
| 0x800A7BFC | `g_proyectil_sprite` | adónde van los píxeles y las fichas del sprite de los proyectiles de Kain |
| 0x800A7C00 | `g_efecto_kain` | la animación del hechizo que actúa sobre Kain |
| 0x800A7C04 | `g_poli_globmiss` | polígono de los dibujos de GLOBMISS que van sobre Kain, REPEL y el cuerpo que espera |
| 0x800A7C08 | `g_forma_pixeles` | memoria para los píxeles del sprite de la forma |
| 0x800A7C0C | `g_sprites_inicio` | dónde empiezan los sprites de la sección |
| 0x800A7C10 | `g_camara_antes_x` | esquina de la cámara en la vuelta anterior, en x, en píxeles x 65536 |
| 0x800A7C14 | `g_camara_antes_y` | esquina de la cámara en la vuelta anterior, en y, en píxeles x 65536 |
| 0x800A7C18 | `g_camara_antes_px` | esquina de la cámara en la vuelta anterior, en x, en píxeles |
| 0x800A7C1C | `g_camara_antes_py` | esquina de la cámara en la vuelta anterior, en y, en píxeles |
| 0x800A7C20 | `g_camara_x` | esquina de la cámara en el mapa, en x, en píxeles x 65536 |
| 0x800A7C24 | `g_camara_y` | esquina de la cámara en el mapa, en y, en píxeles x 65536 |
| 0x800A7C28 | `g_camara_px` | esquina de la cámara en el mapa, en x, en píxeles |
| 0x800A7C2C | `g_camara_py` | esquina de la cámara en el mapa, en y, en píxeles |
| 0x800A7C30 | `g_vista_alto` | alto del trozo de mapa que se ve, en píxeles del mapa (Mapa_DibujaBajas). Nadie lo lee |
| 0x800A7C32 | `g_vista_x` | primera columna de casillas de la vista |
| 0x800A7C33 | `g_vista_y` | primera fila de casillas de la vista |
| 0x800A7C34 | `g_vista_px` | lo que se resta a una x del mapa para dibujar |
| 0x800A7C38 | `g_vista_py` | lo que se resta a una y del mapa para dibujar |
| 0x800A7C3C | `g_sistemas_libres` | 1 en los sistemas de partículas libres |
| 0x800A7C40 | `g_tiempo_turno` | alterna 0 y 1 en cada Kain_Avanza, y con la vista a tamaño normal las partículas del tiempo solo se mueven con 1 |
| 0x800A7C44 | `g_tiempo` | el tiempo que hace (TIEMPO_) |
| 0x800A7C45 | `g_casillas_quietas` | si no es 0, las casillas especiales no hacen nada al pisarlas (Kain_DaPaso), siempre 0 |
| 0x800A7C46 | `g_jefe` | contra quién es la lucha del mapa 5 que está en marcha (JEFE_) |
| 0x800A7C50 | `g_escala` | escala de la vista, 4096 es el tamaño normal |
| 0x800A7C54 | `g_escala_anterior` | la escala de la última vez que se calculó la vista |
| 0x800A7C58 | `g_casillas_vista` | casillas que caben a lo ancho de la vista, más una |
| 0x800A7C5C | `g_lado_casilla` | lado en píxeles de una casilla en la pantalla |
| 0x800A7C68 | `g_peticion` | la petición que se atiende |
| 0x800A7C6C | `g_peticion_nueva` | la petición que usará la próxima lectura |
| 0x800A7C74 | `g_pill_leido` | posición en el búfer de lectura de 8 KB |
| 0x800A7C78 | `g_pill_bloque` | siguiente bloque de 8 KB por leer |
| 0x800A7C7C | `g_trozos_turno` | cuenta de 0 a 2, y los trozos cambian de cuadro con 0 |
| 0x800A7C80 | `g_sistema_kain` | sistema de partículas de Kain, -1 ninguno |
| 0x800A7C84 | `g_llamas_cuantas` | llamas del cuerpo que arde, 50 como mucho |
| 0x800A7C88 | `g_sacude_valor` | lo que se ha movido la vista en el último temblor |
| 0x800A7C89 | `g_sacude_cuenta` | cuadros que lleva este paso del temblor |
| 0x800A7C8A | `g_sacude_paso` | paso del temblor de la vista, de 0 a 6 |
| 0x800A7C8B | `g_sacude` | 1 mientras tiembla la vista (Camara_Sacude) |
| 0x800A7C8C | `g_batalla` | 1 durante una batalla del mapa 44, en la que los personajes lejanos se quitan |
| 0x800A7C8D | `g_batalla_modo` | qué batalla es, de 0 a 2 (Batalla_Empieza) |
| 0x800A7C8E | `g_batalla_imagen` | número de la imagen que se enseña antes de una batalla, BATTLE0n.TIM (Pantalla_MuestraBatalla) |
| 0x800A7C90 | `g_personajes_cuantas` | cuántas fichas van cargadas de los personajes de la sección |
| 0x800A7C94 | `g_energia_max_color` | color que late en la recogida que sube la energía máxima |
| 0x800A7C95 | `g_energia_max_sube` | 1 si sube el color que late en la recogida de la energía máxima y 0 si baja |
| 0x800A7C96 | `g_vida_max_color` | color que late en la recogida que sube la vida máxima |
| 0x800A7C97 | `g_vida_max_sube` | 1 si sube el color que late en la recogida de la vida máxima y 0 si baja |
| 0x800A7C98 | `g_recogida_giro` | giro de las recogidas, de 0 a 32 |
| 0x800A7C99 | `g_recogida_giro_sombra` | giro de la sombra de las recogidas |
| 0x800A7C9A | `g_recogida_giro_paso` | hacia dónde giran las recogidas, 2 o -2 |
| 0x800A7C9B | `g_recogida_sombra_paso` | hacia dónde gira la sombra de las recogidas, 2 o -2 |
| 0x800A7C9C | `g_recogida_giro_espera` | cuadros que faltan para que giren las recogidas |
| 0x800A7C9D | `g_recogida_cara` | qué cara de la carta se ve |
| 0x800A7C9E | `g_energia_max_y` | altura a la que flota la recogida que sube la energía máxima |
| 0x800A7CA0 | `g_energia_max_paso` | hacia dónde flota la recogida que sube la energía máxima, 2 o -2 |
| 0x800A7CA1 | `g_energia_max_espera` | cuadros que faltan para que se mueva la recogida que sube la energía máxima |
| 0x800A7CA3 | `g_vida_max_y` | altura a la que flota la recogida que sube la vida máxima |
| 0x800A7CA5 | `g_vida_max_paso` | hacia dónde flota la recogida que sube la vida máxima, 2 o -2 |
| 0x800A7CA6 | `g_vida_max_espera` | cuadros que faltan para que se mueva la recogida que sube la vida máxima |
| 0x800A7CA7 | `g_energia_y` | altura a la que flota la recogida que da energía |
| 0x800A7CA8 | `g_energia_x` | lo que se mueve a los lados la recogida que da energía, de 0 a 14 |
| 0x800A7CA9 | `g_energia_paso` | hacia qué lado se mueve la recogida que da energía, 2 o -2 |
| 0x800A7CAA | `g_energia_espera` | cuadros que faltan para que se mueva la recogida que da energía |
| 0x800A7CAB | `g_vida_y` | altura a la que flota la recogida que da vida |
| 0x800A7CAC | `g_vida_x` | lo que se mueve a los lados la recogida que da vida, de 0 a 14 |
| 0x800A7CAD | `g_vida_paso` | hacia qué lado se mueve la recogida que da vida, 2 o -2 |
| 0x800A7CAE | `g_vida_espera` | cuadros que faltan para que se mueva la recogida que da vida |
| 0x800A7CB0 | `g_enerbank` | lo que le queda a ENERBANK, los hechizos no gastan energía |
| 0x800A7CB2 | `g_rastro_cuenta` | cuadros que faltan para apuntar otra copia en el rastro |
| 0x800A7CB3 | `g_rastro_copias` | cuántas copias tiene el rastro de Kain, 0 si no deja |
| 0x800A7CB4 | `g_rastro_guardadas` | copias que tenía el rastro antes del destello, para volver a ponerlas |
| 0x800A7CB6 | `g_rayos_cuenta` | vueltas que quedan de los rayos de LITENING |
| 0x800A7CB8 | `g_contador1_total` | líneas contadas en total desde que empezó la partida. Nadie lo lee |
| 0x800A7CBC | `g_volumen_voz` | volumen de las voces y de los efectos |
| 0x800A7CC0 | `g_volumen_musica` | volumen de la música |
| 0x800A7CC4 | `g_volando` | 1 mientras Kain está hecho murciélagos y no se dibuja |
| 0x800A7CCC | `g_imagen_visible` | la imagen que hay en pantalla por cerrar (IMAGEN_), si hay alguna |
| 0x800A7CCE | `g_imagen_vp` | número de la imagen VP o MVP que se muestra |
| 0x800A7CD0 | `g_hechizo` | hechizo u objeto elegido (HECHIZO_) |
| 0x800A7CD1 | `g_marcador_pinta` | cuadros que faltan por redibujar el marcador, uno por búfer |
| 0x800A7CD2 | `g_vida_mostrada` | vida de Kain que ya tiene en cuenta el marcador |
| 0x800A7CD4 | `g_energia_mostrada` | energía que ya tiene en cuenta el marcador |
| 0x800A7CD6 | `g_barra_energia` | altura que debe tener la barra de energía |
| 0x800A7CD8 | `g_barra_energia_hecha` | altura de la barra de energía que se ve |
| 0x800A7CDA | `g_barra_vida` | altura que debe tener la barra de vida |
| 0x800A7CDC | `g_barra_vida_hecha` | altura de la barra de vida que se ve |
| 0x800A7CDE | `g_barra_vida_max_hecha` | altura del tope de la barra de vida que se ve |
| 0x800A7CDF | `g_barra_energia_max_hecha` | tramos de la barra de energía que se ven |
| 0x800A7CE0 | `g_tramo_energia` | tramo de la barra de energía que se anima al subir la máxima, de 5 en 5 |
| 0x800A7CE1 | `g_cuerpo_espera` | 1 mientras Kain mueve a otro y su cuerpo espera |
| 0x800A7CE2 | `g_kain_sujeto` | si no es 0, Kain no puede dar pasos, porque un personaje lo tiene sujeto o acaba de chocar |
| 0x800A7CE4 | `g_stoptime` | lo que le queda a STOPTIME, los objetos van a un cuarto de su velocidad |
| 0x800A7CE8 | `g_rapidas_elegida` | el sitio elegido de cada lista rápida |
| 0x800A7CEB | `g_hechizo_gasta` | de qué lista rápida salió el hechizo elegido (RAPIDA_), que dice si gasta energía o cargas |
| 0x800A7CEC | `g_iconos_lista` | qué lista abre cada icono, objetos, equipo y hechizos |
| 0x800A7CEF | `g_formas_gastan` | las formas que gastan energía, un bit cada una (GASTA_, Kain_GastaEnergia) |
| 0x800A7CF0 | `g_vida_sube` | 1 si la barra de vida ha crecido y 0 si ha bajado |
| 0x800A7CF1 | `g_energia_sube` | 1 si la barra de energía ha crecido y 0 si ha bajado |
| 0x800A7CF2 | `g_vida_max_lineas` | líneas de la barra de vida máxima que hay que volver a dibujar |
| 0x800A7CF7 | `g_sangre_dentro` | 1 si la sangre que gotea cabe entera encima de la barra de vida |
| 0x800A7CF8 | `g_sangre_borrada` | 1 si ya se ha borrado el sitio de la sangre y de los golpes en esta vuelta |
| 0x800A7CF9 | `g_sangre_empieza` | 1 si la vida ha subido y tiene que gotear sangre (Marcador_PoneVida) |
| 0x800A7CFA | `g_sangre_llega` | 1 cuando la gota llega a la barra de vida, que entonces sube |
| 0x800A7CFC | `g_marcador_cambios` | un bit por cada parte del marcador que hay que volver a dibujar (CAMBIO_) |
| 0x800A7CFE | `g_barra_vida_max_mayor` | la barra de vida máxima más larga que se ha dibujado |
| 0x800A7CFF | `g_barra_vida_tope` | hasta dónde puede llegar la barra de vida |
| 0x800A7D00 | `g_salpicadura_alto` | alto de la salpicadura dibujada, -1 si ninguna |
| 0x800A7D02 | `g_salpicadura_y` | altura de la salpicadura dibujada |
| 0x800A7D04 | `g_sangre_ancho` | ancho del cuadro de la sangre que gotea |
| 0x800A7D05 | `g_sangre_alto` | alto del cuadro de la sangre que gotea |
| 0x800A7D06 | `g_sangre_x` | sitio de la sangre que gotea, en x |
| 0x800A7D07 | `g_sangre_y` | sitio de la sangre que gotea, en y |
| 0x800A7D08 | `g_vida_max_mostrada` | vida máxima que ya tiene en cuenta el marcador |
| 0x800A7D0A | `g_energia_max_mostrada` | energía máxima que ya tiene en cuenta el marcador |
| 0x800A7D0C | `g_barra_vida_max` | altura que debe tener el tope de la barra de vida |
| 0x800A7D0D | `g_barra_energia_max` | tramos que debe tener la barra de energía |
| 0x800A7D0E | `g_repel` | lo que le queda a REPEL, los golpes no le quitan vida y los proyectiles rebotan |
| 0x800A7D10 | `g_plano_zona` | imagen del plano que se prepara, de 0 a 2 y da la vuelta (Plano_PreparaZona) |
| 0x800A7D11 | `g_destino` | destino del vuelo elegido en el plano (DESTINO_), y DESTINO_NINGUNO es quedarse |
| 0x800A7D12 | `g_marca_kain_cuenta` | cuadros del parpadeo de la marca de Kain en el plano |
| 0x800A7D14 | `g_plano_kain_x` | sitio de Kain en el plano, en x |
| 0x800A7D16 | `g_plano_kain_y` | sitio de Kain en el plano, en y |
| 0x800A7D18 | `g_rayos_espera` | cuadros que faltan para que caiga el rayo siguiente de LITENING |
| 0x800A7D19 | `g_rayos_hechos` | cuántos rayos de LITENING han caído ya |
| 0x800A7D1A | `g_rayos_alumbran` | un bit por cada rayo de LITENING que alumbra ahora a su personaje |
| 0x800A7D1C | `g_enerbank_y` | sitio de la luz de ENERBANK sobre Kain, en y |
| 0x800A7D1D | `g_enerbank_x` | sitio de la luz de ENERBANK sobre Kain, en x, de 0 a 18 |
| 0x800A7D1E | `g_enerbank_paso` | hacia dónde se mueve la luz de ENERBANK, 2 o -2 |
| 0x800A7D1F | `g_enerbank_espera` | cuadros que faltan para que se mueva la luz de ENERBANK |
| 0x800A7D20 | `g_teleport_cuenta` | cuadros que quedan de TELEPORT, -1 si no se está usando |
| 0x800A7D21 | `g_velo_cuenta` | cuadros que quedan de quitar el velo negro (Pantalla_QuitaVelo) |
| 0x800A7D22 | `g_destello` | cuadros que le quedan al destello de Kain, de 0x60 a 0 (Kain_Destella) |
| 0x800A7D23 | `g_realce_dibujado` | 1 si Objeto_DibujaRealce ha dibujado ya al personaje |
| 0x800A7D24 | `g_hechizo_detras` | si no es 0, el sprite del hechizo se dibuja detrás de Kain |
| 0x800A7D25 | `g_equipo_forma` | forma que toma Kain al elegir un arma en la lista del equipo. Nadie la lee |
| 0x800A7D26 | `g_armadura_brillo` | brillo que sube y baja en Kain con ARMADURA_ESPECTRAL, 0 si no la lleva (Luz_PoneEnSprite) |
| 0x800A7D27 | `g_azimuth_muerta` | 1 cuando Azimuth ha caído |
| 0x800A7D28 | `g_elzevir_muerto` | 1 cuando Elzevir ha caído |
| 0x800A7D29 | `g_elzevir_acude` | 1 mientras Elzevir va a su sitio a sacar otro ayudante |
| 0x800A7D2A | `g_elzevir_ayudantes` | ayudantes que le quedan a Elzevir, cuatro al empezar. El que arde se descuenta hasta que saca otro |
| 0x800A7D2B | `g_nupraptor_muerto` | 1 cuando Nupraptor ha caído |
| 0x800A7D2C | `g_dejoule_muerta` | 1 cuando ha caído DeJoule, que está en el centro del corro |
| 0x800A7D2D | `g_dejoule_senal` | 1 si ya se ha dado la señal 0x322, al llegar Kain a la fila 47 |
| 0x800A7D2E | `g_dejoule_golpes` | golpes que le faltan a DeJoule para caer, 2 al empezar |
| 0x800A7D2F | `g_golpes_vaiven` | alterna 0 y 1 para que los golpes del marcador se animen una vuelta sí y otra no |
| 0x800A7D30 | `g_carga_animada` | si no es 0, las lecturas de PILL.BIG enseñan la animación de carga (Pantalla_AnimaCarga) |
| 0x800A7D31 | `g_truco` | el último truco del mando que se ha hecho (TRUCO_, Juego_HaceTruco) |
| 0x800A7D34 | `g_viaja_sin_truco` | si no es 0, las casillas ESPECIAL_VIAJE_TRUCO llevan a otro sitio sin haber hecho el truco (Casilla_Activa). Siempre 0 |
| 0x800A7D3A | `g_plano_x` | esquina del trozo de plano que se ve, en x |
| 0x800A7D3C | `g_plano_y` | esquina del trozo de plano que se ve, en y |
| 0x800A7D3E | `g_plano_viaje_x` | adónde se desplaza el plano, en x |
| 0x800A7D40 | `g_plano_viaje_y` | adónde se desplaza el plano, en y |
| 0x800A7D42 | `g_opcion_volumen` | opción elegida en el menú del volumen (VOLUMEN_) |
| 0x800A7D44 | `g_ajustes` | los dos volúmenes elegidos en las opciones (VOLUMEN_), de 0 a 100 |
| 0x800A7D48 | `g_volumen_dibujado` | valor que se ve en la barra de cada volumen (Opciones_AbreVolumen) |
| 0x800A7D4A | `g_opcion_video` | vídeo elegido en el menú de vídeos |
| 0x800A7D4B | `g_opcion_boton` | fila elegida en el menú de botones (BOTON_) |
| 0x800A7D4D | `g_opcion_dibujada` | opción que se ve marcada, -1 hay que dibujar otra vez (Opciones_AbreMenu) |
| 0x800A7D4E | `g_opcion_video_dibujada` | vídeo que se ve elegido en el menú de vídeos, -1 hay que dibujar otra vez |
| 0x800A7D4F | `g_opcion_boton_dibujada` | fila que se ve elegida en el menú de botones, -1 hay que dibujar otra vez |
| 0x800A7D54 | `g_boton_ataque` | botón para atacar |
| 0x800A7D58 | `g_boton_hechizo` | botón para usar el hechizo |
| 0x800A7D5C | `g_boton_accion` | botón para hablar y accionar cosas |
| 0x800A7D60 | `g_boton_formas` | botón para la lista de formas de Kain |
| 0x800A7D64 | `g_audio_tipo` | qué suena en streaming (AUDIO_), la música o una voz |
| 0x800A7D68 | `g_cancion` | canción actual |
| 0x800A7D6C | `g_nupraptor_fase` | cuántas filas o corros ha lanzado Nupraptor, y con 4 o más ya son corros |
| 0x800A7D6D | `g_nupraptor_grupo` | grupo de proyectiles que lanza ahora Nupraptor |
| 0x800A7D6E | `g_dejoule_corros` | corros de fuegos que ha lanzado DeJoule |
| 0x800A7D6F | `g_nupraptor_pide_fila` | 1 si Nupraptor tiene que lanzar otra fila |
| 0x800A7D71 | `g_fuente_secando` | turnos que quedan de secar la fuente de sangre (Paleta_SecaPoco) |
| 0x800A7D72 | `g_hueco_fuente` | hueco de texturas con la fuente de sangre, cuya paleta se seca |
| 0x800A7D74 | `g_light` | lo que le queda al hechizo LIGHT |
| 0x800A7D76 | `g_armadura_espectral` | 1 mientras protege ARMADURA_ESPECTRAL, que para la mitad del golpe con energía |
| 0x800A7D78 | `g_altar` | paso de la ofrenda en el altar (ALTAR_, Kain_OfreceEnAltar) |
| 0x800A7D7A | `g_altar_cuenta` | turnos que quedan de la ofrenda en el altar |
| 0x800A7D7C | `g_veneno` | lo que le queda al veneno, quita 10 de vida cada 240 vueltas. -1 mientras se va |
| 0x800A7D7E | `g_barra_veneno` | alto del veneno que se ve en la barra de vida, -1 para borrarlo |
| 0x800A7D80 | `g_veneno_tinte` | cuánto verde lleva la barra de vida por el veneno, de 0 a 200 |
| 0x800A7D82 | `g_sangre_verde` | 1 si la sangre que gotea es verde, la que envenena |
| 0x800A7D83 | `g_sangre_normal` | 1 si las paletas de la sangre ya están en su rojo normal |
| 0x800A7D84 | `g_kain_oculto` | si no es 0, Kain no se dibuja |
| 0x800A7D85 | `g_beguile_hay` | 1 si Kain tiene BEGUILE, que ocupa el sitio del disfraz |
| 0x800A7D86 | `g_beguile` | 1 mientras dura BEGUILE, los enemigos no persiguen a Kain |
| 0x800A7D87 | `g_salto_cuenta` | vueltas desde el último paso de las recogidas que saltan, que dan otro cada tres |
| 0x800A7D88 | `g_salto_dado` | 1 si alguna recogida que salta ha dado su paso en esta vuelta, y entonces g_salto_cuenta vuelve a 0 |
| 0x800A7D89 | `g_piezas` | cuántas de las nueve piezas se dibujan junto a Kain en el inventario |
| 0x800A7D8A | `g_vueltas` | vueltas del juego, de 0 a 3600 |
| 0x800A7D8C | `g_nupraptor_turno` | vuelta en la que Nupraptor lanza el corro siguiente |
| 0x800A7D8E | `g_elzevir_turno` | vuelta en la que Elzevir mira otra vez si le faltan ayudantes |
| 0x800A7D90 | `g_abanico_dir` | lo que gira cada proyectil del abanico respecto a quien dispara (Malek_DisparaAbanico) |
| 0x800A7D91 | `g_abanico_fila` | lo que cambia la fila de g_proyectil_desde para cada proyectil del abanico |
| 0x800A7D92 | `g_mando_bloqueado` | si no es 0, los botones no mueven a Kain |
| 0x800A7D93 | `g_vuelve_de` | de dónde se vuelve al recargar la sección (VUELVE_). Si es del inventario, no pierde los sprites |
| 0x800A7D94 | `g_elzevir_espera` | cuadros que faltan para otro ataque de Elzevir |
| 0x800A7D96 | `g_elzevir_cuenta` | cuadros que faltan para apagar la señal 0x26D (Elzevir_AvanzaAyudante) |
| 0x800A7D97 | `g_mortanius_primeros` | ayudantes de Mortanius que faltan por salir, 2 al empezar |
| 0x800A7D98 | `g_kain_bits` | bits por píxel del sprite de Kain que se dibuja, 4 u 8 |
| 0x800A7D9C | `g_beguile_datos` | sprite, polígono y paso de la animación de BEGUILE |
| 0x800A7DA0 | `g_beguile_pixeles` | memoria para los píxeles de la animación de BEGUILE |
| 0x800A7DA4 | `g_beguile_fichas` | memoria para las fichas de la animación de BEGUILE |
| 0x800A7DA9 | `g_hueco_charcos` | hueco de texturas con los charcos y el agua, el que se anima |
| 0x800A7DAA | `g_cuerpo_bit` | número en g_objetos_quitados del personaje cuyo cuerpo lleva Kain. Nadie lo lee |
| 0x800A7DAC | `g_partida_sitio` | por dónde va la copia de los datos de la partida (Partida_Copia) |
| 0x800A7DB0 | `g_ranura` | ranura de la tarjeta, 1 o 2 |
| 0x800A7DB8 | `g_partida` | el bloque de 8 KB de la partida guardada |
| 0x800A7DBC | `g_marca_brillo` | brillo de las marcas del plano, la del objetivo y la del destino elegido, que sube y baja (Plano_LateObjetivo) |
| 0x800A7DC0 | `g_marca_paso` | lo que cambia el brillo de cada marca en cada cuadro, con signo |
| 0x800A7DC4 | `g_elige_destino` | si no es 0, el plano deja elegir adónde volar |
| 0x800A7DC5 | `g_elige_baliza` | si no es 0, el plano deja elegir una baliza |
| 0x800A7DC6 | `g_voces_ultima` | dónde se mete la siguiente voz |
| 0x800A7DC7 | `g_voces_primera` | la próxima voz que se dirá |
| 0x800A7DC8 | `g_dejoule_voz` | 1 si queda por decir la frase de la lucha contra DeJoule y Bane |
| 0x800A7DCC | `g_piezas_faltan` | un bit por cada objeto que falta por dejar en los Pilares (Kain_DejaPiezas) |
| 0x800A7DD8 | `g_voces_sin_oir3` | un bit por voz que aún no se ha dicho, las de los mapas 20, 24 y 63 |
| 0x800A7DDC | `g_hachas_cuenta` | vueltas que lleva pulsado el golpe con las hachas, y con más de 5 empieza el golpe que da vueltas |
| 0x800A7DDD | `g_transicion_cuenta` | con 1 empiezan las voces y la canción de la sección, con más cuenta atrás hasta g_transicion |
| 0x800A7DDE | `g_elzevir_voces` | si Elzevir ha dicho ya su frase, 0 no, 1 la está diciendo y 2 sí |
| 0x800A7DE0 | `g_videos_sin_ver` | un bit por vídeo que aún no se ha visto |
| 0x800A7DE4 | `g_veneno_baja` | 1 mientras el veneno baja de la barra de vida (Kain_BajaVeneno) |
| 0x800A7DE5 | `g_sangre_negra` | 1 si la sangre que gotea es negra, la que hiere a Kain |
| 0x800A7DE6 | `g_kain_estado_antes` | estado de Kain antes del golpe. Nadie lo lee |
| 0x800A7DE7 | `g_kain_accion_antes` | acción de Kain antes del golpe. Nadie la lee |
| 0x800A7DE8 | `g_camara_prisa` | si no es 0, la cámara corre más al seguir a Kain (Camara_SigueAKain), siempre 0 |
| 0x800A7DE9 | `g_azimuth_voces` | cuántas de sus tres frases ha dicho ya Azimuth |
| 0x800A7DEC | `g_muerte_paso` | hacia dónde va el velo negro al morir Kain, 1 se cierra y -1 se abre |
| 0x800A7DF0 | `g_muerte_revive` | 1 si Kain vuelve a la vida con RESTORE |
| 0x800A7DF4 | `g_muerte_quien` | sitio en g_mapa.objetos del asesino que remata a Kain cuando cae en el prólogo |
| 0x800A7DF8 | `g_muerte_llega` | 1 cuando el asesino ha llegado hasta Kain, al caer en el prólogo |
| 0x800A7DF9 | `g_fin_partida` | si no es 0, se acaba la partida y se vuelve al principio |
| 0x800A7DFA | `g_recogida_espera` | vueltas que faltan para que se animen las recogidas, 1 o 5 con STOP TIME |
| 0x800A7DFB | `g_azimuth_primera` | 1 hasta la primera vez que Azimuth llama a un ayudante |
| 0x800A7DFC | `g_moebius_etapa` | etapa de la lucha contra Moebius, de -2 a 2 |
| 0x800A7DFD | `g_moebius_quedan` | personajes que quedan en la lucha contra Moebius |
| 0x800A7DFE | `g_moebius_voces` | frases que se han dicho ya al acercarse a Moebius |
| 0x800A7E00 | `g_unspoken_objeto` | Unspoken, el último jefe |
| 0x800A7E04 | `g_unspoken_fase` | 1 con Unspoken a la vista y 0 escondido |
| 0x800A7E05 | `g_unspoken_visible` | cuadros que faltan para que Unspoken se esconda |
| 0x800A7E06 | `g_unspoken_escondido` | cuadros que faltan para que Unspoken salga junto a Kain |
| 0x800A7E07 | `g_mortanius_fase` | 1 cuando los dos ayudantes de Mortanius han caído y lucha solo |
| 0x800A7E08 | `g_hueco` | sitio libre que ha encontrado Objeto_BuscaHueco en g_objetos |
| 0x800A7E0C | `g_mortanius_vivos` | esqueletos que quedan en pie en la lucha contra Mortanius |
| 0x800A7E0D | `g_mortanius_quedan` | personajes que pueden llamar todavía los ayudantes de Mortanius, 10 al empezar |
| 0x800A7E10 | `g_mortanius_objeto` | Mortanius |
| 0x800A7E14 | `g_mortanius_turno` | a cuál de los dos ayudantes de Mortanius le toca llamar |
| 0x800A7E15 | `g_mortanius_copia_espera` | cuadros que faltan para que Mortanius saque otra copia suya |
| 0x800A7E16 | `g_mortanius_caido` | cuadros que faltan para que Mortanius se levante |
| 0x800A7E17 | `g_mortanius_vidas` | veces que Mortanius puede levantarse todavía, 2 al empezar |
| 0x800A7E18 | `g_truco_paso` | siguiente botón que se espera en la secuencia de un truco |
| 0x800A7E1C | `g_audio_paso` | paso de la carga del audio |
| 0x800A7E20 | `g_audio_peticion` | la petición de lectura del audio |
| 0x800A7E24 | `g_audio_pide` | 1 si hay que rellenar medio búfer |
| 0x800A7E28 | `g_audio_carga` | 1 mientras quedan datos por cargar |
| 0x800A7E2C | `g_audio_bufer` | puntero a g_audio_trozo, el trozo recién leído |
| 0x800A7E30 | `g_audio_empezando` | 1 hasta que se llena la primera mitad y la voz 21 empieza a sonar |
| 0x800A7E34 | `g_audio_espera` | llamadas que lleva Audio_Rellena esperando a la SPU |
| 0x800A7E38 | `g_audio_activo` | 1 desde que empieza el primer audio en streaming |
| 0x800A7E3C | `g_audio_terminado` | 1 cuando el audio ha terminado o se ha detenido |
| 0x800A7E40 | `g_audio_parado` | 1 si la voz de la SPU está apagada |
| 0x800A7E48 | `g_apaga_volumen` | volumen que va bajando mientras la música se apaga, 0 si no |
| 0x800A7E4C | `g_apaga_paso` | lo que baja g_apaga_volumen en cada vuelta |
| 0x800A7E50 | `g_partida_version_leida` | versión de la partida leída |
| 0x800A7E51 | `g_partida_otra_version` | 1 si la partida leída es de otra versión |
| 0x800A7E52 | `g_menu_guarda` | 1 en el menú de guardar (Partida_DibujaMenu) |
| 0x800A7E53 | `g_menu_carga` | 1 en el menú de cargar |
| 0x800A7E54 | `g_partida_solo_cabecera` | si no es 0, Partida_Lee solo lee la cabecera, para la lista de archivos |
| 0x800A7E58 | `g_humo_dibujadas` | partículas de humo de las luces dibujadas en esta vuelta (Particula_DibujaHumo). Nadie lo lee |
| 0x800A7E5C | `g_ondas_cuadro` | cuadro de las ondas del agua, de 0 a 3 (Kain_DibujaOndas) |
| 0x800A7E60 | `g_aparece` | brillo de Kain mientras aparece, de 0 a 128 (Kain_DibujaAparece) |
| 0x800A7E61 | `g_humo_vivas` | partículas del humo de Kain dibujadas en esta vuelta (Kain_DibujaHumo) |
| 0x800A7E62 | `g_luz_turno` | alterna 0 y 1 en Luz_AcercaAlFondo |
| 0x800A7E63 | `g_luz_parpadeo_turno` | alterna 0 y 1 en Luz_CuentaParpadeo |
| 0x800A7E64 | `g_dias` | días que han pasado |
| 0x800A7E68 | `g_dia_luna` | cuenta los mediodías y da la fase de la luna. Empieza en LUNA_LLENA |
| 0x800A7E6C | `g_hora` | hora del juego, en cuartos desde el mediodía |
| 0x800A7E6D | `g_luz_fuera_fin_r` | color al que se acerca la luz de fuera, rojo |
| 0x800A7E6E | `g_luz_fuera_fin_g` | color al que se acerca la luz de fuera, verde |
| 0x800A7E6F | `g_luz_fuera_fin_b` | color al que se acerca la luz de fuera, azul |
| 0x800A7E70 | `g_luz_fuera_r` | luz que entra de fuera en los mapas de interior, roja, que sigue al reloj y a los rayos |
| 0x800A7E71 | `g_luz_fuera_g` | luz que entra de fuera en los mapas de interior, verde |
| 0x800A7E72 | `g_luz_fuera_b` | luz que entra de fuera en los mapas de interior, azul |
| 0x800A7E76 | `g_tiempo_cuantas` | número de partículas del tiempo que hace |
| 0x800A7E78 | `g_relampago` | pasos que le quedan al relámpago |
| 0x800A7E7A | `g_lluvia_hiere` | si la lluvia de esta vuelta hiere a Kain |
| 0x800A7E7B | `g_nieve_hiere` | si la nieve de esta vuelta hiere a Kain |
| 0x800A7E7C | `g_voces_sin_oir2` | un bit por voz que aún no se ha dicho, las del mapa 5 y otras |
| 0x800A7E80 | `g_videos_en_salir` | 1 con el cursor en la salida del menú de vídeos (Opciones_DibujaSalir) |
| 0x800A7E81 | `g_rojo_late` | brillo del color 0xFE, que late de 6 a 57 (Paleta_LateRojo) |
| 0x800A7E82 | `g_marcador_reloj` | 1 si hay que volver a dibujar el reloj del marcador |
| 0x800A7E83 | `g_carga_en_viaje` | 1 mientras el mapa cambia por una transición o un vuelo, sin animación de carga ni canción nueva |
| 0x800A7E84 | `g_vuelo_pilares` | vuelo forzado a DESTINO_PILARES, 2 hasta que cambia de forma y 1 volando (Kain_SufreSuelo) |
| 0x800A7E85 | `g_vuelo_mapa5` | vuelo forzado al mapa 5 sección 24, 2 hasta que cambia de forma y 1 volando |
| 0x800A7E88 | `g_respuesta_ancho` | ancho del dibujo de cada respuesta marcada |
| 0x800A7E90 | `g_respuesta_alto` | alto del dibujo de cada respuesta marcada |
| 0x800A7E98 | `g_cursor_columna` | columna del cursor en la lista de archivos |
| 0x800A7E99 | `g_final` | el final que toca (FINAL_), VICTORY1 tras conseguir el objeto 59 y VICTORY2 con otros desde el 58. Llevan a VIDEO_ACT18 y a VIDEO_ACT17 |
| 0x800A7E9C | `g_voces_sin_oir` | un bit por voz que aún no se ha dicho |
| 0x800A7EA0 | `g_suelo_dibujado` | 1 cuando Mapa_DibujaBajas ya ha dibujado el suelo de esta vuelta |
| 0x800A7EA4 | `g_parpadeo` | vueltas que Kain parpadea después de levantarse, sin recibir golpes |
| 0x800A7EA8 | `g_objetivo` | destino que marca la historia y late en el plano (DESTINO_, Plano_PoneObjetivo) |
| 0x800A7EAC | `g_imagen_voz` | voz que suena con la imagen VP o MVP que se muestra |
| 0x800A7EB0 | `g_sin_teleport` | 1 en las secciones en las que no se puede usar TELEPORT (Mapa_MiraTeleport) |
| 0x800A7EB1 | `g_voz_sin_musica` | 1 durante la conversación del mapa 31, en la que la canción no vuelve entre voz y voz |
| 0x800A7EB4 | `g_voz_en_marcha` | número de la voz que suena, 0 con una canción. Nadie lo lee |
| 0x800A7EB8 | `g_puede_volar` | 0 desde que Kain llega al mapa 44, y ya no puede elegir el murciélago |
| 0x800A7EBA | `g_kain_frenado` | cuadros que le quedan a Kain andando a la mitad de velocidad (Kain_RecibeEfecto) |
| 0x800A7EBC | `g_videos_todos` | 1 para poder ver todos los vídeos |
| 0x800A7ECC | `g_inventario_voz` | vueltas que faltan para que la voz describa lo elegido, -1 si ya no hay nada que decir |
| 0x800A7FCC | `g_kain_lista_empujado` | orden de los cuadros de Kain cuando lo empujan, uno solo |
| 0x800A7FD0 | `g_kain_lista_quieto` | orden de los cuadros de Kain quieto, uno solo |
| 0x800A7FD4 | `g_disparo_paso` | paso de Kain en el que salió el último disparo de los cuerpos 36 y 37, para no repetirlo |
| 0x800A7FE8 | `g_tiempo_empezadas` | pasos desde que empieza el tiempo que hace, y cada cuatro se pone en marcha una partícula más |
| 0x800A7FEC | `g_rapidas_formas` | forma de Kain de cada hueco de la lista rápida de formas (Inventario_AbreRapida) |
| 0x800A803C | `g_vuelo_forzado` | 1 desde Kain_EmpiezaVueloForzado hasta que Kain cambia de forma |
| 0x800A8040 | `g_azar_tabla` | tabla de 1024 números al azar en la memoria rápida |
| 0x800A8048 | `g_video_datos0` | memoria para los datos de un cuadro del vídeo |
| 0x800A804C | `g_video_datos1` | memoria para los datos del cuadro siguiente del vídeo |
| 0x800A8050 | `g_video_imagen` | memoria para una tira de imagen descomprimida |
| 0x800A8054 | `g_video_anillo` | memoria en anillo de la lectura del vídeo, 32 sectores |
| 0x800A8058 | `g_video_ancho` | ancho del vídeo, en píxeles de 16 bits |
| 0x800A805C | `g_video_alto` | alto del vídeo, en píxeles |
| 0x800A8060 | `g_voz_spu` | voz de la SPU en la que suena el último efecto, de 0 a 16 |
| 0x800A8064 | `g_efectos_leido` | bytes de efectos de sonido que ya se han leído |
| 0x800A806C | `g_cd_errores` | errores de lectura seguidos, y al tercero se repite la petición |
| 0x800A8070 | `g_cd_moviendo` | 1 hasta que el CD avisa de que ha llegado a la posición pedida |
| 0x800A8078 | `g_cd_leyendo` | 1 mientras se lee del CD. Nadie lo lee |
| 0x800A8088 | `g_audio_estado` | cómo estaba la voz 21 de la SPU al hacer la pausa. Nadie lo lee |
| 0x800A80BC | `g_partida_version` | versión de las partidas que guarda este juego |
| 0x800A80C0 | `g_columna_primero` | primer bloque de cada columna de la lista de partidas (Partida_EligeEntrada) |
| 0x800A80C4 | `g_columna_ultimo` | último bloque de cada columna de la lista de partidas |
| 0x800A8110 | `g_unspoken_muerto` | 1 cuando Unspoken ha caído |
| 0x800A812C | `g_creditos_cafe` | 1 hasta que sale MADE BY THIS PROJECT y suena el café |
| 0x800A812D | `g_letra_pequena` | 1 para escribir con la letra pequeña (Partida_EscribeNombre) |
| 0x800A8198 | `g_evento_contador0` | evento de la BIOS para el contador 0 |
| 0x800A819C | `g_ctm_descomprimido` | textura .CTM del mapa ya descomprimida |
| 0x800A81A0 | `g_evento_contador1` | evento de la BIOS para el contador 1, el de las medidas de depuración |
| 0x800A81A4 | `g_contador1_fin` | última lectura del contador 1 al acabar de medir |
| 0x800A81A8 | `g_azar_paso` | entrada de g_azar_tabla que toca |
| 0x800A81AC | `g_video_minuto` | sitio del vídeo en el disco, minuto |
| 0x800A81AD | `g_video_segundo` | sitio del vídeo en el disco, segundo |
| 0x800A81AE | `g_video_sector` | sitio del vídeo en el disco, sector |
| 0x800A81B0 | `g_video_primera_tira` | 1 hasta la primera tira de cada cuadro (Video_AvisoTira) |
| 0x800A81B4 | `g_video_fin` | 1 al llegar al último cuadro del vídeo |
| 0x800A81B8 | `g_video_cuadros` | cuadros del vídeo que se va a reproducir |
| 0x800A81BC | `g_evento_sw_fin` | evento de la tarjeta, fin de la operación (SwCARD, EvSpIOE) |
| 0x800A81C0 | `g_evento_sw_error` | evento de la tarjeta, error (SwCARD, EvSpERROR) |
| 0x800A81C4 | `g_evento_sw_tiempo` | evento de la tarjeta, tiempo agotado (SwCARD, EvSpTIMOUT) |
| 0x800A81C8 | `g_evento_sw_nueva` | evento de la tarjeta, tarjeta nueva (SwCARD, EvSpNEW) |
| 0x800A81CC | `g_evento_hw_fin` | evento del hardware de la tarjeta, fin (HwCARD, EvSpIOE) |
| 0x800A81D0 | `g_evento_hw_error` | evento del hardware de la tarjeta, error (HwCARD, EvSpERROR) |
| 0x800A81D4 | `g_evento_hw_tiempo` | evento del hardware de la tarjeta, tiempo agotado (HwCARD, EvSpTIMOUT) |
| 0x800A81D8 | `g_evento_hw_nueva` | evento del hardware de la tarjeta, tarjeta nueva (HwCARD, EvSpNEW) |
| 0x800A81F4 | `g_poligono_libre` | siguiente POLY_GT4 libre del búfer activo |
| 0x800A81FC | `g_voz_escena` | escena con voces en marcha (Voz_SigueEscena), 0 si no hay ninguna |
| 0x800A8200 | `g_cuerpo_tipo_efecto` | lo que valía tipo_efecto de Kain antes de entrar en el cuerpo, para volver a ponerlo |
| 0x800A820C | `g_num_mapa` | número del mapa actual |
| 0x800A8210 | `g_bando0_cuantas` | cuántas plantillas tiene el bando 0 |
| 0x800A8214 | `g_tormenta_luz` | luz de la tormenta |
| 0x800A8218 | `g_inventario_fondos` | en cuántos de los dos búferes se ha puesto ya el fondo del inventario |
| 0x800A821C | `g_volumen_sale` | 1 para salir del menú de volumen |
| 0x800A8220 | `g_opciones_sale` | 1 para salir del menú de opciones |
| 0x800A8224 | `g_escena_cuantos` | cuántas cosas hay en g_escena |
| 0x800A8228 | `g_fuente_depuracion` | canal de la fuente de depuración |
| 0x800A822C | `g_audio_leido` | bytes que ya se han leído de la canción o la voz que suena |
| 0x800A8230 | `g_plano_pixeles` | píxeles de las imágenes del plano |
| 0x800A823C | `g_inventario_icono` | el icono elegido en el inventario (ICONO_), que abre su lista |
| 0x800A8240 | `g_cd_destino` | dónde se copia el sector siguiente |
| 0x800A8244 | `g_kain_cuadros` | cuántos cuadros tiene el sprite de Kain, menos uno |
| 0x800A8248 | `g_cuerpo_lento` | el campo lento de Kain al dejar su cuerpo |
| 0x800A824C | `g_globmiss_fichas` | fichas de GLOBMISS, los dibujos sueltos que siempre están cargados |
| 0x800A8250 | `g_pill_posicion` | dónde empieza en PILL.BIG el archivo abierto |
| 0x800A8258 | `g_mortanius_ayudantes` | los dos ayudantes de Mortanius |
| 0x800A8260 | `g_unspoken_sacude_paso` | paso en el que va Unspoken_SacudeVista, 0 o 1 |
| 0x800A8264 | `g_cuerpo_seccion` | sección en la que espera el cuerpo de Kain |
| 0x800A8268 | `g_leido` | posición de lectura en el búfer |
| 0x800A826C | `g_transicion` | el vídeo de la transición que hará Juego_HaceTransicion al acabar la cuenta (VIDEO_) |
| 0x800A8270 | `g_spu_efectos` | sitio en la SPU de los efectos de sonido, 0x70000 bytes (Sonido_PreparaSpu) |
| 0x800A8278 | `g_murcielagos_vuelven` | 1 cuando los murciélagos ya se juntan en el sitio de Kain para rehacerlo |
| 0x800A827C | `g_unspoken_sacude_cuenta` | cuadros que faltan para el paso siguiente de Unspoken_SacudeVista |
| 0x800A8280 | `g_cursor_bloque` | bloque de la tarjeta en el que está el cursor |
| 0x800A8284 | `g_bando1_cuantas` | cuántas plantillas tiene el bando 1 |
| 0x800A8288 | `g_audio_mitad` | mitad del audio que toca llenar, 0 o 1, de 0x6800 bytes cada una |
| 0x800A8290 | `g_pagina_personajes` | página (0x340, 0) de 4 bits sin sumar, la de Kain y los personajes |
| 0x800A8294 | `g_partida_hecho` | qué enseña el menú de las partidas además del fondo (HECHO_) |
| 0x800A8298 | `g_forma_anim` | animación de Kain antes de cambiar de forma, para volver a ella |
| 0x800A829C | `g_pagina_efectos` | página (0x340, 0) de 8 bits, la de los efectos |
| 0x800A82A0 | `g_spu_audio` | sitio en la SPU del audio en streaming, dos mitades de 0x6800 bytes |
| 0x800A82A4 | `g_spu_audio2` | sitio en la SPU de la segunda mitad del audio en streaming |
| 0x800A82A8 | `g_tarjeta1` | estado de la tarjeta de memoria de la ranura 1 (TARJETA_, Tarjeta_PideEstado) |
| 0x800A82AC | `g_tarjeta2` | estado de la tarjeta de memoria de la ranura 2 (TARJETA_) |
| 0x800A82B0 | `g_icono_objetos_fichas` | fichas del icono de los objetos |
| 0x800A82B4 | `g_cuerpo_espera_paso` | el campo espera de Kain al dejar su cuerpo |
| 0x800A82BC | `g_propio_fichas` | memoria para las fichas del sprite del hechizo que va con Kain |
| 0x800A82C0 | `g_bufer` | el búfer de dibujo activo |
| 0x800A82C8 | `g_cuerpo_mapa` | mapa en el que espera el cuerpo de Kain |
| 0x800A82CC | `g_unspoken_empujado` | 1 si un golpe ha empujado a Unspoken |
| 0x800A82D0 | `g_sprites_libre` | dónde se carga el sprite siguiente de la sección |
| 0x800A82D4 | `g_partida_suma` | suma de control de la partida |
| 0x800A82D8 | `g_pagina_objetos` | página (0x3C0, 0) de 8 bits, la de POWERUP.TIM |
| 0x800A82E0 | `g_icono_hechizos_fichas` | fichas del icono de los hechizos |
| 0x800A82E4 | `g_lista_particulas` | lista de dibujo de las partículas |
| 0x800A82EC | `g_globmiss_pixeles` | píxeles de GLOBMISS, los dibujos sueltos que siempre están cargados |
| 0x800A82F0 | `g_sprite_tamano` | bytes de píxeles del último sprite cargado |
| 0x800A82F4 | `g_baliza` | la baliza elegida en el plano |
| 0x800A82F8 | `g_videos_fichas` | fichas, con su paleta, de las imágenes del menú de vídeos (VIDEOS.SDP) |
| 0x800A82FC | `g_cd_resultado` | resultado de la última lectura (Pill_LeeSectores) |
| 0x800A8300 | `g_cuerpo_espera_cuenta` | el campo espera_cuenta de Kain al dejar su cuerpo |
| 0x800A8304 | `g_pagina_objetos_suma` | página (0x3C0, 0) de 8 bits que suma los colores, la de POWERUP.TIM |
| 0x800A830C | `g_partida_hora` | hora de la partida en cuartos de hora, contando desde medianoche |
| 0x800A8310 | `g_malek_espera` | cuadros que faltan para el ataque o el paso siguiente de Malek |
| 0x800A8314 | `g_audio_archivo` | sitio en PILL.BIG de la canción o la voz que suena |
| 0x800A8318 | `g_partida_eligiendo` | 1 mientras se elige un archivo |
| 0x800A831C | `g_texto_fichas` | fichas del sprite TEXT.SDR |
| 0x800A8320 | `g_moebius_final` | Moebius cuando vuelve a salir en la última sección, vencido el falso Kain, y su caída acaba la lucha |
| 0x800A8324 | `g_luz_humo` | la luz que echa humo en vez de tener dibujo, -1 si ninguna |
| 0x800A8328 | `g_malek_repite` | ataques seguidos de Malek, y en el barrido hasta dónde llega |
| 0x800A832C | `g_forma_antes` | forma de Kain antes de cambiar |
| 0x800A8330 | `g_fuera_x` | última casilla de Kain en el mapa 1, en x |
| 0x800A8334 | `g_fuera_y` | última casilla de Kain en el mapa 1, en y |
| 0x800A833C | `g_cursor_inicio` | archivo en el que estaba el cursor al empezar la vuelta |
| 0x800A8354 | `g_cursor_antes` | archivo en el que estaba el cursor en el paso anterior |
| 0x800A835C | `g_forma_dir` | dirección de Kain antes de cambiar de forma |
| 0x800A8368 | `g_marca_kain_periodo` | cuadros que dura cada parpadeo de la marca de Kain |
| 0x800A836C | `g_escena_libre` | siguiente sitio libre de g_escena |
| 0x800A8370 | `g_tormenta` | 1 si hay tormenta |
| 0x800A8374 | `g_contador1_lineas` | líneas de pantalla que tardó la vuelta anterior, según el contador 1 |
| 0x800A8378 | `g_cursor_dibujado` | archivo que se ha dibujado como elegido, -1 ninguno |
| 0x800A837C | `g_zoom` | hacia dónde cambia la escala de la vista, -1 o 1, y 0 si no cambia |
| 0x800A8380 | `g_inv_piezas_pixeles` | memoria para los píxeles de las piezas sueltas del inventario |
| 0x800A8384 | `g_escena_objetos` | cuántos personajes ha apuntado Escena_ArmaLista. Nadie lo lee |
| 0x800A8388 | `g_ctm_comprimido` | textura .CTM del mapa tal como viene en PILL.BIG (Mapa_CargaTextura) |
| 0x800A838C | `g_icono_objetos_pixeles` | píxeles del icono de los objetos |
| 0x800A8390 | `g_cuerpo_px` | dónde espera el cuerpo de Kain, x en píxeles por 65536 |
| 0x800A8394 | `g_cuerpo_py` | dónde espera el cuerpo de Kain, y en píxeles por 65536 |
| 0x800A8398 | `g_propio_pixeles` | memoria para los píxeles del sprite del hechizo que va con Kain |
| 0x800A839C | `g_inv_fondo_pixeles` | memoria para los píxeles del fondo del inventario |
| 0x800A83A4 | `g_cuerpo_vida` | vida de Kain al dejar su cuerpo |
| 0x800A83A8 | `g_audio_queda` | bytes que quedan por leer de la canción o la voz |
| 0x800A83AC | `g_cuerpo_cuadros` | cuántos cuadros tiene el sprite del cuerpo poseído, menos uno |
| 0x800A83B0 | `g_pagina_jefe` | página (0x380, 0) de 8 bits, la de NUPPIES.TIM y MALEKS.TIM |
| 0x800A83B4 | `g_icono_hechizos_pixeles` | píxeles del icono de los hechizos |
| 0x800A83B8 | `g_unspoken_escala` | escala de la vista antes del golpe de Unspoken, para volver a ella |
| 0x800A83BC | `g_videos_pixeles` | píxeles de las imágenes del menú de vídeos (VIDEOS.SDP) |
| 0x800A83C4 | `g_botones_antes` | botones de la vuelta anterior |
| 0x800A83D0 | `g_pagina_jefe_suma` | página (0x380, 0) de 8 bits que suma los colores, la de NUPPIES.TIM y MALEKS.TIM |
| 0x800A83D4 | `g_cuerpo_forma` | forma de Kain al dejar su cuerpo |
| 0x800A83D8 | `g_num_balizas` | cuántas balizas de murciélago ha abierto Kain |
| 0x800A83DC | `g_audio_tamano` | bytes que ocupa entera la canción o la voz que suena. Nadie lo lee |
| 0x800A83E0 | `g_texto_pixeles` | píxeles del sprite TEXT.SDR |
| 0x800A83E8 | `g_hueco_numero` | número del sitio libre que ha encontrado Objeto_BuscaHueco, contando desde 1 |
| 0x800A83EC | `g_cuerpo_tipo` | tipo del personaje cuyo cuerpo lleva Kain |
| 0x800A83F0 | `g_boton_nuevo` | 1 en la vuelta en que se pulsa un solo botón |
| 0x800A83F4 | `g_tormenta_cuenta` | cuenta de la tormenta, de 50 a 9 mientras llega y de 8 a 0 cuando se va |
| 0x800A83F8 | `g_refuerzos0` | refuerzos que le quedan al bando 0 |
| 0x800A83FC | `g_lista_cursor` | sitio del cursor en cada lista del inventario |
| 0x800A8404 | `g_icono_equipo_fichas` | fichas del icono de las armas y armaduras |
| 0x800A8408 | `g_bando0` | plantillas del bando 0 |
| 0x800A8410 | `g_lista_elegido` | lo elegido en cada lista del inventario |
| 0x800A8418 | `g_num_archivos` | cuántos archivos hay en la tarjeta |
| 0x800A841C | `g_rapida_fichas` | fichas, con su paleta, de los dibujos de las listas rápidas (STATOBJS.SDP y ST_ITEMS.SDP) |
| 0x800A8420 | `g_cursor_archivo` | archivo en el que está el cursor |
| 0x800A8428 | `g_inv_kain_pixeles` | memoria para la imagen de Kain en el inventario |
| 0x800A842C | `g_fuera_seccion` | última sección del mapa 1 en la que estuvo Kain, para enseñarlo en el plano desde los otros mapas |
| 0x800A8430 | `g_avisos_dichos` | un bit por aviso que ya se ha dicho |
| 0x800A8438 | `g_pill_tamano` | tamaño del último archivo leído |
| 0x800A843C | `g_tiempo_cantidad` | cuánto llueve o nieva, de 40 a 100. Particula_EmpiezaTiempo lo cambia enseguida por otro número al azar |
| 0x800A8440 | `g_tramo_dia` | el tramo del día (TRAMO_, Reloj_PoneTramo) |
| 0x800A8444 | `g_inv_objetos_fichas` | fichas, con su paleta, de los dibujos de lo que se puede llevar |
| 0x800A8448 | `g_audio_pausa` | vueltas que faltan para dar por acabada la canción o la voz (Audio_Atiende) |
| 0x800A844C | `g_cuerpo_banderas` | banderas del personaje que posee Kain (Kain_EntraEnObjeto). Nadie las lee |
| 0x800A8450 | `g_inventario_kain` | 3 si hay que dibujar a Kain con el equipo nuevo, 2 para copiarlo al otro búfer y 1 cuando ya está |
| 0x800A8454 | `g_cuerpo_velocidad` | velocidad de Kain al dejar su cuerpo |
| 0x800A8458 | `g_truco_empezado` | truco con los botones a medio pulsar (TRUCO_, Mando_Lee) |
| 0x800A845C | `g_botones` | botones pulsados |
| 0x800A8460 | `g_malek_fase` | fase de la lucha contra Malek, de 0 a 4 y 100 en el barrido |
| 0x800A8464 | `g_partida_guardada` | 1 si se ha guardado encima de otra (Partida_Reemplaza) |
| 0x800A846C | `g_william_fase` | fase de la escena de William y Moebius, 0 hasta que acaba la voz |
| 0x800A8470 | `g_malek_empujones` | veces que Kain ha empujado a Malek en esta tanda, que cae a la tercera |
| 0x800A8474 | `g_forma_sprite_datos` | a lo que apunta g_forma_sprite, los píxeles y las fichas del sprite de la forma |
| 0x800A847C | `g_muerte_cuenta` | cuadros desde que se llama al asesino, al caer Kain en el prólogo |
| 0x800A8488 | `g_icono_equipo_pixeles` | píxeles del icono de las armas y armaduras |
| 0x800A848C | `g_luna` | fase de la luna, de 0 a 7 (LUNA_LLENA) |
| 0x800A8494 | `g_hate` | lo que le queda al hechizo HATE, los enemigos se atacan entre ellos |
| 0x800A8498 | `g_creditos_cuantas` | cuántas frases de los créditos hay ahora en pantalla |
| 0x800A849C | `g_moebius_habla` | 1 si Moebius puede decir otra frase al llamar ayudantes |
| 0x800A84A0 | `g_malek_numero` | sitio de Malek en g_objetos |
| 0x800A84A4 | `g_tiles_vacias` | puntos del sprite que no dan partícula por ser transparentes. Nadie lo lee |
| 0x800A84B0 | `g_videos_sale` | 1 para salir del menú de vídeos |
| 0x800A84B4 | `g_refuerzos1` | refuerzos que le quedan al bando 1 |
| 0x800A84B8 | `g_cd_faltan` | sectores que faltan por leer |
| 0x800A84BC | `g_rapida_pixeles` | píxeles de los dibujos de las listas rápidas (STATOBJS.SDP y ST_ITEMS.SDP) |
| 0x800A84C0 | `g_bando1` | plantillas del bando 1 |
| 0x800A84C4 | `g_malek_caidas` | caídas de Malek más una, y en el barrido el paso de su animación |
| 0x800A84C8 | `g_rapidas_hay` | 1 en las listas rápidas que no están vacías |
| 0x800A84CC | `g_iconos_mueven` | 1 en los iconos del inventario que se están animando |
| 0x800A84D0 | `g_lista_primera` | primera entrada que se ve de cada lista del inventario |
| 0x800A84DC | `g_armadura_antes` | armadura de Kain antes de cambiar de forma |
| 0x800A84E0 | `g_opcion` | opción elegida en el menú de opciones (OPCION_) |
| 0x800A84E4 | `g_audio_spu` | copia de g_spu_audio que usa Audio_Rellena |
| 0x800A84E8 | `g_tormenta_dura` | cuartos de hora que le quedan a la tormenta (Reloj_Avanza) |
| 0x800A84F0 | `g_plano_elige` | 1 si el plano se abre para elegir adónde volar (PLANO_VIAJE). Nadie lo lee |
| 0x800A84F4 | `g_pill_inicio` | posición de PILL.BIG en el disco, en bytes |
| 0x800A84F8 | `g_seccion` | sección actual del mapa, en una cuadrícula de 10 de ancho |
| 0x800A84FC | `g_pill_entradas` | cuántos archivos hay en PILL.BIG |
| 0x800A8500 | `g_inv_objetos_pixeles` | píxeles de los dibujos de lo que se puede llevar |
| 0x800A8504 | `g_partida_cargada` | 1 si se acaba de cargar una partida |
| 0x800A8508 | `g_tiempo_lado` | hacia qué lado empuja el viento a las partículas del tiempo, -1 o 1 |
| 0x800A850C | `g_kain_golpea` | 1 si Kain está dando un golpe en este paso (Kain_Mueve) |
| 0x800A8510 | `g_plano_centro_x` | punto del plano que se centra en la pantalla, en x |
| 0x800A8514 | `g_plano_centro_y` | punto del plano que se centra en la pantalla, en y |
| 0x800A8518 | `g_malek_y` | altura del barrido de Malek |
| 0x800A851C | `g_particulas_llegadas` | partículas de sangre que ya han llegado a Kain (Particula_LlevaAKain). Nadie lo lee |
| 0x800A8520 | `g_plano_fichas` | fichas de las imágenes del plano |
| 0x800A8524 | `g_partida_borrando` | 1 mientras se borra la partida vieja para guardar encima |
| 0x800A852C | `g_audio_alterna` | alterna 0 y 1 cada vez que se llena una mitad. Nadie lo lee |
| 0x800A8530 | `g_audio_spu2` | copia de g_spu_audio2. Nadie la lee |
| 0x800A8534 | `g_unspoken_sacude` | 1 mientras la vista se acerca y se aleja por el golpe de Unspoken (Unspoken_SacudeVista) |
| 0x800A8538 | `g_sprite_dy` | lo que se sube el sprite que se coloca, -30 con algunos personajes (Objeto_Dibuja) |
| 0x800A8540 | `g_muriendo` | distinto de 0 mientras Kain muere o lo levanta RESTORE |
| 0x800A8544 | `g_botones_sale` | 1 para salir del menú de botones |
| 0x800A8548 | `g_volumen_distancia` | lo que baja el volumen de un efecto por cada casilla que está lejos de Kain |
| 0x800A854C | `g_video` | datos del vídeo en marcha, sus búferes y las dos zonas de la VRAM |
| 0x800AF640 | `g_balizas_seccion` | sección de cada baliza de murciélago |
| 0x800AF65C | `g_kain_pasos` | pasos que dura cada cuadro de las animaciones de Kain |
| 0x800AF668 | `g_voces` | cola circular de 16 voces por decir |
| 0x800AF688 | `g_kain_primero` | primer cuadro de cada dirección y animación de Kain |
| 0x800AF6F4 | `g_humo` | las partículas de humo de cada luz. La fila 0 es también la del humo de Kain |
| 0x800B1B84 | `g_sprite_video` | sprite de las imágenes del menú de vídeos |
| 0x800B1B98 | `g_personajes_orden` | de cada plantilla, la lista con el orden de los cuadros de cada animación |
| 0x800B1D08 | `g_partidas_nombre` | título de cada partida guardada |
| 0x800B1F08 | `g_poli_vida_max` | polígono de la recogida que sube la vida máxima |
| 0x800B1F30 | `g_sprite_flechas` | sprite de las flechas que dicen que la lista sigue |
| 0x800B1F44 | `g_personajes_hasta` | cuántas fichas iban cargadas al acabar cada plantilla |
| 0x800B1F70 | `g_destinos_vistos` | 1 en los destinos del vuelo que ya se pueden elegir |
| 0x800B1F7C | `g_escena` | lo que se dibuja en esta vuelta, de atrás adelante según su y |
| 0x800B277C | `g_sprite_rapida_cifras` | sprite de las cifras de las listas rápidas |
| 0x800B2790 | `g_tiles_cuerpo` | primitivas TILE de las partículas de los cuerpos, 0x300 |
| 0x800B5790 | `g_poli_texto` | polígono del sprite TEXT.SDR (Sprite_CargaTexto, que no llama nadie) |
| 0x800B57B8 | `g_peticiones` | las 16 peticiones de lectura del CD |
| 0x800B5978 | `g_secciones_vistas` | secciones que Kain conoce en el plano |
| 0x800B59DC | `g_efectos` | proyectiles y efectos en marcha |
| 0x800B70DC | `g_balizas_estado` | estado de cada baliza de murciélago, 0 si no hay |
| 0x800B70F8 | `g_beguile_pixeles_datos` | a lo que apunta g_beguile_pixeles |
| 0x800B80F8 | `g_paleta_rgb` | paleta del último sprite cargado, 256 colores RGB |
| 0x800B83F8 | `g_forma_fichas` | memoria para las fichas del sprite de la forma |
| 0x800B85D8 | `g_sprite_marco` | sprite del marco de cada hueco de la lista rápida |
| 0x800B85EC | `g_inv_piezas` | imagen con las piezas sueltas del inventario y su sitio en la VRAM |
| 0x800B8608 | `g_huecos_pagina` | página de textura de cada hueco (Mapa_CalculaPaginas) |
| 0x800B8680 | `g_poli_objeto` | polígono de los dibujos de lo que se puede llevar |
| 0x800B86A8 | `g_mapa` | todo lo que viene en el archivo .CMP de la sección, en una sola estructura (Mapa en include/variables.h) |
| 0x800C7F08 | `g_inv_fondo` | imagen del fondo del inventario y su sitio en la VRAM |
| 0x800C7F24 | `g_trozos` | los seis trozos en los que se parte un cuerpo, para cada sistema de partículas |
| 0x800C8204 | `g_sprite_fondo_equipo` | sprite del fondo de la lista de armas y armaduras |
| 0x800C8218 | `g_sprite_salpicadura` | sprite de la salpicadura en la barra de vida |
| 0x800C822C | `g_creditos_visibles` | las 20 frases que pueden estar en pantalla a la vez (Creditos_AnadeFrase) |
| 0x800C82A4 | `g_objetos_quitados` | un bit por personaje que ya no está |
| 0x800C85CC | `g_sprite_cifras` | sprite de las cifras del inventario |
| 0x800C85F8 | `g_bufer_sprites` | memoria que se reparte entre los sprites que siempre están cargados (Juego_ReparteBuferes) |
| 0x800D3AB8 | `g_poli_llama` | polígono de las llamas, 6 cuadros de 12 x 36 |
| 0x800D3AE0 | `g_poli_enerbank` | polígono de la luz de ENERBANK que da vueltas sobre Kain |
| 0x800D3B08 | `g_marcador_datos` | el archivo GAME/VORTOUT.ALL, con las partes del marcador que se animan |
| 0x800E4308 | `g_paleta_salpicadura` | colores de la salpicadura |
| 0x800E4348 | `g_icono_baliza` | polígono con la marca de cada baliza en el plano |
| 0x800E4370 | `g_sprite_sangre` | sprite de la sangre que gotea en el marcador |
| 0x800E4384 | `g_poli_vida` | polígono de la recogida que da vida |
| 0x800E43AC | `g_poli_sin_luz` | polígono de los dibujos que se ven igual sin luz |
| 0x800E43D4 | `g_personajes_sprite` | sprite de cada plantilla de la sección, sus fichas y sus píxeles |
| 0x800E5A2C | `g_tiempo_primitivas` | primitiva de cada partícula del tiempo, TILE o LINE_F2 |
| 0x800E822C | `g_poli_humo` | polígono de las partículas de humo |
| 0x800E8254 | `g_poli_luz` | polígono de los dibujos de las luces |
| 0x800E827C | `g_llamas_x` | sitio de cada llama sobre el cuerpo que arde, en x |
| 0x800E8344 | `g_llamas_y` | sitio de cada llama sobre el cuerpo que arde, en y |
| 0x800E840C | `g_marca_kain` | polígono con la marca de Kain en el plano |
| 0x800E8434 | `g_paleta_trabajo` | paleta que se cambia en memoria y se vuelve a subir a la VRAM (Paleta_SecaFuente) |
| 0x800E8634 | `g_paginas_8bits` | página de textura (0x340, 0) de 8 bits con cada tipo de mezcla (Juego_PreparaPoligonos) |
| 0x800E864C | `g_sprite_golpes` | sprite de los golpes de Kain en el marcador |
| 0x800E8660 | `g_inventario` | lo que tiene Kain, 19 objetos, 10 armas y armaduras, 13 hechizos y cuántos hay de cada clase |
| 0x800E8754 | `g_imagen_tim` | donde se cargan las demás imágenes TIM (Imagen_Carga, Marcador_CargaImagenes) |
| 0x800E87B4 | `g_buferes` | los dos búferes de dibujo |
| 0x800F78DC | `g_bufer_pixeles` | búfer grande para los píxeles de las imágenes |
| 0x8013ED7C | `g_forma_pixeles_datos` | a lo que apunta g_forma_pixeles |
| 0x8014B4B4 | `g_sprites_datos` | la memoria de los sprites de la sección, a la que apunta g_sprites_inicio |
| 0x801ACF34 | `g_paleta_sangre` | colores de la sangre que gotea |
| 0x801ACFFC | `g_murcielagos` | los seis murciélagos en los que se deshace Kain para volar |
| 0x801AD074 | `g_sprite_pie_energia` | sprite del pie de la barra de energía |
| 0x801AD088 | `g_paleta_vida` | colores de la barra de vida, para teñirlos de verde y volver a ponerlos |
| 0x801AD0A8 | `g_beguile_sprite` | a lo que apunta g_beguile_datos |
| 0x801AD0E8 | `g_iconos` | animación de los tres iconos del inventario |
| 0x801AD130 | `g_luz_azul` | azul de la luz de cada casilla |
| 0x801AEAD4 | `g_kain_fichas` | fichas del sprite de Kain |
| 0x801AFD94 | `g_paginas_4bits` | página de textura (0x340, 0) de 4 bits con cada tipo de mezcla (Juego_PreparaPoligonos) |
| 0x801AFDA4 | `g_luz_verde` | verde de la luz de cada casilla |
| 0x801B1748 | `g_ocupacion` | quién está en cada casilla, 0 nadie, NUMERO_KAIN o el número de un personaje |
| 0x801B3048 | `g_parte_fichas` | fichas de cada clase de parte, dentro de VORTOUT.ALL |
| 0x801B3058 | `g_imagen_pantalla` | imagen TIM de las pantallas fijas |
| 0x801B3074 | `g_archivos_propios` | 1 en las entradas de la tarjeta que son partidas de este juego |
| 0x801B3088 | `g_luz_roja` | rojo de la luz de cada casilla |
| 0x801B4A30 | `g_poli_aviso` | polígono de los avisos de la tarjeta (Partida_DibujaAviso) |
| 0x801B4A5C | `g_marcador_modos` | modos de dibujo de las tres primeras páginas del marcador |
| 0x801B4A80 | `g_tiempo_particulas` | las partículas del tiempo que hace |
| 0x801B7C80 | `g_casillas_hechas` | un bit por casilla especial que ya ha hablado |
| 0x801B7D18 | `g_poli_zona` | polígono de las zonas (Zona_Dibuja) |
| 0x801B7D4C | `g_bufer_trabajo` | búfer grande para leer y descomprimir, 33 sectores del CD |
| 0x801C854C | `g_inv_modos` | modos de dibujo de las páginas de textura del inventario |
| 0x801C85C4 | `g_personajes_pasos` | de cada plantilla, los pasos que dura cada cuadro de sus nueve animaciones |
| 0x801C8660 | `g_personajes_primero` | de cada plantilla, el primer cuadro de cada animación y dirección |
| 0x801C89E8 | `g_moebius_ayudantes` | los ayudantes que llama Moebius en cada una de sus tres últimas etapas |
| 0x801C8A0C | `g_bufer_lectura` | búfer de lectura de 8 KB |
| 0x801CAA10 | `g_sprite_tramo` | sprite del tramo nuevo de la barra de energía |
| 0x801CAA2C | `g_efecto_kain_datos` | a lo que apunta g_efecto_kain |
| 0x801CAA74 | `g_kain_datos` | los datos de Kain, a los que apunta g_kain |
| 0x801CAB2C | `g_balizas_x` | casilla de las balizas de murciélago (BAD ASS MINOR BAT ERROR) |
| 0x801CAB48 | `g_balizas_y` | casilla de las balizas de murciélago |
| 0x801CAB64 | `g_llamas` | las llamas que caen con TIEMPO_FUEGO (Particula_AnimaLlama) |
| 0x801CABC4 | `g_archivos_dias` | días de cada partida |
| 0x801CABE4 | `g_sprite_rapida_objeto` | sprite de los dibujos de las listas rápidas |
| 0x801CABF8 | `g_personajes_tamano` | cuánto ocupan los píxeles de cada plantilla |
| 0x801CAC20 | `g_sprites_iconos` | sprites de los tres iconos quietos |
| 0x801CAC5C | `g_parte_pixeles` | píxeles de cada clase de parte, dentro de VORTOUT.ALL |
| 0x801CAC6C | `g_archivos` | nombres de los archivos de la tarjeta |
| 0x801CAD9C | `g_zonas_abiertas` | un bit por zona que ya se ha abierto |
| 0x801CAE9C | `g_kain_orden` | lista con el orden de los cuadros de cada animación de Kain |
| 0x801CAEC4 | `g_sprite_rapida_letras` | sprite de los marcos y letras de las listas rápidas |
| 0x801CAEDC | `g_lzss_ventana` | los últimos 4096 bytes descomprimidos (Lzss_Descomprime) |
| 0x801CBEDC | `g_imagen_paleta` | paleta de la imagen que carga Imagen_Carga |
| 0x801CC0DC | `g_poli_plano` | polígono con que el plano dibuja objetos y zonas |
| 0x801CC104 | `g_poli_ondas` | polígono de las ondas del agua |
| 0x801CC12C | `g_plantillas_bytes` | cuántos bytes ocupan los píxeles de cada plantilla |
| 0x801CC154 | `g_tiempo_x` | dónde empieza cada partícula del tiempo, en x (Particula_EmpiezaTiempo) |
| 0x801CC658 | `g_poli_energia_max_fondo` | polígono del plano que va debajo de la recogida que sube la energía máxima |
| 0x801CC670 | `g_poli_energia_max` | polígono de la recogida que sube la energía máxima |
| 0x801CC6D0 | `g_huecos_clut` | paleta de cada hueco de texturas |
| 0x801CC6E0 | `g_paletas_mezcla` | paletas con el bit de semitransparencia puesto (Paleta_CopiaSemitransparentes). Nadie las lee |
| 0x801CC6F0 | `g_velo_modo` | modo de dibujo de g_velo |
| 0x801CC6FC | `g_iconos_fichas` | fichas de cada icono |
| 0x801CC708 | `g_pill_indice` | índice de PILL.BIG |
| 0x801D4A48 | `g_modo_efectos` | modo de dibujo con la página de los efectos, que solo se prepara |
| 0x801D4A54 | `g_sprite_fondo` | sprite con el que se vuelve a poner el fondo del marcador |
| 0x801D4A68 | `g_velo` | rectángulo que cubre la pantalla para fundirla |
| 0x801D4A7C | `g_audio_trozo` | el trozo de 0x6800 bytes que se lee del CD y se sube a la SPU |
| 0x801DB27C | `g_tile_blanco` | rectángulo blanco que solo se prepara |
| 0x801DB2B8 | `g_luces_pixeles` | píxeles de los dibujos de las luces |
| 0x801DB2D8 | `g_sprite_fondo_lista` | sprite del fondo de las listas de objetos y de hechizos |
| 0x801DB2EC | `g_senales` | señales del mapa, un bit cada una |
| 0x801DB3EC | `g_plantillas_cuadros` | cuántos cuadros tiene el sprite de cada plantilla, menos uno |
| 0x801DB40C | `g_poli_letra_grande` | polígono de las letras de CRDLARGE.TIM |
| 0x801DB434 | `g_poli_carga` | polígono de las animaciones de carga, volar, soltar energía y tomar un cuerpo (Kain_DibujaCarga) |
| 0x801DB45C | `g_rastro` | las copias de Kain que quedan detrás al moverse deprisa (Kain_DibujaRastro) |
| 0x801DB5C4 | `g_rayos` | los 8 rayos del hechizo LITENING |
| 0x801DB9E4 | `g_poli_rayo` | polígono de los rayos de LITENING (Hechizo_MueveRayos) |
| 0x801DBA0C | `g_poli_letra_chica` | polígono de las letras de CRDSMALL.TIM (Creditos_DibujaLetra) |
| 0x801DBA34 | `g_efectos_spu` | dirección en la SPU de cada efecto de sonido |
| 0x801DBAE8 | `g_archivos_hora` | hora de cada partida, en cuartos de hora |
| 0x801DBAF8 | `g_luces_fichas` | fichas de los dibujos de las luces (Sprite_CargaEfectos) |
| 0x801DBEF8 | `g_archivos_estado` | de quién es cada archivo de la tarjeta (ARCHIVO_) |
| 0x801DBF08 | `g_paleta_tramo` | colores del tramo nuevo, que usa también la recogida que sube la energía máxima |
| 0x801DC108 | `g_tiles_sangre` | primitivas TILE de las gotas de sangre, 0x200 |
| 0x801DE108 | `g_sprite_mvp` | sprite de la imagen MVP.TIM (Pantalla_MuestraMVP) |
| 0x801DE11C | `g_personajes_fichas` | las fichas de todos los personajes de la sección, seguidas |
| 0x801DFDDC | `g_bloques_archivo` | archivo que ocupa cada bloque de la tarjeta, 15 ninguno |
| 0x801DFDEC | `g_poli_energia` | polígono de la recogida que da energía |
| 0x801DFE14 | `g_pantalla_24` | entorno de pantalla de 24 bits por píxel, el de las imágenes fijas |
| 0x801DFE28 | `g_poli_cartel` | polígono de los carteles de guardar y cargar (Partida_DibujaCartel) |
| 0x801DFE50 | `g_poli_ficha` | polígono de la ficha que describe lo elegido |
| 0x801E1888 | `g_poli_lista` | polígono de las entradas de la lista de partidas, y de la letra pequeña |
| 0x801E18B0 | `g_archivos_bloque` | primer bloque de cada archivo de la tarjeta |
| 0x801E18C4 | `g_recogida_revive` | el dibujo de RESTORE cuando revive a Kain (Kain_Muere) |
| 0x801E18E0 | `g_recogidas_hechas` | un bit por objeto del suelo ya recogido |
| 0x801E2278 | `g_iconos_pixeles` | píxeles de cada icono |
| 0x801E2290 | `g_spu_reparto` | tabla con la que la biblioteca reparte la memoria de la SPU (SpuInitMalloc) |
| 0x801E22BC | `g_plano_paleta` | paleta del plano (Plano_SubePaleta) |
| 0x801E230C | `g_sprite_icono` | sprite de los iconos que se animan, seguido de sus tres paletas |
| 0x801E2328 | `g_chispas` | las chispas (Efecto_PreparaChispas) |
| 0x801E2518 | `g_poli_globmiss_datos` | a lo que apunta g_poli_globmiss |
| 0x801E2548 | `g_kain_marcas` | marca de cada cuadro de Kain, 1 en los que llega el golpe (docs/SPRITES.md) |
| 0x801E2748 | `g_sprite_pieza` | sprite de las piezas del borde del inventario |
| 0x801E275C | `g_sistemas` | los cuatro sistemas de partículas de los cuerpos que se deshacen |
| 0x801F67A0 | `g_entorno_franja` | entorno de dibujo de la franja del marcador en la VRAM, de 78 x 240 |
| 0x801F67FC | `g_beguile_fichas_datos` | a lo que apunta g_beguile_fichas |
| 0x801F68AC | `g_imagen_inicio` | imagen TIM de la pantalla de inicio |
| 0x801F68C8 | `g_marcador_paginas` | páginas de textura del marcador (Marcador_CalculaPaginas) |
| 0x801F68D4 | `g_poli_carta_sombra` | polígono de la sombra de las recogidas que son una carta que gira |
| 0x801F697C | `g_bufer_medida` | zona que borran Depura_MideMemset y Depura_MideBorra para medir el tiempo |
| 0x801F698C | `g_reglas_puestas` | un bit por regla que está aplicada |
| 0x801F6A8C | `g_inv_paginas` | páginas de textura del inventario |
| 0x801F6AA0 | `g_poli_carta` | polígono de las recogidas que son una carta que gira |
| 0x801F6AC8 | `g_proyectil_sprite_datos` | a lo que apunta g_proyectil_sprite |
| 0x801F6B24 | `g_modo_tiempo` | modo de dibujo que Particula_MueveTiempo pone delante de sus partículas |
| 0x801F6B34 | `g_sprite_barra` | sprite con el que se dibujan las barras y las cifras del marcador |
| 0x801F6B48 | `g_poli_vida_max_fondo` | polígono del plano que va debajo de la recogida que sube la vida máxima |
