#include "variables.h"

/* 0x800161F4: pone en los cuatro vertices del poligono p la luz de la casilla
 * (x, y) y sus vecinas: rojo de g_luz_roja, verde de g_luz_verde y azul de
 * g_luz_azul (de 0 a 31, por 8). */
void Luz_PoneEnPoligono(POLY_GT4 *p, int x, int y)
{
    unsigned char r, g, b;

    b = g_luz_azul[x][y];
    r = g_luz_roja[x][y];
    g = g_luz_verde[x][y];
    p->r0 = r << 3;
    p->g0 = g << 3;
    p->b0 = b << 3;
    b = g_luz_azul[x + 1][y];
    r = g_luz_roja[x + 1][y];
    g = g_luz_verde[x + 1][y];
    p->r1 = r << 3;
    p->g1 = g << 3;
    p->b1 = b << 3;
    b = g_luz_azul[x][y + 1];
    r = g_luz_roja[x][y + 1];
    g = g_luz_verde[x][y + 1];
    p->r2 = r << 3;
    p->g2 = g << 3;
    p->b2 = b << 3;
    b = g_luz_azul[x + 1][y + 1];
    r = g_luz_roja[x + 1][y + 1];
    g = g_luz_verde[x + 1][y + 1];
    p->r3 = r << 3;
    p->g3 = g << 3;
    p->b3 = b << 3;
}
