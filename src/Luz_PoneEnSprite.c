#include "funciones.h"

/* 0x800162EC: da a las 4 esquinas del POLY_GT4 p el color de luz de las casillas (x, y), (x + 1,
 * y), (x, y + 1) y (x + 1, y + 1) de los tres mapas (por 8) y pone g_armadura_espectral = 0. Con
 * ARMADURA_ESPECTRAL, sin FORMA_POSEIDO y energia distinto de 0 usa en las 4 un gris que depende de
 * g_armadura_brillo, pone g_armadura_espectral = 1 y llama a Luz_Ilumina en la casilla de Kain. */
void Luz_PoneEnSprite(POLY_GT4 *p, int x, int y)
{
    unsigned char r[4];
    unsigned char g[4];
    unsigned char b[4];
    unsigned char c;
    int v;
    int i;
    int cr;
    int cg;
    int cb;

    if (g_kain->armadura != ARMADURA_ESPECTRAL || g_kain->forma == FORMA_POSEIDO || g_kain->energia == 0) {
        cb = g_luz_azul[x][y];
        cr = g_luz_roja[x][y];
        cg = g_luz_verde[x][y];
        p->r0 = cr << 3;
        p->g0 = cg << 3;
        p->b0 = cb << 3;
        cb = g_luz_azul[x + 1][y];
        cr = g_luz_roja[x + 1][y];
        cg = g_luz_verde[x + 1][y];
        p->r1 = cr << 3;
        p->g1 = cg << 3;
        p->b1 = cb << 3;
        cb = g_luz_azul[x][y + 1];
        cr = g_luz_roja[x][y + 1];
        cg = g_luz_verde[x][y + 1];
        p->r2 = cr << 3;
        p->g2 = cg << 3;
        p->b2 = cb << 3;
        cb = g_luz_azul[x + 1][y + 1];
        cr = g_luz_roja[x + 1][y + 1];
        cg = g_luz_verde[x + 1][y + 1];
        p->r3 = cr << 3;
        p->g3 = cg << 3;
        p->b3 = cb << 3;
        g_armadura_espectral = 0;
    } else {
        if (g_armadura_brillo >= 5) {
            c = (3 - g_armadura_brillo) << 5;
        } else {
            c = (g_armadura_brillo << 5) + 0x7F;
        }
        v = c >> 3;
        for (i = 0; i < 4; i++) {
            b[i] = v;
            g[i] = v;
            r[i] = v;
        }
        p->r0 = r[0] << 3;
        p->g0 = g[0] << 3;
        p->b0 = b[0] << 3;
        p->r1 = r[1] << 3;
        p->g1 = g[1] << 3;
        p->b1 = b[1] << 3;
        p->r2 = r[2] << 3;
        p->g2 = g[2] << 3;
        p->b2 = b[2] << 3;
        p->r3 = r[3] << 3;
        p->g3 = g[3] << 3;
        p->b3 = b[3] << 3;
        g_armadura_espectral = 1;
        Luz_Ilumina(3, 3, g_kain->px >> 21, g_kain->py >> 21, 0x1B, 0, 0x1B, ALUMBRA_CUADRO, 0);
    }
}
