#include "variables.h"

/* 0x8003C054: dibuja el sprite g_sprite_fondo de 21 de ancho en x = 0xF3: si no
 * cabe por encima de g_barra_vida_max_hecha, desde y = 0x25 con alto 0xB7 -
 * g_barra_vida_max_hecha; si cabe, desde y = g_sangre_y + 0x1D con alto
 * g_sangre_alto. */
void Marcador_BorraSangre(void)
{
    if (g_sangre_y + 0x1D + g_sangre_alto > 0xD9 - g_barra_vida_max_hecha) {
        g_sprite_fondo.u0 = 0;
        g_sprite_fondo.x0 = 0xF3;
        g_sprite_fondo.y0 = 0x25;
        g_sprite_fondo.w = 0x15;
        g_sprite_fondo.v0 = 0;
        g_sprite_fondo.h = 0xB7 - g_barra_vida_max_hecha;
        DrawPrim(&g_sprite_fondo);
    } else {
        g_sprite_fondo.x0 = 0xF3;
        g_sprite_fondo.u0 = 0;
        g_sprite_fondo.w = 0x15;
        g_sprite_fondo.y0 = g_sangre_y + 0x1D;
        g_sprite_fondo.v0 = g_sangre_y - 8;
        g_sprite_fondo.h = g_sangre_alto;
        DrawPrim(&g_sprite_fondo);
    }
}
