#include "funciones.h"

/* 0x8002BA00: busca en las 7 x 7 casillas alrededor de Kain (mapa g_ocupacion) el objeto mas
 * cercano (distancia |dx| + |dy|; 0 y NUMERO_KAIN no cuentan) cuyo valor de Casilla_DaDireccion
 * (indice de direccion desde Kain), restado de la de Kain (dir), no quede entre 2 y 6. Devuelve su
 * valor en el mapa, 0 si no hay. */
int Kain_BuscaCercano(void)
{
    int best;
    int id;
    unsigned char dir;
    int x0;
    int y0;
    int i;
    int j;
    int x;
    int v;
    int d;
    int t;

    best = 200000;
    id = 0;
    dir = g_kain->dir;
    x0 = g_kain->x - 3;
    y0 = g_kain->y - 3;
    for (j = 0; j < 7; j++) {
        for (i = 0; i < 7; i++) {
            x = x0 + i;
            if (x >= 0 && x < 80 && y0 + j >= 0 && y0 + j < 80) {
                v = g_ocupacion[x][y0 + j];
                if (v != 0 && v != NUMERO_KAIN) {
                    d = abs(g_kain->x - x) + abs(g_kain->y - (y0 + j));
                    t = dir - Casilla_DaDireccion(x, y0 + j, g_kain->x, g_kain->y);
                    if (d < best && (t < 2 || t > 6)) {
                        best = d;
                        id = v;
                    }
                }
            }
        }
    }
    return id;
}
