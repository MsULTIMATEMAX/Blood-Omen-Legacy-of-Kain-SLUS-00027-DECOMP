/* 0x8008A8C4-0x8008A932: el dano de Kain, que son solo datos. No se sabe en que archivo del original
 * estaba. */
#include "funciones.h"

/* Una fila por FORMA_ y una columna por golpe de la serie (Kain.golpe; Kain_GolpeaObjeto) */
short g_formas_dano[11][5] = {
    { 2, 2, 2, 4, 0 },  /* ESPADA */
    { 1, 0, 0, 0, 0 },  /* MAZA */
    { 2, 2, 2, 2, 2 },  /* HACHA; el giro es el golpe 5 y lee el primero de la fila siguiente, 8 */
    { 8, 8, 8, 16, 0 }, /* ESPADA_FUEGO */
    { 0, 5, 0, 0, 0 },  /* ESPADA_ALMAS */
    { 5, 5, 0, 0, 0 },  /* LOBO */
    { 0, 5, 0, 0, 0 },  /* NIEBLA */
    { 0, 5, 0, 0, 0 },  /* MURCIELAGO */
    { 0, 5, 0, 0, 0 },  /* DISFRAZ */
    { 1, 1, 1, 1, 1 },  /* PROLOGO */
    { 0, 5, 0, 0, 0 }   /* POSEIDO */
};
