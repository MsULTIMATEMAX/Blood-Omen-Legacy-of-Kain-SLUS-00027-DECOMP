#include "variables.h"

/* 0x8003AA90: si la marca g_parte_anima[3 + tramo] del elemento g_tramo_energia esta a 0, suma 1 a
 * g_barra_energia_max_hecha, marca CAMBIO_ENERGIA_MAX en g_marcador_cambios y recalcula
 * g_tramo_energia como (g_barra_energia_max_hecha - 1) / 5. */
void Marcador_SubeEnergiaMax(void)
{
    if (g_parte_anima[PARTE_TRAMO + g_tramo_energia] == 0) {
        g_barra_energia_max_hecha++;
        g_marcador_cambios |= CAMBIO_ENERGIA_MAX;
        g_tramo_energia = (g_barra_energia_max_hecha - 1) / 5;
    }
}
