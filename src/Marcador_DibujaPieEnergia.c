#include "variables.h"

/* 0x8003BE28: dibuja dos primitivas. */
void Marcador_DibujaPieEnergia(void)
{
    DrawPrim(&g_marcador_modos[0]);
    DrawPrim(&g_sprite_pie_energia);
}
