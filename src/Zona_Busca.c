#include "funciones.h"

/* 0x8004C9E8: busca en g_mapa.zonas la primera entrada que cubre la casilla de (x, y) (pixeles /
 * 32) en su rectangulo (fila, col, alto, ancho; solo con paso = 1 y sin ZONA_ABIERTA) o que tiene
 * empuja. Devuelve su numero + 1, 0 si no hay, -2 si a Kain le falta nivel (Kain->nivel menor que
 * el suyo) y -1 si Zona_Empuja(e, a) no es 0. Con b distinto de 0 o ZONA_ABIERTA no mira el nivel. */
int Zona_Busca(int x, int y, int a, int b)
{
    int i;
    Zona *e;
    int f;
    int c;

    e = g_mapa.zonas;
    i = 0;
    x >>= 5;
    y >>= 5;
    for (; i < 255; i++, e++) {
        if (e->x == 0) {
            return 0;
        }
        f = e->fila;
        c = e->col;
        if ((e->estado != ZONA_ABIERTA && e->paso == 1 && x - f >= 0 && x - f < e->alto &&
             y - c >= 0 && y - c < e->ancho) || e->empuja != 0) {
            if (e->nivel != 0xFF && b == 0 && e->estado != ZONA_ABIERTA) {
                if (g_kain->nivel < e->nivel) {
                    return -2;
                }
                if (Zona_Empuja(e, a) != 0) {
                    return -1;
                }
            }
            return i + 1;
        }
    }
    return 0;
}
