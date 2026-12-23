/* 0x8008A120-0x8008A13C: los dos disparos de Malek, que son solo datos. No se sabe en que archivo del
 * original estaban. */
#include "funciones.h"

/* Malek_DisparaAbanico elige uno al azar */
Disparo g_proyectiles_datos[2] = {
    /* velocidad, acel_x, acel_y, duracion, busca, persigue, unkA, dano, unkC */
    { 1500, 5, 5, 300, 10, 0, 0x40, 10, 0 }, /* tres a la vez, en abanico */
    { 200, 5, 5, 300, 15, 1, 0x40, 20, 0 }   /* uno solo, mas lento, que persigue */
};
