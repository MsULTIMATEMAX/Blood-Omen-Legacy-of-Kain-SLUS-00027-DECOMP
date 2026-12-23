#include "variables.h"

/* 0x80015F34: un cuadro de cada dos (g_luz_turno) acerca la luz de los tres
 * mapas de 81x81 (rojo g_luz_roja, verde g_luz_verde, azul g_luz_azul) al color
 * del mapa, como en Luz_Rellena: baja 1 si esta por encima y sube de golpe si
 * esta por debajo. Solo en las casillas de alrededor de (g_vista_x, g_vista_y)
 * a g_casillas_vista + 5. Con g_mapa.interior acerca de uno en uno
 * g_luz_fuera_r, g_luz_fuera_g y g_luz_fuera_b a g_luz_fuera_fin_r,
 * g_luz_fuera_fin_g y g_luz_fuera_fin_b. */
void Luz_AcercaAlFondo(void)
{
    int r;
    int g;
    int b;
    int i;
    int j;
    int i0;
    int i1;
    int j0;
    int j1;
    int cr;
    int cg;
    int cb;

    if ((g_luz_turno ^= 1) != 0) {
        r = g_mapa.luz_r;
        g = g_mapa.luz_g;
        b = g_mapa.luz_b;
        if (g_light != 0) {
            b = 15;
            g = 15;
            r = 15;
            g_light--;
        }
        if (g_hate != 0) {
            g_hate--;
            r = 0x1F;
        }
        i0 = g_vista_x - 5;
        if (i0 < 0) {
            i0 = 0;
        }
        i1 = g_vista_x + g_casillas_vista + 5;
        if (i1 > 80) {
            i1 = 80;
        }
        j0 = g_vista_y - 5;
        if (j0 < 0) {
            j0 = 0;
        }
        j1 = g_vista_y + g_casillas_vista + 5;
        if (j1 > 80) {
            j1 = 80;
        }
        for (i = i0; i < i1; i++) {
            for (j = j0; j < j1; j++) {
                cb = g_luz_azul[i][j];
                cg = g_luz_verde[i][j];
                cr = g_luz_roja[i][j];
                if (cr > r) {
                    cr--;
                } else if (cr < r) {
                    cr = r;
                }
                if (cg > g) {
                    cg--;
                } else if (cg < g) {
                    cg = g;
                }
                if (cb > b) {
                    cb--;
                } else if (cb < b) {
                    cb = b;
                }
                g_luz_azul[i][j] = cb;
                g_luz_verde[i][j] = cg;
                g_luz_roja[i][j] = cr;
            }
        }
    }
    if (g_mapa.interior != 0) {
        if (g_luz_fuera_r > g_luz_fuera_fin_r) {
            g_luz_fuera_r--;
        } else if (g_luz_fuera_r < g_luz_fuera_fin_r) {
            g_luz_fuera_r++;
        }
        if (g_luz_fuera_g > g_luz_fuera_fin_g) {
            g_luz_fuera_g--;
        } else if (g_luz_fuera_g < g_luz_fuera_fin_g) {
            g_luz_fuera_g++;
        }
        if (g_luz_fuera_b > g_luz_fuera_fin_b) {
            g_luz_fuera_b--;
        } else if (g_luz_fuera_b < g_luz_fuera_fin_b) {
            g_luz_fuera_b++;
        }
    }
}
