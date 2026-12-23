#include "variables.h"

/* 0x80039E90: dibuja la franja izquierda de la pantalla: pone la pagina
 * g_marcador_paginas[5] (PutDrawEnv de g_entorno_franja) y dibuja el sprite del
 * bufer activo en (0, 0), de 0x4E x 0xF0 y desde (0x30, 0) de la textura. */
void Marcador_DibujaFranja(void)
{
    g_entorno_franja.tpage = g_marcador_paginas[5];
    PutDrawEnv(&g_entorno_franja);
    g_bufer->sprite.u0 = 0x30;
    g_bufer->sprite.v0 = 0;
    g_bufer->sprite.w = 0x4E;
    g_bufer->sprite.h = 0xF0;
    g_bufer->sprite.x0 = 0;
    g_bufer->sprite.y0 = 0;
    DrawPrim(&g_bufer->sprite);
}
