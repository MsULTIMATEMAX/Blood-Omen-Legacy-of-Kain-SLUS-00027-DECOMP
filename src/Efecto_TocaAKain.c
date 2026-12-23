#include "funciones.h"

/* 0x8002C960: devuelve 1 si en pantalla el dibujo del efecto e se cruza con el
 * de Kain (rectangulos de sus cuadros) y 0 si no. Como Efecto_TocaObjeto, que hace
 * lo mismo con otra pareja. */
int Efecto_TocaAKain(Efecto *e)
{
    POLY_GT4 a;
    FichaCuadro *fa;
    FichaCuadro *fk;
    int ax, ay, aw, ah, kx, ky, kw, kh;

    fk = g_kain->fichas + g_kain->cuadro;
    fa = e->fichas + e->cuadro;
    Poligono_ColocaCuadroGT4(&a, e->px, e->py, fa);
    if (e->dir >= DIR_ABAJO_IZQUIERDA) {
        Poligono_VolteaGT4(&a, fa->x, fa->ancho);
    }
    ax = MIN(a.x0, a.x1);
    ay = a.y0;
    aw = fa->ancho;
    ah = fa->alto;
    kx = MIN(g_kain->prim.x0, g_kain->prim.x1);
    ky = g_kain->prim.y0;
    kw = fk->ancho;
    kh = fk->alto;
    if (MIN(ax + aw, kx + kw) - MAX(ax, kx) > 0
        && MIN(ay + ah, ky + kh) - MAX(ay, ky) > 0) {
        return 1;
    }
    return 0;
}
