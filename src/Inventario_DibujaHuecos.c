#include "funciones.h"

/* 0x8001D900: dibuja los 4 objetos de la lista n de g_rapidas (de HUECO_ARRIBA a HUECO_IZQUIERDA,
 * menos los que tienen HUECO_VACIO) en un rombo (tablas x e y locales): sube la imagen y su paleta
 * (Inventario_SubeImagen y Paleta_SubeRGB en la fila (0x300, 0xFC)) y dibuja el POLY_FT4
 * g_poli_objeto de 41 x 40. En la posicion sel tambien coloca y dibuja g_sprite_marco, despues de
 * g_inv_modos. */
void Inventario_DibujaHuecos(int sel, int n)
{
    long x[4] = { 0x66, 0x8F, 0x66, 0x3D };
    long y[4] = { 0x3D, 0x66, 0x8F, 0x66 };
    RECT r;
    int i;

    r.x = 0x300;
    r.y = 0xFC;
    r.w = 0x100;
    r.h = 1;
    for (i = 0; i < 4; i++) {
        if (g_rapidas[n][i + 1] != HUECO_VACIO) {
            Inventario_SubeImagen(&g_inv_objetos_fichas[g_rapidas[n][i + 1]], g_inv_objetos_pixeles);
            g_poli_objeto.u0 = 0;
            g_poli_objeto.v0 = 0;
            g_poli_objeto.u1 = 0x29;
            g_poli_objeto.v1 = 0;
            g_poli_objeto.u2 = 0;
            g_poli_objeto.v2 = 0x28;
            g_poli_objeto.u3 = 0x29;
            g_poli_objeto.v3 = 0x28;
            g_poli_objeto.x0 = x[i] - 0x39;
            g_poli_objeto.y0 = y[i] + 0x27;
            g_poli_objeto.x1 = x[i] - 0x15;
            g_poli_objeto.y1 = y[i] + 0x27;
            g_poli_objeto.x2 = x[i] - 0x39;
            g_poli_objeto.y2 = y[i] + 0x4B;
            g_poli_objeto.x3 = x[i] - 0x15;
            g_poli_objeto.y3 = y[i] + 0x4B;
            Paleta_SubeRGB(&r, g_inv_objetos_fichas[g_rapidas[n][i + 1]].paleta, 0);
            DrawPrim(&g_poli_objeto);
        }
        if (i == sel) {
            g_sprite_marco.x0 = x[i] - 0x39;
            g_sprite_marco.y0 = y[i] + 0x27;
            DrawPrim(&g_inv_modos[0]);
            DrawPrim(&g_sprite_marco);
        }
    }
}
