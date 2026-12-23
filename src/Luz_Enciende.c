#include "funciones.h"

/* 0x8002C060: pone LUZ_ENCENDIDA en la entrada n de g_mapa.luces, llama a Sonido_TocaLlama y pone
 * espera = 0x1E en las entradas apagadas (estado 0) que estan junto a ella (x menos de 2, y menos
 * de 2 por encima). */
void Luz_Enciende(int n)
{
    Luz *e;
    Luz *t;
    int i;

    t = g_mapa.luces;
    e = &t[n];
    i = 0;
    e->estado |= LUZ_ENCENDIDA;
    Sonido_TocaLlama();
    for (; i < 64; i++, t++) {
        if (t->estado == 0 && abs(t->x - e->x) < 2 && t->y - e->y < 2) {
            t->espera = 0x1E;
        }
    }
}
