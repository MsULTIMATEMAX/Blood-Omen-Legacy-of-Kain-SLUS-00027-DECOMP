#include "funciones.h"

/* 0x800167F0: pone el color (r, g, b), de 0 a 31, en los mapas de luz por casilla (g_luz_roja rojo,
 * g_luz_verde verde y g_luz_azul azul) sin bajar lo que ya haya. Segun modo (ALUMBRA_):
 * - ALUMBRA_COLOR_FUERA: el color es el de g_luz_fuera_r a g_luz_fuera_b;
 * - ALUMBRA_CUADRO: un rectangulo de ancho x alto casillas desde (x, y);
 * - si no, un haz que empieza con ancho + 1 casillas y gana una por cada lado en cada paso, alto
 *   pasos: hacia y menor (ALUMBRA_ARRIBA), y mayor (ALUMBRA_ABAJO), x mayor (ALUMBRA_DERECHA) o x
 *   menor (ninguno). En las casillas que gana usa el mayor entre r y r - 4 (siempre r) en vez de
 *   mirar lo que habia.
 * Con azar distinto de 0 solo cambia las casillas en que Azar_DeTabla da mas de 90. */
void Luz_Ilumina(int alto, int ancho, int x, int y, int r, int g, int b, unsigned char modo, int azar)
{
    int i = 0;
    int j = 0;
    int x0 = x;
    int x1 = x0 + ancho;
    int k = 0;
    int r2, g2, b2;
    unsigned char r0, g0, b0;
    int rn, gn, bn;

    if (modo & ALUMBRA_COLOR_FUERA) {
        r = g_luz_fuera_r;
        g = g_luz_fuera_g;
        b = g_luz_fuera_b;
    }
    r2 = r - 4;
    g2 = g - 4;
    b2 = b - 4;
    if (x < 0) {
        x = 0;
    } else if (x1 >= 80) {
        ancho = 79 - x;
    }
    if (y < 0) {
        y = 0;
    } else if (y + alto >= 80) {
        alto = 79 - y;
    }
    if (modo & ALUMBRA_CUADRO) {
        for (i = 0; i < ancho; i++) {
            for (j = 0; j < alto; j++) {
                b0 = g_luz_azul[x + i][y + j];
                g0 = g_luz_verde[x + i][y + j];
                r0 = g_luz_roja[x + i][y + j];
                rn = MAX(r, r0);
                gn = MAX(g, g0);
                bn = MAX(b, b0);
                if (azar == 0 || Azar_DeTabla() > 90) {
                    g_luz_azul[x + i][y + j] = bn;
                    g_luz_verde[x + i][y + j] = gn;
                    g_luz_roja[x + i][y + j] = rn;
                }
            }
        }
    } else if (modo & ALUMBRA_ARRIBA) {
        do {
            for (i = 0; i < ancho + 1; i++) {
                b0 = g_luz_azul[x + i][y + j];
                g0 = g_luz_verde[x + i][y + j];
                r0 = g_luz_roja[x + i][y + j];
                if (x + i >= x0 && x + i <= x1) {
                    rn = MAX(r, r0);
                    gn = MAX(g, g0);
                    bn = MAX(b, b0);
                } else {
                    rn = MAX(r, r2);
                    gn = MAX(g, g2);
                    bn = MAX(b, b2);
                }
                if (azar == 0 || Azar_DeTabla() > 90) {
                    g_luz_azul[x + i][y + j] = bn;
                    g_luz_verde[x + i][y + j] = gn;
                    g_luz_roja[x + i][y + j] = rn;
                }
            }
            ancho += 2;
            x--;
            j--;
            k++;
        } while (k < alto);
    } else if (modo & ALUMBRA_ABAJO) {
        do {
            for (i = 0; i < ancho + 1; i++) {
                b0 = g_luz_azul[x + i][y + j];
                g0 = g_luz_verde[x + i][y + j];
                r0 = g_luz_roja[x + i][y + j];
                if (x + i >= x0 && x + i <= x1) {
                    rn = MAX(r, r0);
                    gn = MAX(g, g0);
                    bn = MAX(b, b0);
                } else {
                    rn = MAX(r, r2);
                    gn = MAX(g, g2);
                    bn = MAX(b, b2);
                }
                if (azar == 0 || Azar_DeTabla() > 90) {
                    g_luz_azul[x + i][y + j] = bn;
                    g_luz_verde[x + i][y + j] = gn;
                    g_luz_roja[x + i][y + j] = rn;
                }
            }
            ancho += 2;
            x--;
            j++;
        } while (j < alto);
    } else if (modo & ALUMBRA_DERECHA) {
        x0 = y;
        x1 = y + ancho;
        do {
            for (j = 0; j < ancho + 1; j++) {
                b0 = g_luz_azul[x + i][y + j];
                g0 = g_luz_verde[x + i][y + j];
                r0 = g_luz_roja[x + i][y + j];
                if (y + j >= x0 && y + j <= x1) {
                    rn = MAX(r, r0);
                    gn = MAX(g, g0);
                    bn = MAX(b, b0);
                } else {
                    rn = MAX(r, r2);
                    gn = MAX(g, g2);
                    bn = MAX(b, b2);
                }
                if (azar == 0 || Azar_DeTabla() > 90) {
                    g_luz_azul[x + i][y + j] = bn;
                    g_luz_verde[x + i][y + j] = gn;
                    g_luz_roja[x + i][y + j] = rn;
                }
            }
            ancho += 2;
            y--;
            i++;
        } while (i < alto);
    } else {
        x0 = y;
        x1 = y + ancho;
        do {
            for (j = 0; j < ancho + 1; j++) {
                b0 = g_luz_azul[x + i][y + j];
                g0 = g_luz_verde[x + i][y + j];
                r0 = g_luz_roja[x + i][y + j];
                if (y + j >= x0 && y + j <= x1) {
                    rn = MAX(r, r0);
                    gn = MAX(g, g0);
                    bn = MAX(b, b0);
                } else {
                    rn = MAX(r, r2);
                    gn = MAX(g, g2);
                    bn = MAX(b, b2);
                }
                if (azar == 0 || Azar_DeTabla() > 90) {
                    g_luz_azul[x + i][y + j] = bn;
                    g_luz_verde[x + i][y + j] = gn;
                    g_luz_roja[x + i][y + j] = rn;
                }
            }
            ancho += 2;
            y--;
            i--;
            k++;
        } while (k < alto);
    }
}
