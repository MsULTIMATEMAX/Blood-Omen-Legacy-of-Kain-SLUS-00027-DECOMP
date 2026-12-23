# Qué guarda la partida

La partida ocupa un bloque de la tarjeta de memoria (0x2000 bytes) y la prepara
`Partida_Copia` (`src/Partida_Menus.c`): con 0 copia las variables al bloque
`g_partida` y con 1 las recupera. La lista está en la macro `PARTIDA` de ese
archivo, que sirve para los dos sentidos; esta tabla sale de ella.

## Cabecera (0x000-0x0FF)

Es la que muestra el menú de la consola: `CabeceraTarjeta`, en `include/variables.h`.
El título está en Shift-JIS y es «Legacy of Kain: 000 Days 00 Hrs»:

- Los días (`g_dias`) son las letras 16 a 18.
- La hora son las letras 25 y 26. `g_hora` cuenta cuartos de hora desde el
  mediodía (0 es las 12 y 48 las 0), y en el título solo caben las horas. Al
  cargar, los días y la hora se leen del título: los cuartos se pierden.

## Variables (0x100-0xB41)

La posición es desde el principio del bloque.

| Posición | Bytes | Variable | Qué es |
|---|---|---|---|
| 0x100 | 1 | `g_partida_version` | Versión de la partida: 39. Con otra, el juego se queda mostrando `AVISO_FALLO` |
| 0x101 | 256 | `g_reglas_puestas` | Un bit por regla que está aplicada |
| 0x201 | 256 | `g_senales` | Señales del mapa, un bit cada una |
| 0x301 | 768 | `g_objetos_quitados` | Bits de los objetos que ya no están: uno por objeto (su campo `bit`) |
| 0x601 | 256 | `g_recogidas_hechas` | Un bit por objeto del suelo ya recogido |
| 0x701 | 256 | `g_zonas_abiertas` | Un bit por zona que ya se ha abierto |
| 0x801 | 128 | `g_casillas_hechas` | Un bit por casilla especial (`ESPECIAL_VOZ` o `ESPECIAL_IMAGEN`) que ya ha hablado |
| 0x881 | 2 | `g_ajustes` | Los dos volúmenes de las opciones (`VOLUMEN_`) |
| 0x883 | 8 | `g_avisos_dichos` | Un bit por aviso que ya se ha dicho |
| 0x88B | 184 | `g_kain_datos` | Todos los datos de Kain (`Kain` en `include/variables.h`) |
| 0x943 | 8 × 4 | `g_camara_antes_x` a `g_camara_py` | La cámara en la vuelta anterior y en esta: su esquina en píxeles, con decimales y sin ellos |
| 0x963 | 1 | `g_vista_x` | Primera columna de casillas de la vista |
| 0x964 | 1 | `g_vista_y` | Primera fila de casillas de la vista |
| 0x965 | 4 | `g_vista_px` | Lo que se resta a una x del mapa para dibujar |
| 0x969 | 4 | `g_vista_py` | Lo que se resta a una y del mapa para dibujar |
| 0x96D | 4 | `g_num_mapa` | Número del mapa actual |
| 0x971 | 4 | `g_seccion` | Sección actual del mapa, en una cuadrícula de 10 de ancho |
| 0x975 | 4 | `g_fuera_seccion` | Última sección del mapa 1 en la que estuvo Kain, para enseñarlo en el plano desde los otros mapas |
| 0x979 | 1 | `g_barra_energia_max` | Tramos que debe tener la barra de energía |
| 0x97A | 2 | `g_barra_vida` | Altura que debe tener la barra de vida |
| 0x97C | 2 | `g_barra_energia` | Altura que debe tener la barra de energía |
| 0x97E | 1 | `g_barra_vida_max` | Altura que debe tener el tope de la barra de vida |
| 0x97F | 1 | `g_barra_vida_max_mayor` | La barra de vida máxima más larga que se ha dibujado |
| 0x980 | 1 | `g_barra_vida_tope` | Hasta dónde puede llegar la barra de vida |
| 0x981 | 45 | `g_inventario` | Lo que tiene Kain, 19 objetos, 10 armas y armaduras, 13 hechizos y cuántos hay de cada clase |
| 0x9AE | 15 | `g_rapidas` | Las tres listas rápidas, de cinco sitios, hechizos, objetos y formas |
| 0x9BD | 1 | `g_hechizo` | Hechizo u objeto elegido (`HECHIZO_`) |
| 0x9BE | 3 | `g_rapidas_hay` | 1 en las listas rápidas que no están vacías |
| 0x9C1 | 1 | `g_tiempo` | El tiempo que hace (`TIEMPO_`) |
| 0x9C2 | 1 | `D_800A7E73` | No se sabe: nadie más la usa |
| 0x9C3 | 1 | `g_tormenta_dura` | Cuartos de hora que le quedan a la tormenta (`Reloj_Avanza`) |
| 0x9C4 | 1 | `g_tormenta` | 1 si hay tormenta |
| 0x9C5 | 1 | `g_tormenta_cuenta` | Lo que le queda a la tormenta |
| 0x9C6 | 1 | `g_tiempo_cantidad` | Cuánto llueve o nieva, de 40 a 100. `Particula_EmpiezaTiempo` lo cambia enseguida por otro número al azar |
| 0x9C7 | 1 | `g_tormenta_luz` | Luz de la tormenta |
| 0x9C8 | 100 | `g_secciones_vistas` | Secciones que Kain conoce en el plano |
| 0xA2C | 9 | `g_destinos_vistos` | 1 en los destinos del vuelo que ya se pueden elegir |
| 0xA35 | 25 | `g_balizas_estado` | Estado de cada baliza de murciélago, 0 si no hay |
| 0xA4E | 25 | `g_balizas_x` | Casilla de las balizas de murciélago (BAD ASS MINOR BAT ERROR) |
| 0xA67 | 25 | `g_balizas_y` | Casilla de las balizas de murciélago |
| 0xA80 | 2 | `g_vueltas` | Vueltas del juego, de 0 a 3600 |
| 0xA82 | 4 × 4 | `g_boton_ataque` a `g_boton_formas` | Botones elegidos en las opciones (al cargar se copian a `g_botones_elegidos`) |
| 0xA92 | 4 | `g_voces_sin_oir` | Un bit por voz que aún no se ha dicho |
| 0xA96 | 1 | `g_dejoule_voz` | 1 si queda por decir la frase de la lucha contra DeJoule y Bane |
| 0xA97 | 4 | `g_voces_sin_oir3` | Un bit por voz que aún no se ha dicho, las de los mapas 20, 24 y 63 |
| 0xA9B | 4 | `g_videos_sin_ver` | Un bit por vídeo que aún no se ha visto |
| 0xA9F | 4 | `g_piezas_faltan` | Un bit por cada objeto que falta por dejar en los Pilares (`Kain_DejaPiezas`) |
| 0xAA3 | 35 | `g_hechizo_cargas` | Cargas que quedan de cada objeto que se usa |
| 0xAC6 | 1 | `g_veneno` | Lo que le queda al veneno, quita 10 de vida cada 240 vueltas. -1 mientras se va |
| 0xAC7 | 2 | `g_barra_veneno` | Alto del veneno que se ve en la barra de vida, -1 para borrarlo |
| 0xAC9 | 1 | `g_veneno_baja` | 1 mientras el veneno baja de la barra de vida (`Kain_BajaVeneno`) |
| 0xACA | 4 | `g_voces_sin_oir2` | Un bit por voz que aún no se ha dicho, las del mapa 5 y otras |
| 0xACE | 1 | `g_fuera_x` | Última casilla de Kain en el mapa 1, en x |
| 0xACF | 1 | `g_fuera_y` | Y en y |
| 0xAD0 | 1 | `g_hechizo_gasta` | De qué lista rápida salió el hechizo elegido (`RAPIDA_`): si gasta energía o cargas |
| 0xAD1 | 3 | `g_rapidas_elegida` | El sitio elegido de cada lista rápida |
| 0xAD4 | 4 | `g_volumen_musica` | Volumen de la música |
| 0xAD8 | 4 | `g_volumen_voz` | Volumen de las voces y de los efectos |
| 0xADC | 1 | `g_elige_baliza` | Si no es 0, el plano deja elegir una baliza |
| 0xADD | 1 | `g_elige_destino` | Si no es 0, el plano deja elegir adónde volar |
| 0xADE | 1 | `g_beguile_hay` | 1 si Kain tiene BEGUILE, que ocupa el sitio del disfraz |
| 0xADF | 1 | `g_beguile` | 1 mientras dura BEGUILE, los enemigos no persiguen a Kain |
| 0xAE0 | 1 | `g_forma_antes` | Forma de Kain antes de cambiar (`FORMA_`) |
| 0xAE1 | 1 | `g_armadura_antes` | Armadura de Kain antes de cambiar de forma (`ARMADURA_`) |
| 0xAE2 | 1 | `g_objetivo` | Destino que marca la historia (`DESTINO_`, `Plano_PoneObjetivo`) |
| 0xAE3 | 1 | `g_tramo_dia` | El tramo del día (`TRAMO_`) |
| 0xAE4 | 28 | `g_resultados` | Los siete valores de la pantalla de resultados (`RESULTADO_`) |
| 0xB00 | 1 | `g_num_balizas` | Cuántas balizas de murciélago ha abierto Kain |
| 0xB01 | 1 | `g_baliza` | La baliza elegida en el plano |
| 0xB02 | 25 | `g_balizas_seccion` | Sección de cada baliza de murciélago |
| 0xB1B | 1 | `g_formas_gastan` | Las formas que gastan energía, un bit cada una (`GASTA_`) |
| 0xB1C | 2 | `g_light` | Lo que le queda al hechizo LIGHT |
| 0xB1E | 3 | `g_lista_cursor` | Sitio del cursor en cada lista del inventario |
| 0xB21 | 3 | `g_lista_elegido` | Lo elegido en cada lista |
| 0xB24 | 3 | `g_lista_primera` | Primera entrada que se ve de cada lista |
| 0xB27 | 1 | `g_piezas` | Cuántas de las nueve piezas se dibujan junto a Kain en el inventario |
| 0xB28 | 1 | `g_puede_volar` | 0 desde que Kain llega al mapa 44, y ya no puede elegir el murciélago |
| 0xB29 | 4 | `g_dia_luna` | Cuenta los mediodías, da la fase de la luna |
| 0xB2D | 1 | `g_luna` | Fase de la luna, de 0 a 7 (`LUNA_LLENA`) |
| 0xB2E | 16 | `g_botones_dibujo` | Dibujo del botón puesto a cada acción, fila de la imagen (`Opciones_DibujaBotones`) |
| 0xB3E | 4 | `g_partida_suma` | Suma de control de las variables, desde 0x100 (`Partida_CalculaSuma`) |

La función no usa lo que va detrás (0xB42-0x1FFF). La cabecera no entra en la suma
de control.

## Al cargar

1. Se reinicia todo el juego (`Juego_PoneValoresIniciales`).
2. Se leen los días y la hora del título.
3. Se comprueba la versión. Si no es la 39, el juego se queda en `AVISO_FALLO`, sin
   salida.
4. Se recuperan las variables. La suma de control la compara quien llama a
   `Partida_Copia`.
5. Se vuelven a poner los punteros de Kain (sus fichas y sus píxeles) y los
   botones.
