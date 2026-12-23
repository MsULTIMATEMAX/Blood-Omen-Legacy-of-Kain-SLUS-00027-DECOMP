#include "funciones.h"

/* 0x8002B6FC: mira la casilla que Kain tiene delante. Si tiene una ESPECIAL_REGLA cuya regla lleva
 * ACTIVA_DELANTE, la aplica con Regla_Aplica. */
void Kain_ActivaDelante(void)
{
    int x;
    int y;
    int n;
    CasillaEspecial *e;
    Regla *c;

    x = g_kain->x + g_paso_x[g_kain->dir];
    y = g_kain->y + g_paso_y[g_kain->dir];
    n = g_mapa.especial[x][y];
    if (n != 0xFF) {
        e = &g_mapa.especiales[n];
        if (e->tipo == ESPECIAL_REGLA) {
            c = &g_mapa.reglas[e->regla];
            if (c->flags & ACTIVA_DELANTE) {
                Regla_Aplica(e, c);
            }
        }
    }
}
