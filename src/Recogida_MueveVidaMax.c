#include "variables.h"

/* 0x8002431C: mueve g_vida_max_color de 10 a 79 y vuelta (sentido en
 * g_vida_max_sube). Cada g_vida_max_espera cuadros avanza g_vida_max_y en
 * g_vida_max_paso, cambia de sentido en los multiplos de 12 y espera 8 cuadros
 * fuera de 1..12, 4 en el paso 8 y 6 en los demas. */
void Recogida_MueveVidaMax(void)
{
    if (g_vida_max_sube != 0) {
        g_vida_max_color++;
    } else {
        g_vida_max_color--;
    }
    if (g_vida_max_color == 0x50) {
        g_vida_max_sube = 0;
        g_vida_max_color = 0x4F;
    } else if (g_vida_max_color == 9) {
        g_vida_max_sube = 1;
        g_vida_max_color = 0xA;
    }
    g_vida_max_espera--;
    if (g_vida_max_espera == 0) {
        g_vida_max_y += g_vida_max_paso;
        if (g_vida_max_y % 12 == 0) {
            g_vida_max_paso = -g_vida_max_paso;
        }
        if (g_vida_max_y <= 0 || g_vida_max_y >= 13) {
            g_vida_max_espera = 8;
        } else if ((unsigned char)g_vida_max_y == 8) {
            g_vida_max_espera = 4;
        } else {
            g_vida_max_espera = 6;
        }
    }
}
