#include "funciones.h"

/* 0x8006B6CC: hasta 5 intentos de elegir al azar una casilla (*x, *y) a
 * menos de r casillas de Kain que este libre en los mapas g_ocupacion y
 * g_mapa.tipos y dentro del borde (1..78). Devuelve 1 si la encuentra. */
int Casilla_BuscaCercaDeKain(int *x, int *y, int r)
{
    int n;

    for (n = 5; n != 0;) {
        *x = g_kain->x + Azar_Entre(-r, r);
        *y = g_kain->y + Azar_Entre(-r, r);
        n--;
        if (g_ocupacion[*x][*y] == 0 && g_mapa.tipos[*x][*y] == CASILLA_LIBRE &&
            *x > 0 && *x < 79 && *y > 0 && *y < 79) {
            return 1;
        }
    }
    return 0;
}
