#include "variables.h"

/* 0x8003A650: pone g_parte_anima = 1. Con golpe de Kain de 5 o mas, g_parte_paso
 * oscila de 4 en 4 (alternando con g_golpes_vaiven); si no, se acerca de 1 en 1 a
 * 2 * golpe + 1. */
void Marcador_SigueGolpes(void)
{
    unsigned int t;
    int lim;

    g_parte_anima[PARTE_GOLPES] = 1;
    t = g_kain->golpe;
    if (t >= 5) {
        if (g_golpes_vaiven != 0) {
            g_parte_paso[PARTE_GOLPES] += 4;
        } else {
            g_parte_paso[PARTE_GOLPES] -= 4;
        }
        g_golpes_vaiven ^= 1;
    } else {
        lim = t * 2 + 1;
        if (g_parte_paso[PARTE_GOLPES] < lim) {
            g_parte_paso[PARTE_GOLPES]++;
        } else if (g_parte_paso[PARTE_GOLPES] > lim) {
            g_parte_paso[PARTE_GOLPES]--;
        }
    }
}
