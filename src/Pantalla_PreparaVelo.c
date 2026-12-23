#include "variables.h"

/* 0x80042EC0: prepara un TILE negro semitransparente de pantalla completa
 * (320 x 240) en g_velo y el DR_MODE g_velo_modo con la pagina de textura
 * g_paginas_8bits[2]. */
void Pantalla_PreparaVelo(void)
{
    SetTile(&g_velo);
    g_velo.w = 0x140;
    g_velo.x0 = 0;
    g_velo.y0 = 0;
    g_velo.h = 0xF0;
    SetSemiTrans(&g_velo, 1);
    SetShadeTex(&g_velo, 0);
    g_velo.r0 = 0;
    g_velo.g0 = 0;
    g_velo.b0 = 0;
    SetDrawMode(&g_velo_modo, 0, 0, g_paginas_8bits[2], 0);
}
