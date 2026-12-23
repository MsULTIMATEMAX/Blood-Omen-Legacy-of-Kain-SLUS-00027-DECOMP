#include "variables.h"

/* 0x800690B8: con Kain en KAIN_GOLPEA y un cuadro marcado en g_kain_marcas, mira hasta 3 x 3
 * casillas delante (giro {0, 1, 6}) y devuelve lo que hay en g_ocupacion en la primera libre en
 * g_mapa.tipos (0 si nada). El original tiene dos fallos: la tercera cuenta con giro lee una
 * entrada de mas, y una casilla fuera del mapa deja el bucle dando vueltas sin fin. */
int Kain_DaGolpeado(void)
{
    int i = 0;
    unsigned char d = g_kain->dir;
    int x = g_kain->x;
    int y = g_kain->y;
    int giro[3] = { 0, 1, 6 };
    int j;
    int cx;
    int cy;
    unsigned char r;

    r = 0;
    if (g_kain->estado == KAIN_GOLPEA && g_kain_marcas[g_kain->cuadro + 2] != 0) {
        for (j = 0; j < 3; j++) {
            do {
                cx = x + g_paso_x[d];
                cy = y + g_paso_y[d];
                if (cx < 0 || cx >= 80 || cy < 0 || cy >= 80) {
                    continue;
                }
                if (g_mapa.tipos[cx][cy] == CASILLA_LIBRE) {
                    if (g_ocupacion[cx][cy] != 0) {
                        j = 3;
                        i = 3;
                        r = g_ocupacion[cx][cy];
                    }
                }
                i++;
                d = (d + giro[i]) & 7;
            } while (i < 3);
            i = 0;
            x += g_paso_x[d];
            y += g_paso_y[d];
        }
    }
    return r;
}
