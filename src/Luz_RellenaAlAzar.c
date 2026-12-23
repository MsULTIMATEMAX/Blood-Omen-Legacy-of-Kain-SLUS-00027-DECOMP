#include "funciones.h"

/* 0x800165B0: como Luz_RellenaCuadrado pero cada casilla del cuadrado solo se
 * rellena al azar (cuando Azar_DeTabla da 0x5B o mas, unas dos de cada tres
 * veces). */
void Luz_RellenaAlAzar(int n, int y, int x, int a, int b, int c)
{
    int rows;
    int cols;
    int i;
    int j;

    rows = n;
    cols = n;
    if (y < 0) {
        y = 0;
    } else if (y + rows >= 80) {
        rows = 79 - y;
    }
    if (x < 0) {
        x = 0;
    } else if (x + cols >= 80) {
        cols = 79 - x;
    }
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (Azar_DeTabla() >= 0x5B) {
                g_luz_azul[y + i][x + j] = c;
                g_luz_verde[y + i][x + j] = b;
                g_luz_roja[y + i][x + j] = a;
            }
        }
    }
}
