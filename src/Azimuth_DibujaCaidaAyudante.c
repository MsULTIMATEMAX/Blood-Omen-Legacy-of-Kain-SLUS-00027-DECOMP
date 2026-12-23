#include "funciones.h"

/* 0x8006A1F4: dibuja a un ayudante de Azimuth que cae (o, con su POLY_GT4 p) con
 * Poligono_DibujaGrisGT4 y un valor que sigue los n cuadros de su animacion: en la primera mitad
 * sube con 0x7F / (n / 2) por cuadro, y en la segunda baja con 0xFF / (n - 1 - n / 2) usando la
 * pagina g_paginas_4bits[1] (paleta 0xF0 + plantilla, x 0x100); en el ultimo cuadro llama a
 * Objeto_Desaparece(o, 1). Al final deja la pagina g_paginas_4bits[0] y la paleta 0xF0 + plantilla.
 */
void Azimuth_DibujaCaidaAyudante(Objeto *o, POLY_GT4 *p)
{
    int n;
    int h;
    int last;
    int r;
    int c;
    unsigned char v;
    int t;

    n = g_animaciones[17][g_tipos_animaciones[o->tipo][ANIM_CAE]];
    c = o->paso;
    h = n >> 1;
    last = n - 1;
    r = last - h;
    if (c < h + 1) {
        v = 0xFF - h * (0x7F / h) + c * (0x7F / h);
    } else {
        t = c - 1;
        v = (r - (t - h)) * (0xFF / r);
        p->tpage = g_paginas_4bits[1];
        p->clut = getClut(0x100, o->plantilla + 0xF0);
        if (o->paso == last) {
            Objeto_Desaparece(o, 1);
        }
    }
    Poligono_DibujaGrisGT4(p, v);
    p->tpage = g_paginas_4bits[0];
    p->clut = (o->plantilla + 0xF0) << 6;
}
