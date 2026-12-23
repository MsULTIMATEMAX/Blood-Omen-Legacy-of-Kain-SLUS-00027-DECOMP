#include "funciones.h"

/* Pone los cuatro colores de p a c. */
#define GRIS_ENTERO(p, c) \
    (p)->r0 = c; (p)->g0 = c; (p)->b0 = c; \
    (p)->r1 = c; (p)->g1 = c; (p)->b1 = c; \
    (p)->r2 = c; (p)->g2 = c; (p)->b2 = c; \
    (p)->r3 = c; (p)->g3 = c; (p)->b3 = c

/* 0x80026088: dibuja el POLY_GT4 p mas claro (0xE6) y lo deja en gris medio
 * (0x80) por cada una de las g_rayos_hechos entradas de g_rayos que tienen el
 * mismo id que e, su bit en g_rayos_alumbran y activa; y otra vez si o->realce no
 * es 0 (lo descuenta). Si dibuja, pone g_realce_dibujado = 1. */
void Objeto_DibujaRealce(Objeto *o, POLY_GT4 *p, ElementoEscena *e)
{
    int i;

    for (i = 0; i < g_rayos_hechos; i++) {
        if (g_rayos[i].id == e->id && ((g_rayos_alumbran >> i) & 1) && g_rayos[i].activa) {
            SetShadeTex(p, 0);
            GRIS_ENTERO(p, 0xE6);
            DrawPrim(p);
            GRIS_ENTERO(p, 0x80);
            g_realce_dibujado = 1;
        }
    }
    if (o->realce != 0) {
        SetShadeTex(p, 0);
        GRIS_ENTERO(p, 0xE6);
        DrawPrim(p);
        GRIS_ENTERO(p, 0x80);
        o->realce--;
        g_realce_dibujado = 1;
    }
}
