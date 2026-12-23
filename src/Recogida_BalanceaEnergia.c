#include "variables.h"

/* 0x800233D4: igual que Recogida_BalanceaVida pero con g_energia_y a
 * g_energia_espera (otra cuenta que rebota entre 2 y 12). */
void Recogida_BalanceaEnergia(void)
{
    g_energia_espera--;
    if (g_energia_espera != 0) {
        return;
    }
    g_energia_x += g_energia_paso;
    if (g_energia_x % 14 == 0) {
        g_energia_paso = -g_energia_paso;
    }
    if (g_energia_x <= 0 || g_energia_x >= 15) {
        g_energia_espera = 8;
    } else if ((unsigned char)g_energia_x == 8) {
        g_energia_espera = 4;
    } else {
        g_energia_espera = 6;
    }
    g_energia_y = (7 - abs(g_energia_x - 7)) / 2;
    g_energia_y = g_energia_y > 2 ? 2 : g_energia_y;
    g_energia_y *= g_energia_paso >> 1;
    if (g_energia_x == 0) {
        g_energia_x = 2;
    } else if (g_energia_x == 14) {
        g_energia_x = 12;
    }
}
