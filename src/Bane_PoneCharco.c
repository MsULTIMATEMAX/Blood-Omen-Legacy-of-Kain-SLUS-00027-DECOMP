#include "variables.h"

/* 0x8006C0F0: pone CASILLA_CHARCO en la casilla (x, y) de g_mapa.tipos y, en las 3 x 3 casillas de
 * alrededor que ya lo son, elige su pieza segun cuales de sus 8 vecinas tambien lo son (tabla local
 * de 256 entradas) y la escribe en g_mapa.suelo (mas g_hueco_charcos * 64). */
void Bane_PoneCharco(int x, int y)
{
    unsigned char tabla[256] = {
        0, 0, 1, 1, 0, 0, 1, 1, 2, 2, 3, 4, 2, 2, 3, 4,
        5, 5, 6, 6, 5, 5, 7, 7, 8, 8, 9, 10, 8, 8, 11, 12,
        0, 0, 1, 1, 0, 0, 1, 1, 2, 2, 3, 4, 2, 2, 3, 4,
        5, 5, 6, 6, 5, 5, 7, 7, 8, 8, 9, 10, 8, 8, 11, 12,
        13, 13, 14, 14, 13, 13, 14, 14, 15, 15, 16, 17, 15, 15, 16, 17,
        18, 18, 19, 19, 18, 18, 20, 20, 21, 21, 22, 23, 21, 21, 24, 25,
        13, 13, 14, 14, 13, 13, 14, 14, 26, 26, 27, 28, 26, 26, 27, 28,
        18, 18, 19, 19, 18, 18, 20, 20, 29, 29, 30, 31, 29, 29, 32, 33,
        0, 0, 1, 1, 0, 0, 1, 1, 2, 2, 3, 4, 2, 2, 3, 4,
        5, 5, 6, 6, 5, 5, 7, 7, 8, 8, 9, 10, 8, 8, 11, 12,
        0, 0, 1, 1, 0, 0, 1, 1, 2, 2, 3, 4, 2, 2, 3, 4,
        5, 5, 6, 6, 5, 5, 7, 7, 8, 8, 9, 10, 8, 8, 11, 12,
        13, 13, 14, 14, 13, 13, 14, 14, 15, 15, 16, 17, 15, 15, 16, 17,
        34, 34, 35, 35, 34, 34, 36, 36, 37, 37, 38, 39, 37, 37, 40, 41,
        13, 13, 14, 14, 13, 13, 14, 14, 26, 26, 27, 28, 26, 26, 27, 28,
        34, 34, 35, 35, 34, 34, 36, 36, 42, 42, 43, 44, 42, 42, 45, 46,
    };
    int i;
    int j;
    unsigned char m;

    g_mapa.tipos[x][y] = CASILLA_CHARCO;
    for (i = x - 1; i < x + 2; i++) {
        for (j = y - 1; j < y + 2; j++) {
            if (g_mapa.tipos[i][j] == CASILLA_CHARCO) {
                m = g_mapa.tipos[i - 1][j - 1] == CASILLA_CHARCO;
                if (g_mapa.tipos[i][j - 1] == CASILLA_CHARCO) {
                    m |= 2;
                }
                if (g_mapa.tipos[i + 1][j - 1] == CASILLA_CHARCO) {
                    m += 4;
                }
                if (g_mapa.tipos[i - 1][j] == CASILLA_CHARCO) {
                    m += 8;
                }
                if (g_mapa.tipos[i + 1][j] == CASILLA_CHARCO) {
                    m += 16;
                }
                if (g_mapa.tipos[i - 1][j + 1] == CASILLA_CHARCO) {
                    m += 32;
                }
                if (g_mapa.tipos[i][j + 1] == CASILLA_CHARCO) {
                    m += 64;
                }
                if (g_mapa.tipos[i + 1][j + 1] == CASILLA_CHARCO) {
                    m += 128;
                }
                g_mapa.suelo[i][j] = tabla[m] + (g_hueco_charcos << 6);
            }
        }
    }
}
