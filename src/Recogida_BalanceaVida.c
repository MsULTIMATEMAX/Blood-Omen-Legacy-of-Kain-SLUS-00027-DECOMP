#include "variables.h"

/* 0x80023800: cada g_vida_espera cuadros mueve g_vida_x un paso g_vida_paso
 * (rebota en los multiplos de 14 y se queda entre 2 y 12) y calcula
 * g_vida_y = min((7 - |g_vida_x - 7|) / 2, 2) * (g_vida_paso / 2). La
 * espera siguiente es 8 en los extremos, 4 en el centro (8) y 6 si no. */
void Recogida_BalanceaVida(void)
{
    g_vida_espera--;
    if (g_vida_espera != 0) {
        return;
    }
    g_vida_x += g_vida_paso;
    if (g_vida_x % 14 == 0) {
        g_vida_paso = -g_vida_paso;
    }
    if (g_vida_x <= 0 || g_vida_x >= 15) {
        g_vida_espera = 8;
    } else if ((unsigned char)g_vida_x == 8) {
        g_vida_espera = 4;
    } else {
        g_vida_espera = 6;
    }
    g_vida_y = (7 - abs(g_vida_x - 7)) / 2;
    g_vida_y = g_vida_y > 2 ? 2 : g_vida_y;
    g_vida_y *= g_vida_paso >> 1;
    if (g_vida_x == 0) {
        g_vida_x = 2;
    } else if (g_vida_x == 14) {
        g_vida_x = 12;
    }
}
