/* 0x80089458-0x80089470: las reglas de las batallas del mapa 44, que son solo datos. No se sabe en
 * que archivo del original estaban. */
#define SOLO_DATOS
#include "funciones.h"

/* Una fila por g_batalla_modo, con los del bando 0 y los del bando 1 */
short g_batalla_refuerzos[4][2] = {
    { 1000, 400 },
    { 2000, 1000 },
    { 0, 10000 },
    { 0, 0 } /* no se usa: solo hay tres modos */
};

/* Numeros de sprite (CHAR00nn): los soldados de Nemesis, y el 46, que es William. Los demas son del
 * bando 0 (Batalla_EsDelBando1) */
unsigned char g_bando1_tipos[8] = { 28, 43, 45, 46, 54, 55, 56, 57 }; /* tipos de personaje que son del bando 1 */
