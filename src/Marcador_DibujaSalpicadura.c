#include "funciones.h"

/* 0x8003B3BC: dibuja el sprite g_sprite_salpicadura segun su entrada de
 * *g_parte_fichas[2] y guarda su ajuste y su alto en g_salpicadura_y y
 * g_salpicadura_alto. Antes repinta con g_sprite_fondo y g_sprite_barra la zona
 * que ocupaba (si g_salpicadura_y no es negativo) y, si es el ultimo paso,
 * tambien la nueva. */
void Marcador_DibujaSalpicadura(void)
{
    int x;
    int y;
    int alto;
    int ancho;
    FichaCuadro *e;

    e = &g_parte_fichas[PARTE_SALPICADURA][g_parte_orden[PARTE_SALPICADURA][g_parte_paso[PARTE_SALPICADURA]]];
    x = e->x;
    y = e->y;
    alto = e->alto;
    ancho = e->ancho;
    if (g_salpicadura_y >= 0) {
        if (g_sangre_borrada == 0) {
            g_sprite_fondo.x0 = 0xF3;
            g_sprite_fondo.w = 0x15;
            g_sprite_fondo.u0 = 0;
            g_sprite_fondo.y0 = 0xDD - g_barra_vida_hecha + g_salpicadura_y;
            g_sprite_fondo.v0 = g_salpicadura_y - (g_barra_vida_hecha + 0x48);
            g_sprite_fondo.h = g_salpicadura_alto;
            DrawPrim(&g_marcador_modos[0]);
            DrawPrim(&g_sprite_fondo);
        } else {
            g_sangre_borrada = 0;
        }
        if (g_salpicadura_y + g_salpicadura_alto >= 0x11) {
            g_sprite_barra.x0 = 0xF8;
            g_sprite_barra.w = 0xD;
            g_sprite_barra.h = g_salpicadura_y + g_salpicadura_alto - 6;
            g_sprite_barra.u0 = 0;
            g_sprite_barra.y0 = 0xE4 - g_barra_vida_hecha;
            g_sprite_barra.v0 = 0xA0 - g_barra_vida_hecha;
            DrawPrim(&g_marcador_modos[2]);
            DrawPrim(&g_sprite_barra);
        }
    }
    if (g_salpicadura_y + g_salpicadura_alto < 0x11) {
        DrawPrim(&g_marcador_modos[2]);
    }
    Marcador_DibujaTapa();
    g_salpicadura_y = y;
    g_salpicadura_alto = alto;
    g_sprite_salpicadura.x0 = x + 0xF5;
    g_sprite_salpicadura.w = ancho;
    g_sprite_salpicadura.h = alto;
    g_sprite_salpicadura.y0 = 0xDD - g_barra_vida_hecha + y;
    DrawPrim(&g_marcador_modos[1]);
    DrawPrim(&g_sprite_salpicadura);
    if (g_parte_orden[PARTE_SALPICADURA][g_parte_paso[PARTE_SALPICADURA]]
        == g_parte_orden[PARTE_SALPICADURA][g_parte_fin[PARTE_SALPICADURA]]) {
        g_sprite_fondo.x0 = 0xF3;
        g_sprite_fondo.w = 0x15;
        g_sprite_fondo.u0 = 0;
        g_sprite_fondo.y0 = 0xDD - g_barra_vida_hecha + g_salpicadura_y;
        g_sprite_fondo.v0 = g_salpicadura_y - (g_barra_vida_hecha + 0x48);
        g_sprite_fondo.h = g_salpicadura_alto;
        DrawPrim(&g_marcador_modos[0]);
        DrawPrim(&g_sprite_fondo);
        g_sprite_barra.x0 = 0xF8;
        g_sprite_barra.w = 0xD;
        g_sprite_barra.u0 = 0;
        g_sprite_barra.y0 = 0xE4 - g_barra_vida_hecha;
        g_sprite_barra.v0 = 0xA0 - g_barra_vida_hecha;
        g_sprite_barra.h = g_salpicadura_y + g_salpicadura_alto - 6;
        DrawPrim(&g_marcador_modos[2]);
        DrawPrim(&g_sprite_barra);
        Marcador_DibujaTapa();
    }
}
