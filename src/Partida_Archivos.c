/* 0x8008A13C-0x8008A17B: como se llama en la tarjeta de memoria el archivo de la partida, que son solo
 * datos. No se sabe en que archivo del original estaban. */
#include "funciones.h"

/* Las dos ranuras de la tarjeta (bu00: y bu10:), el codigo del juego, LOK y cinco espacios, donde
 * Partida_EligeNombre pone letras al azar */
char g_partida_nombre1[32] = "bu00:BASLUS-00027LOK     ";
char g_partida_nombre2[32] = "bu10:BASLUS-00027LOK     ";
