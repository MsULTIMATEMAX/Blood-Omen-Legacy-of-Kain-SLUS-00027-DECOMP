#include "funciones.h"

/* 0x8002C578: devuelve 1 si el dibujo del objeto o toca el rectangulo de Kain
 * en pantalla (20 x 34 a escala g_escala); si no, 0. */
int Objeto_TocaAKain(Objeto *o)
{
    POLY_GT4 p;
    FichaCuadro *fk;
    FichaCuadro *f;
    int ox, oy, ow, oh;
    int kx, ky, kw, kh;

    fk = g_kain->fichas + g_kain->cuadro;
    f = g_personajes_sprite[o->plantilla].fichas + o->cuadro;
    Poligono_ColocaCuadroGT4(&p, o->px, o->py, f);
    if (o->dir >= DIR_ABAJO_IZQUIERDA) {
        Poligono_VolteaGT4(&p, f->x, f->ancho);
    }
    ox = MIN(p.x0, p.x1);
    if (o->dir >= DIR_ABAJO_IZQUIERDA) {
        ox += 8;
    }
    ow = ((f->ancho - 8) * g_escala) >> 12;
    oh = (f->alto * g_escala) >> 12;
    kx = g_kain->pantalla_x - (((fk->x + 10) * g_escala) >> 12);
    ky = g_kain->pantalla_y - (((fk->y + 24) * g_escala) >> 12);
    kw = (g_escala * 20) >> 12;
    kh = (g_escala * 34) >> 12;
    oy = p.y0;
    if (MIN(ox + ow, kx + kw) - MAX(ox, kx) > 0
        && MIN(oy + oh, ky + kh) - MAX(oy, ky) > 0) {
        return 1;
    }
    return 0;
}
