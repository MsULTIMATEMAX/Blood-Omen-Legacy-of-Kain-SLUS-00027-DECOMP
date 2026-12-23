#include "funciones.h"

/* 0x8001E7C8: lee ST_ITEMS.SDP (Sprite_LeeConPaletas) y, si la lista n de
 * g_rapidas tiene un objeto en la posicion g_rapidas_elegida[n], sube su imagen
 * (Inventario_SubeImagen, entradas de 0x308 bytes) y sus paletas a las filas
 * (0x300, 0xE8) y (0x300, 0xE7, en gris), y copia el icono de 30 x 30 de
 * (0x340, 0) a (0x300, 0xAA). Despues devuelve g_rapida_fichas y g_rapida_pixeles al
 * bufer g_bufer_trabajo. */
void Inventario_SubeRapida(int n)
{
    unsigned char *base;
    int v;
    RECT r;
    RECT r2;

    base = g_bufer_trabajo;
    Sprite_LeeConPaletas("ST_ITEMS.SDP", &g_rapida_fichas, &g_rapida_pixeles);
    g_sprite_rapida_cifras.u0 = 0;
    g_sprite_rapida_cifras.v0 = 0;
    v = g_rapidas[n][g_rapidas_elegida[n]];
    if (v != HUECO_VACIO) {
        Inventario_SubeImagen(&g_rapida_fichas[v], g_rapida_pixeles);
        DrawSync(0);
        r.x = 0x300;
        r.y = 0xE8;
        r.w = 0x100;
        r.h = 1;
        Paleta_SubeRGB(&r, g_rapida_fichas[g_rapidas[n][g_rapidas_elegida[n]]].paleta, 1);
        r.x = 0x300;
        r.y = 0xE7;
        r.w = 0x100;
        r.h = 1;
        Paleta_SubeRGB(&r, g_rapida_fichas[g_rapidas[n][g_rapidas_elegida[n]]].paleta, 0);
        r2.x = 0x340;
        r2.y = 0;
        r2.w = 0x1E;
        r2.h = 0x1E;
        MoveImage(&r2, 0x300, 0xAA);
        DrawSync(0);
    }
    g_rapida_fichas = (Imagen *)base;
    base += 0x54E0;
    g_rapida_pixeles = base;
}
