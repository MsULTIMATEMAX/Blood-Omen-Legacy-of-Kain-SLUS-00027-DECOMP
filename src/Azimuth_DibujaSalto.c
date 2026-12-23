#include "funciones.h"

/* 0x80069F30: dibuja a Azimuth (o, con su POLY_GT4 p) mientras salta al otro lado de la sala, con
 * Poligono_DibujaGrisGT4 segun el cuadro paso: hasta 13, valor 9 * paso + 0x8A; desde 14, pagina
 * g_paginas_4bits[1], paleta 0xF0 + plantilla (x = 0x100) y valor 0xFD - 11 * (paso - 14); en el
 * cuadro 37 la lleva a la casilla (0x12, 0x25 o 0xC segun su y) si esta libre y borra anim y
 * desvanece. Deja la pagina g_paginas_4bits[0]. */
void Azimuth_DibujaSalto(Objeto *o, POLY_GT4 *p)
{
    unsigned char f;
    unsigned char v;
    unsigned char c;

    o->desvanece = 1;
    f = o->paso;
    if (f < 14) {
        v = f * 9 + 0x8A;
    } else {
        p->tpage = g_paginas_4bits[1];
        v = 0xFD - (f - 14) * 11;
        p->clut = getClut(0x100, o->plantilla + 0xF0);
        if (o->paso == 0x25) {
            c = 0xC;
            if ((o->py >> 21) < 20) {
                c = 0x25;
            }
            if (g_ocupacion[0x12][c] == 0) {
                Objeto_PoneEnCasilla(o, 0x12, c);
            }
            o->anim = ANIM_ANDA;
            o->desvanece = 0;
        }
    }
    Poligono_DibujaGrisGT4(p, v);
    p->tpage = g_paginas_4bits[0];
    p->clut = (o->plantilla + 0xF0) << 6;
}
