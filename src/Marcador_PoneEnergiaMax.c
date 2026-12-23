#include "variables.h"

/* 0x8003A904: copia g_kain->energia_max a g_energia_max_mostrada y su decima parte a
 * g_barra_energia_max. */
void Marcador_PoneEnergiaMax(void)
{
    g_energia_max_mostrada = g_kain->energia_max;
    g_barra_energia_max = g_kain->energia_max / 10;
}
