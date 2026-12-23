#include "variables.h"

/* 0x8001EC18: dibuja g_inv_modos y la flecha de un lado de la lista: con modo 0
 * la de la izquierda (arriba) en (0x81, 0xA4) y con modo 2 la de la derecha (abajo)
 * en (0x127, 0xA4), encendidas si hay mas por ese lado (1) o apagadas (0). Los dos
 * dibujos estan uno encima del otro en la textura, a 34 lineas. */
void Inventario_DibujaFlechas(int modo, int arriba, int abajo)
{
    DrawPrim(&g_inv_modos[0]);
    if (modo == 0) {
        g_sprite_flechas.u0 = 0x76;
        g_sprite_flechas.v0 = 0x9D - arriba * 34;
        g_sprite_flechas.x0 = 0x81;
        g_sprite_flechas.y0 = 0xA4;
        DrawPrim(&g_sprite_flechas);
    }
    if (modo == 2) {
        g_sprite_flechas.u0 = 0x88;
        g_sprite_flechas.v0 = 0x9D - abajo * 34;
        g_sprite_flechas.x0 = 0x127;
        g_sprite_flechas.y0 = 0xA4;
        DrawPrim(&g_sprite_flechas);
    }
}
