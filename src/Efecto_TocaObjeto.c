#include "funciones.h"

/* 0x8002CAB4: 1 si el sprite del objeto o (cuadro de las fichas de
 * g_personajes_sprite[plantilla]) y el del efecto e (cuadro de sus fichas) se
 * tocan: coloca los dos POLY_GT4 con Poligono_ColocaCuadroGT4 (volteados con Poligono_VolteaGT4 si
 * miran a la izquierda) y compara los rectangulos. */
int Efecto_TocaObjeto(Objeto *o, Efecto *e)
{
    POLY_GT4 a;
    POLY_GT4 b;
    FichaCuadro *fa;
    FichaCuadro *fb;
    int ax;
    int ay;
    int aw;
    int ah;
    int bx;
    int by;
    int bw;
    int bh;

    fa = g_personajes_sprite[o->plantilla].fichas + o->cuadro;
    fb = e->fichas + e->cuadro;
    Poligono_ColocaCuadroGT4(&a, o->px, o->py, fa);
    if (o->dir >= DIR_ABAJO_IZQUIERDA) {
        Poligono_VolteaGT4(&a, fa->x, fa->ancho);
    }
    Poligono_ColocaCuadroGT4(&b, e->px, e->py, fb);
    if (e->dir >= DIR_ABAJO_IZQUIERDA) {
        Poligono_VolteaGT4(&b, fb->x, fb->ancho);
    }
    ax = MIN(a.x0, a.x1);
    ay = a.y0;
    aw = fa->ancho;
    ah = fa->alto;
    bx = MIN(b.x0, b.x1);
    by = b.y0;
    bw = fb->ancho;
    bh = fb->alto;
    if (MIN(ax + aw, bx + bw) - MAX(ax, bx) > 0
        && MIN(ay + ah, by + bh) - MAX(ay, by) > 0) {
        return 1;
    }
    return 0;
}
