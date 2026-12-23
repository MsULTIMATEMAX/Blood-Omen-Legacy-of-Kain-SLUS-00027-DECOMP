#include "variables.h"

/* 0x80023EB0: mueve g_energia_max_color de 10 a 79 y vuelta (g_energia_max_sube
 * dice hacia donde) y copia un pixel de la VRAM en (0x3C0 + n * 9 +
 * g_energia_max_color / 8, 0xD3), con n = Kain->energia_max / 80 -
 * Kain->energia_max / 400, a (0x3C0, 0xD3). Luego, como Recogida_BalanceaVida,
 * cada g_energia_max_espera cuadros mueve g_energia_max_y un paso
 * g_energia_max_paso (rebota en los multiplos de 12); la espera siguiente es 8
 * en los extremos, 4 en el 8 y 6 si no. */
void Recogida_MueveEnergiaMax(void)
{
    RECT r;
    unsigned char n;

    n = g_kain->energia_max / 80 - g_kain->energia_max / 400;
    if (g_energia_max_sube != 0) {
        g_energia_max_color++;
    } else {
        g_energia_max_color--;
    }
    if (g_energia_max_color == 80) {
        g_energia_max_sube = 0;
        g_energia_max_color = 79;
    } else if (g_energia_max_color == 9) {
        g_energia_max_sube = 1;
        g_energia_max_color = 10;
    }
    r.x = n * 9 + ((g_energia_max_color >> 3) + 0x3C0);
    r.y = 0xD3;
    r.w = 1;
    r.h = 1;
    MoveImage(&r, 0x3C0, 0xD3);
    DrawSync(0);
    g_energia_max_espera--;
    if (g_energia_max_espera != 0) {
        return;
    }
    g_energia_max_y += g_energia_max_paso;
    if (g_energia_max_y % 12 == 0) {
        g_energia_max_paso = -g_energia_max_paso;
    }
    if (g_energia_max_y <= 0 || g_energia_max_y >= 13) {
        g_energia_max_espera = 8;
    } else if ((unsigned char)g_energia_max_y == 8) {
        g_energia_max_espera = 4;
    } else {
        g_energia_max_espera = 6;
    }
}
