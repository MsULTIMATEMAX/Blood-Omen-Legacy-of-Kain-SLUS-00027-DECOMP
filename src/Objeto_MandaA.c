#include "funciones.h"

/* 0x8006AE68: prepara el objeto o para ir hacia el pixel (x, y) en la direccion d: ATAQUE_CERCA,
 * MODO_ANDA, OBJETO_ANDA, y dir_anim segun la direccion (tabla local {0, 1, 2, 3, 4, 3, 2, 1}, en
 * 0x800A80FC de la .sdata). */
void Objeto_MandaA(Objeto *o, int x, int y, unsigned char d)
{
    unsigned char t[8] = { 0, 1, 2, 3, 4, 3, 2, 1 };

    o->ataque = ATAQUE_CERCA;
    o->dir = d;
    o->modo = MODO_ANDA;
    o->estado = OBJETO_ANDA;
    o->anim = ANIM_ANDA;
    o->paso = 0;
    o->destino_x = x;
    o->destino_y = y;
    o->dir_anim = t[d];
}
