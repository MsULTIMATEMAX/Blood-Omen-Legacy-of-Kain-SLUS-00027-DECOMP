#include "variables.h"

/* 0x8004AFE0: da a POLY_FT4 el tamano w x h: las coordenadas de textura van de 0 a w y
 * h, y las esquinas de la pantalla se separan w y h escalados por g_escala
 * (coma fija, 4096 = 1) desde (x0, y0). */
void Poligono_DaTamanoFT4(POLY_FT4 *p, int w, int h)
{
    int sw, sh;

    sw = w * g_escala >> 12;
    sh = h * g_escala >> 12;
    p->u1 = w;
    p->v2 = h;
    p->y1 = p->y0;
    p->u3 = w;
    p->v3 = h;
    p->x2 = p->x0;
    p->x1 = p->x0 + sw;
    p->x3 = p->x0 + sw;
    p->y2 = p->y0 + sh;
    p->y3 = p->y0 + sh;
}
