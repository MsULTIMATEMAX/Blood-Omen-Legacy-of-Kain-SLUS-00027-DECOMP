#include "funciones.h"

/* 0x8003B864: dibuja con g_sprite_barra el trozo de la barra entre
 * g_barra_vida_max_hecha - (g_vida_max_lineas + 1) y g_barra_vida_max_hecha (de
 * una vez, o linea a linea si g_barra_vida_hecha ya llega ahi; u = 0 hasta
 * g_barra_vida_hecha y 14 desde ahi), llama a Marcador_DibujaTapa y sube
 * g_barra_vida_max_mayor y g_barra_vida_tope hasta alcanzar
 * g_barra_vida_max_hecha. v0 se escribe en las dos ramas del bucle: con una sola
 * escritura detras no coincide. */
void Marcador_PintaVidaMax(void)
{
    int i;
    int n;

    n = g_vida_max_lineas + 1;
    if (g_barra_vida_hecha < g_barra_vida_max_hecha - n) {
        g_sprite_barra.x0 = 0xF8;
        g_sprite_barra.w = 0xD;
        g_sprite_barra.u0 = 0xE;
        g_sprite_barra.y0 = 0xE4 - g_barra_vida_max_hecha;
        g_sprite_barra.h = g_vida_max_lineas + 2;
        g_sprite_barra.v0 = 0xA0 - g_barra_vida_max_hecha;
        DrawPrim(&g_sprite_barra);
    } else {
        for (i = g_barra_vida_max_hecha - n; i <= g_barra_vida_max_hecha; i++) {
            g_sprite_barra.x0 = 0xF8;
            g_sprite_barra.y0 = 0xE4 - i;
            g_sprite_barra.w = 0xD;
            g_sprite_barra.h = 1;
            if (g_barra_vida_hecha >= i) {
                g_sprite_barra.u0 = 0;
                g_sprite_barra.v0 = 0xA0 - i;
            } else {
                g_sprite_barra.u0 = 0xE;
                g_sprite_barra.v0 = 0xA0 - i;
            }
            DrawPrim(&g_sprite_barra);
        }
    }
    Marcador_DibujaTapa();
    if (g_barra_vida_max_hecha > g_barra_vida_max_mayor) {
        g_barra_vida_max_mayor++;
        g_barra_vida_tope++;
    }
    g_vida_max_lineas = 1;
}
