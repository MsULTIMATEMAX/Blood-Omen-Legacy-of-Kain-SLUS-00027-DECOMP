#include "variables.h"

/* 0x8003A9E8: marca CAMBIO_VIDA_MAX en g_marcador_cambios y suma 1 a g_barra_vida_max_hecha. */
void Marcador_SubeVidaMax(void)
{
    g_marcador_cambios |= CAMBIO_VIDA_MAX;
    g_barra_vida_max_hecha++;
}
