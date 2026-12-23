#include "funciones.h"

/* 0x8002C76C: devuelve 1 si el sprite del objeto o (cuadro de las fichas del bloque
 * g_personajes_sprite[plantilla], colocado con Poligono_ColocaCuadroGT4) se solapa con el de Kain
 * (cuadro "cuadro" de sus fichas, en su POLY_GT4). Los anchos se cuentan con 8 pixeles menos,
 * escalados por g_escala (>> 12); si mira a la izquierda (dir del objeto o de Kain) el borde
 * izquierdo se mueve 8 pixeles. */
int Objeto_TocaCuadroKain(Objeto *o)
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
    oy = p.y0;
    kx = MIN(g_kain->prim.x0, g_kain->prim.x1);
    if (g_kain->dir >= DIR_ABAJO_IZQUIERDA) {
        kx += 8;
    }
    kw = ((fk->ancho - 8) * g_escala) >> 12;
    kh = (fk->alto * g_escala) >> 12;
    ky = g_kain->prim.y0;
    if (MIN(ox + ow, kx + kw) - MAX(ox, kx) > 0
        && MIN(oy + oh, ky + kh) - MAX(oy, ky) > 0) {
        return 1;
    }
    return 0;
}
