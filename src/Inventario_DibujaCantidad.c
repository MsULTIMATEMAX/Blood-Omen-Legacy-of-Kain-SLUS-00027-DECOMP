#include "variables.h"

/* 0x8001E9A8: dibuja el numero n en el hueco slot del marcador (x = 0xA9, 0xD6
 * o 0x103): el fondo y encima dos cifras, o un solo dibujo si n llega a 100. */
void Inventario_DibujaCantidad(int slot, int n)
{
    long x[3] = { 0xA9, 0xD6, 0x103 };

    DrawPrim(&g_inv_modos[1]);
    if (n < 100) {
        g_sprite_cifras.u0 = x[slot] - 0x7C;
        g_sprite_cifras.v0 = 0x50;
        g_sprite_cifras.x0 = x[slot];
        g_sprite_cifras.y0 = 0xD7;
        DrawPrim(&g_sprite_cifras);
        g_sprite_cifras.u0 = x[slot] - 0x74;
        g_sprite_cifras.v0 = 0x50;
        g_sprite_cifras.x0 = x[slot] + 8;
        g_sprite_cifras.y0 = 0xD7;
        DrawPrim(&g_sprite_cifras);
    } else {
        g_sprite_cifras.u0 = x[slot] - 0x74;
        g_sprite_cifras.v0 = 0x50;
        g_sprite_cifras.x0 = x[slot] + 8;
        g_sprite_cifras.y0 = 0xD7;
        DrawPrim(&g_sprite_cifras);
    }
    DrawPrim(&g_inv_modos[0]);
    if (n < 100) {
        g_sprite_cifras.u0 = (n / 10) * 7 + 0x5A;
        g_sprite_cifras.v0 = 0xC0;
        g_sprite_cifras.x0 = x[slot];
        g_sprite_cifras.y0 = 0xD7;
        DrawPrim(&g_sprite_cifras);
        g_sprite_cifras.u0 = (n % 10) * 7 + 0x5A;
        g_sprite_cifras.v0 = 0xC0;
        g_sprite_cifras.x0 = x[slot] + 8;
        g_sprite_cifras.y0 = 0xD7;
        DrawPrim(&g_sprite_cifras);
    } else {
        g_sprite_cifras.u0 = 0x53;
        g_sprite_cifras.v0 = 0xC0;
        g_sprite_cifras.x0 = x[slot] + 8;
        g_sprite_cifras.y0 = 0xD7;
        DrawPrim(&g_sprite_cifras);
    }
}
