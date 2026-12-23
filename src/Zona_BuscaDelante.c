#include "funciones.h"

/* 0x8004D630: busca en g_mapa.zonas (hasta la entrada con x a 0) la primera con paso cuyo
 * rectangulo contiene la casilla que Kain tiene delante (16 pixeles hacia donde mira). Devuelve
 * valor[estado] + 1 de esa entrada (antes llama a Zona_Activa si tiene delante y no esta en
 * ZONA_ABIERTA), o 0 si no hay ninguna. */
int Zona_BuscaDelante(void)
{
    Zona *e;
    int i;
    int d;
    int tx;
    int ty;
    int t;
    int v;
    int f;
    int c;

    d = g_kain->dir;
    tx = g_kain->px >> 16;
    ty = g_kain->py >> 16;
    tx += g_paso_x[d] * 16;
    ty += g_paso_y[d] * 16;
    for (e = g_mapa.zonas, i = 0; i < 255; i++, e++) {
        if (e->x == 0) {
            return 0;
        }
        t = e->estado;
        f = e->fila;
        v = e->valor[t];
        c = e->col;
        if (e->paso != 0 && abs(f - (tx >> 5)) < e->alto && abs(c - (ty >> 5)) < e->ancho) {
            if (e->delante != 0 && t != ZONA_ABIERTA) {
                Zona_Activa(e);
            }
            return v + 1;
        }
    }
    return 0;
}
