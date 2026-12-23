#include "variables.h"

/* 0x8004C5C8: empuja un paso el bloque de la entrada e (su rectangulo fila, col, alto, ancho en el
 * mapa g_mapa.tipos) en la direccion dir (pasos en g_paso_x y g_paso_y). Si el bloque esta quieto
 * (empuja = 0) devuelve 0 con dir impar o si alguna casilla de destino esta ocupada en g_mapa.tipos
 * o g_ocupacion o sale de 1..79; si no, guarda dir en los 3 bits altos de empuja y marca el destino
 * con CASILLA_ZONA. Cada llamada suma el paso a x y y cuenta en los 5 bits bajos de empuja; a la
 * llamada 32 mueve las marcas, avanza fila y col y deja empuja a 0. Devuelve 1. El marco de 0x80
 * bytes sale con pos[8][2] (ver docs/COINCIDIR.md). */
int Zona_Empuja(Zona *e, int dir)
{
    long pos[8][2];
    int n;
    int i;
    int j;
    int x;
    int y;
    int nx;
    int ny;
    int c;
    int k;

    n = 0;
    if (e->empuja != 0) {
        dir = e->empuja >> 5;
    } else {
        if ((dir / 2) * 2 == dir - 1) {
            return 0;
        }
        for (i = 0; i < e->alto; i++) {
            for (j = 0; j < e->ancho; j++) {
                pos[n][0] = e->fila + i + g_paso_x[dir];
                pos[n][1] = e->col + j + g_paso_y[dir];
                g_mapa.tipos[pos[n][0] - g_paso_x[dir]][pos[n][1] - g_paso_y[dir]] = CASILLA_LIBRE;
                n++;
            }
        }
        for (i = 0; i < n; i++) {
            x = pos[i][0];
            y = pos[i][1];
            if (g_mapa.tipos[x][y] != CASILLA_LIBRE || g_ocupacion[x][y] != 0 ||
                x <= 0 || x >= 80 || y <= 0 || y >= 80) {
                for (j = 0; j < n; j++) {
                    g_mapa.tipos[pos[j][0] - g_paso_x[dir]][pos[j][1] - g_paso_y[dir]] = CASILLA_ZONA;
                }
                return 0;
            }
        }
        e->empuja = dir << 5;
        for (i = 0; i < n; i++) {
            g_mapa.tipos[pos[i][0]][pos[i][1]] = CASILLA_ZONA;
        }
    }
    c = e->empuja;
    k = (c & 0x1F) + 1;
    nx = e->x + g_paso_x[dir];
    ny = e->y + g_paso_y[dir];
    if (k == 0x20) {
        for (i = 0; i < e->alto; i++) {
            for (j = 0; j < e->ancho; j++) {
                pos[n][0] = e->fila + i;
                pos[n][1] = e->col + j;
                g_mapa.tipos[pos[n][0]][pos[n][1]] = CASILLA_LIBRE;
                pos[n][0] += g_paso_x[dir];
                pos[n][1] += g_paso_y[dir];
                n++;
            }
        }
        for (i = 0; i < n; i++) {
            g_mapa.tipos[pos[i][0]][pos[i][1]] = CASILLA_ZONA;
        }
        dir = e->empuja >> 5;
        e->fila += g_paso_x[dir];
        e->col += g_paso_y[dir];
        e->empuja = 0;
    } else {
        e->empuja = c + 1;
    }
    e->x = nx;
    e->y = ny;
    return 1;
}
