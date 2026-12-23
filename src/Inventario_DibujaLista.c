#include "funciones.h"

/* 0x8001DC2C: como Inventario_DibujaHuecos, para la lista k de
 * Inventario_LeeLista: dibuja hasta 3 objetos (count si es menor) desde la
 * posicion start (vuelve a 0 al pasar de count - 1) en columna (tablas x, y y h
 * locales): sube la imagen y su paleta (Inventario_SubeImagen y Paleta_SubeRGB,
 * gris salvo en la posicion sel, que guarda en g_lista_elegido[k]) y dibuja
 * g_poli_objeto. Con k = 1 llama a Inventario_DibujaCantidad y siempre a
 * Inventario_DibujaFlechas con las flechas (start > 0 y start < count - 3). */
void Inventario_DibujaLista(int k, int start, int count, int sel)
{
    int n = 3;
    int i = 0;
    long x[4] = { 0x9B, 0xC8, 0xF5, 0 };
    long y[3] = { 0xA1, 0xA1, 0x8C };
    long h[3] = { 0x29, 0x29, 0x54 };
    RECT r;
    int j;
    int v;
    int g;
    int arriba;
    int abajo;

    r.x = 0x300;
    r.y = 0xFC;
    r.w = 0x100;
    r.h = 1;
    if (count < 3) {
        n = count;
    }
    for (j = start; i < n; i++, j++) {
        if (j > count - 1) {
            j = 0;
        }
        v = Inventario_LeeLista(k, j);
        Inventario_SubeImagen(&g_inv_objetos_fichas[v], g_inv_objetos_pixeles);
        g_poli_objeto.u0 = 0;
        g_poli_objeto.v0 = 0;
        g_poli_objeto.u1 = 0x28;
        g_poli_objeto.v1 = 0;
        g_poli_objeto.u2 = 0;
        g_poli_objeto.v2 = h[k] - 1;
        g_poli_objeto.u3 = 0x28;
        g_poli_objeto.v3 = h[k] - 1;
        g_poli_objeto.x0 = x[i];
        g_poli_objeto.y0 = y[k];
        g_poli_objeto.x1 = x[i] + 0x29;
        g_poli_objeto.y1 = y[k];
        g_poli_objeto.x2 = x[i];
        g_poli_objeto.y2 = y[k] + h[k];
        g_poli_objeto.x3 = x[i] + 0x29;
        g_poli_objeto.y3 = y[k] + h[k];
        if (i == sel) {
            g_lista_elegido[k] = v;
            g = 0;
        } else {
            g = 1;
        }
        Paleta_SubeRGB(&r, g_inv_objetos_fichas[v].paleta, g);
        DrawPrim(&g_poli_objeto);
        arriba = start > 0;
        abajo = count - 3 > start;
        if (k == LISTA_OBJETOS) {
            Inventario_DibujaCantidad(i, g_hechizo_cargas[v]);
        }
        Inventario_DibujaFlechas(i, arriba, abajo);
    }
}
