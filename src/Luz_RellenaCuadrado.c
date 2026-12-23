#include "variables.h"

/* 0x8001670C: rellena un cuadrado de n x n casillas desde la fila y y la
 * columna x en tres mapas de 81 bytes por fila: g_luz_azul con c, g_luz_verde
 * con b y g_luz_roja con a. Recorta el cuadrado para que no pase de 79 (si y
 * o x son negativos solo los pone a 0). */
void Luz_RellenaCuadrado(int n, int y, int x, int a, int b, int c)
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
            g_luz_azul[y + i][x + j] = c;
            g_luz_verde[y + i][x + j] = b;
            g_luz_roja[y + i][x + j] = a;
        }
    }
}
