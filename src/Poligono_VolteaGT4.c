#include "variables.h"

/* 0x8004B974: voltea de izquierda a derecha el POLY_GT4 p de un sprite: cambia
 * entre si las x de sus lados y las desplaza (1 - 2 * a - b) * g_escala / 4096
 * (a: posicion x del cuadro; b: su ancho). Baja en 1 la u del lado derecho.
 * Poligono_VolteaFT4 hace lo mismo con un POLY_FT4. */
void Poligono_VolteaGT4(POLY_GT4 *p, int a, int b)
{
    POLY_GT4 q;
    int d;
    int e;

    e = 1 - a * 2;
    d = ((e - b) * g_escala) >> 12;
    q.x0 = p->x1 + d;
    q.x2 = p->x3 + d;
    p->x1 = p->x0 + d;
    p->x3 = p->x2 + d;
    p->x0 = q.x0;
    p->x2 = q.x2;
    p->u1--;
    p->u3--;
}
