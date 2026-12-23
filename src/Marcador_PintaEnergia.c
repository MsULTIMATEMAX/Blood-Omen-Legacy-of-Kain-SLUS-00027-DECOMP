#include "variables.h"

/* 0x8003BC5C: repinta una linea de la barra de Marcador_DibujaTramo: con g_sprite_barra
 * a la altura g_energia_sube, o con g_sprite_fondo si es 0; despues una linea vertical
 * negra de 2 pixeles. */
void Marcador_PintaEnergia(void)
{
    TILE t;

    if (g_energia_sube != 0) {
        g_sprite_barra.w = 0x14;
        g_sprite_barra.h = 1;
        g_sprite_barra.x0 = 0x131;
        g_sprite_barra.u0 = 0x1C;
        g_sprite_barra.y0 = g_energia_sube + 0xBA - g_barra_energia_hecha;
        g_sprite_barra.v0 = g_energia_sube - (g_barra_energia_hecha + 0x78);
        DrawPrim(&g_sprite_barra);
    } else {
        g_sprite_fondo.x0 = 0x12A;
        g_sprite_fondo.u0 = 0x16;
        g_sprite_fondo.w = 0x14;
        g_sprite_fondo.h = 1;
        g_sprite_fondo.y0 = 0xBA - g_barra_energia_hecha;
        g_sprite_fondo.v0 = 0x91 - g_barra_energia_hecha;
        DrawPrim(&g_marcador_modos[0]);
        DrawPrim(&g_sprite_fondo);
    }
    SetTile(&t);
    t.x0 = 0x13E;
    t.w = 2;
    t.r0 = 0;
    t.g0 = 0;
    t.b0 = 0;
    t.y0 = 0;
    t.h = 0xF0;
    setSemiTrans(&t, 0);
    DrawPrim(&t);
}
