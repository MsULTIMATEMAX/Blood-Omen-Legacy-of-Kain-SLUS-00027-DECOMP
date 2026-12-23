#include "funciones.h"

/* 0x80015E34: tras Reloj_PoneColorLuz, rellena los tres mapas de 81x81 con un
 * color: rojo en g_luz_roja, verde en g_luz_verde y azul en g_luz_azul. Es el
 * de g_mapa.luz_r a luz_b, o 15 en los tres con luz (sin g_mapa.interior) o con
 * g_light; con g_hate el rojo es 31. */
void Luz_Rellena(int luz)
{
    int r;
    int g;
    int b;
    int i;
    int j;

    Reloj_PoneColorLuz();
    if (g_mapa.interior == 0 && luz != 0) {
        b = 15;
        g = 15;
        r = 15;
    } else {
        b = g_mapa.luz_b;
        g = g_mapa.luz_g;
        r = g_mapa.luz_r;
    }
    if (g_light != 0) {
        r = 15;
        g = 15;
        b = 15;
    }
    if (g_hate != 0) {
        r = 0x1F;
    }
    for (i = 0; i < 81; i++) {
        for (j = 0; j < 81; j++) {
            g_luz_azul[i][j] = b;
            g_luz_verde[i][j] = g;
            g_luz_roja[i][j] = r;
        }
    }
}
