#include "variables.h"

/* 0x8004AB98: gira el POLY_FT4 p del efecto e hacia donde va. El objetivo es el objeto
 * g_mapa.objetos[objetivo - 1], Kain (objetivo = NUMERO_KAIN) o, sin objetivo (0), su velocidad
 * (vel_x, vel_y). Con el angulo (catan) pone la direccion de 0 a 7 en e->dir y gira las cuatro
 * esquinas (rcos, rsin) alrededor del centro del borde de arriba. */
void Efecto_GiraHaciaObjetivo(POLY_FT4 *p, Efecto *e)
{
    int dx;
    int dy;
    int ang;
    int cx;
    int cy;
    int w;
    int h;
    int c;
    int s;
    int wc;
    int ws;
    int hs;
    int hc;
    int k;
    int t;
    int tan;
    int medio;

    cy = p->y0;
    k = e->objetivo;
    if (k != 0) {
        if (k != NUMERO_KAIN) {
            k--;
            dx = (g_mapa.objetos[k].px - e->px) >> 16;
            dy = (g_mapa.objetos[k].py - e->py) >> 16;
        } else {
            dx = (g_kain->px - e->px) >> 16;
            dy = (g_kain->py - e->py) >> 16;
        }
    } else {
        dx = e->vel_x;
        dy = e->vel_y;
    }
    if (dx > 0) {
        ang = catan((dy << 12) / dx) + 0x400;
        if (dy > 0) {
            e->dir = DIR_ABAJO_DERECHA;
        } else if (dy < 0) {
            e->dir = DIR_ARRIBA_DERECHA;
        } else {
            e->dir = DIR_DERECHA;
        }
    } else {
        if (dx != 0) {
            tan = (dy << 12) / dx;
            if (dy > 0) {
                e->dir = DIR_ABAJO_IZQUIERDA;
            } else if (dy < 0) {
                e->dir = DIR_ARRIBA_IZQUIERDA;
            } else {
                e->dir = DIR_IZQUIERDA;
            }
        } else if (dy < 0) {
            tan = 0x3E8000;
            e->dir = DIR_ARRIBA;
        } else {
            tan = -0x3E8000;
            e->dir = DIR_ABAJO;
        }
        ang = catan(tan) + 0xC00;
    }
    medio = (p->x1 - p->x0) >> 1;
    h = p->y2 - p->y1;
    cx = p->x0 + medio;
    w = p->x0 - cx;
    c = rcos(ang);
    s = rsin(ang);
    wc = w * c;
    ws = w * s;
    hs = h * s;
    hc = h * c;
    t = wc >> 12;
    p->x0 = t + cx;
    p->x1 = cx - t;
    t = ws >> 12;
    p->y0 = t + cy;
    p->y1 = cy - t;
    t = (wc - hs) >> 12;
    p->x2 = t + cx;
    t = (ws + hc) >> 12;
    p->y2 = t + cy;
    t = (-w * c - hs) >> 12;
    p->x3 = t + cx;
    t = (-w * s + hc) >> 12;
    p->y3 = t + cy;
}
