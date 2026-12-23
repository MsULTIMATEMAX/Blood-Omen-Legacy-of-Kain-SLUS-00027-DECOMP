#include "funciones.h"

/* 0x8003AF84: vuelve a dibujar una parte del marcador (con la entrada 3 en
 * adelante de Marcador_AnimaPartes): el sprite g_sprite_tramo con el tamano y
 * el ajuste de su entrada de *g_parte_fichas[3]. En los ultimos 11 pasos
 * (antes) y al terminar (despues) repinta el fondo g_sprite_fondo, las
 * g_barra_energia_max_hecha marcas (alturas en g_tramos_y y g_tramos_alto) y la
 * barra g_sprite_barra de alto g_barra_energia_hecha. Acaba con
 * Marcador_DibujaPieEnergia y una linea vertical negra de 2 pixeles. */
void Marcador_DibujaTramo(void)
{
    TILE t;
    int i;
    int x;
    int y;
    int alto;
    int ancho;
    FichaCuadro *e;

    e = &g_parte_fichas[PARTE_TRAMO][g_parte_orden[PARTE_TRAMO][g_parte_paso[PARTE_TRAMO + g_tramo_energia]]];
    x = e->x;
    y = e->y;
    alto = e->alto;
    ancho = e->ancho;
    if (g_parte_fin[PARTE_TRAMO + g_tramo_energia] - 11 < g_parte_paso[PARTE_TRAMO + g_tramo_energia]) {
        g_sprite_fondo.x0 = 0x12A;
        g_sprite_fondo.y0 = 0x29;
        g_sprite_fondo.u0 = 0x2A;
        g_sprite_fondo.v0 = 0;
        g_sprite_fondo.w = 0x14;
        g_sprite_fondo.h = 0x92;
        DrawPrim(&g_marcador_modos[0]);
        DrawPrim(&g_sprite_fondo);
        for (i = 0; i < g_barra_energia_max_hecha; i++) {
            g_sprite_fondo.x0 = 0x12A;
            g_sprite_fondo.y0 = g_tramos_y[i] + 0x29;
            g_sprite_fondo.u0 = 0x16;
            g_sprite_fondo.v0 = g_tramos_y[i];
            g_sprite_fondo.w = 0x14;
            g_sprite_fondo.h = g_tramos_alto[i];
            DrawPrim(&g_sprite_fondo);
        }
        DrawPrim(&g_marcador_modos[2]);
        g_sprite_barra.w = 0x14;
        g_sprite_barra.h = g_barra_energia_hecha;
        g_sprite_barra.x0 = 0x131;
        g_sprite_barra.u0 = 0x1C;
        g_sprite_barra.y0 = 0xBB - g_barra_energia_hecha;
        g_sprite_barra.v0 = 0x89 - g_barra_energia_hecha;
        DrawPrim(&g_sprite_barra);
    }
    g_sprite_tramo.x0 = x + 0x12E;
    g_sprite_tramo.y0 = y + 0x2F;
    g_sprite_tramo.w = ancho;
    g_sprite_tramo.h = alto;
    DrawPrim(&g_marcador_modos[1]);
    DrawPrim(&g_sprite_tramo);
    if (g_parte_orden[PARTE_TRAMO][g_parte_paso[PARTE_TRAMO + g_tramo_energia]]
        == g_parte_orden[PARTE_TRAMO][g_parte_fin[PARTE_TRAMO + g_tramo_energia]]) {
        g_sprite_fondo.x0 = 0x12A;
        g_sprite_fondo.y0 = 0x29;
        g_sprite_fondo.u0 = 0x2A;
        g_sprite_fondo.v0 = 0;
        g_sprite_fondo.w = 0x14;
        g_sprite_fondo.h = 0x92;
        DrawPrim(&g_marcador_modos[0]);
        DrawPrim(&g_sprite_fondo);
        for (i = 0; i < g_barra_energia_max_hecha; i++) {
            g_sprite_fondo.x0 = 0x12A;
            g_sprite_fondo.y0 = g_tramos_y[i] + 0x29;
            g_sprite_fondo.u0 = 0x16;
            g_sprite_fondo.v0 = g_tramos_y[i];
            g_sprite_fondo.w = 0x14;
            g_sprite_fondo.h = g_tramos_alto[i];
            DrawPrim(&g_sprite_fondo);
        }
        DrawPrim(&g_marcador_modos[2]);
        g_sprite_barra.w = 0x14;
        g_sprite_barra.h = g_barra_energia_hecha;
        g_sprite_barra.x0 = 0x131;
        g_sprite_barra.u0 = 0x1C;
        g_sprite_barra.y0 = 0xBB - g_barra_energia_hecha;
        g_sprite_barra.v0 = 0x89 - g_barra_energia_hecha;
        DrawPrim(&g_sprite_barra);
    }
    Marcador_DibujaPieEnergia();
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
