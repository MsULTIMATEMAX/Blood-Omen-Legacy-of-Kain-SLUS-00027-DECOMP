#include "funciones.h"

/* 0x8001E35C: si el icono n no esta oculto (g_iconos_mueven[n]) lo prepara con
 * Sprite_SubeCuadroSprt y lo dibuja con Inventario_DibujaIcono (pagina 0x3E30).
 * Despues dibuja g_inv_modos y el sprite de cada uno de los otros iconos
 * visibles distintos de g_inventario_icono. */
void Inventario_DibujaIconos(int n)
{
    SPRT *p;
    int i;

    if (g_iconos_mueven[n] == 0) {
        Sprite_SubeCuadroSprt(&g_sprite_icono.sprite, 0, g_iconos_fichas[n], g_iconos_pixeles[n]);
        g_sprite_icono.clut[1] = 0x3E30;
        Inventario_DibujaIcono(n, 0, g_iconos_fichas[n]);
    }
    for (i = 0, p = g_sprites_iconos; i < 3; i++, p++) {
        if (g_iconos_mueven[i] == 0 && i != g_inventario_icono) {
            DrawPrim(&g_inv_modos[0]);
            DrawPrim(p);
        }
    }
}
