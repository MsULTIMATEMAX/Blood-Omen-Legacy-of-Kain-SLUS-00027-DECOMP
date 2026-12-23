#include "funciones.h"

/* 0x8003C438: llama a Sprite_SubeCuadroSprt con la entrada g_parte_orden[1],
 * dibuja g_marcador_modos[1] y despues el sprite g_sprite_sangre en (0xF9, 0xE3
 * - g_barra_vida_max_hecha), de 13 de ancho y g_barra_vida_max_hecha -
 * g_barra_vida_hecha + 1 de alto. */
void Marcador_DibujaSangreDentro(int s)
{
    Sprite_SubeCuadroSprt(g_parte_sprite[PARTE_SANGRE], g_parte_orden[PARTE_SANGRE][g_parte_paso[PARTE_SANGRE] + 0x11],
                          g_parte_fichas[PARTE_SANGRE], g_parte_pixeles[PARTE_SANGRE]);
    DrawPrim(&g_marcador_modos[1]);
    g_sprite_sangre.x0 = 0xF9;
    g_sprite_sangre.w = 0xD;
    g_sprite_sangre.u0 = 9;
    g_sprite_sangre.y0 = 0xE3 - g_barra_vida_max_hecha;
    g_sprite_sangre.h = g_barra_vida_max_hecha - g_barra_vida_hecha + 1;
    g_sprite_sangre.v0 = 0xC6 - g_barra_vida_max_hecha;
    DrawPrim(&g_sprite_sangre);
}
