/* 0x8008A0F0-0x8008A11F: dos cuentas del dibujo del mapa, que empiezan a cero. No se sabe en que
 * archivo del original estaban. */
#define SOLO_DATOS
#include "funciones.h"

short g_giro_cuenta[8][2] = { { 0 } }; /* cuadros que faltan para que roten los dos tramos de colores de cada paleta */

long g_sistemas_usados[4] = { 0 }; /* 1 en los sistemas de particulas que se han dibujado en esta vuelta */
