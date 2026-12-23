#include "variables.h"

/* 0x8003BDE8: si el paso g_parte_paso[2] de la barra llego a g_parte_fin[2] y
 * g_parte_anima[1] esta puesto, vuelve a empezar en 0. */
void Marcador_RepiteSalpicadura(void)
{
    if (g_parte_paso[PARTE_SALPICADURA] == g_parte_fin[PARTE_SALPICADURA] && g_parte_anima[PARTE_SANGRE] != 0) {
        g_parte_paso[PARTE_SALPICADURA] = 0;
    }
}
