#include "funciones.h"

/* 0x8003C214: coloca el sprite g_sprite_sangre de la barra en (g_sangre_x + 0xF0, g_sangre_y +
 * 0x1D) con g_sangre_ancho x g_sangre_alto. Si la barra pasa de 0xE4 - g_barra_vida_max_hecha la
 * recorta (g_sangre_alto) o calcula cuanto sobra (s), y puede poner g_sangre_llega. Cuando
 * g_barra_vida_hecha llega a g_barra_vida_tope - 3 marca g_parte_anima[2] y CAMBIO_SALPICADURA en
 * g_marcador_cambios. Dibuja g_marcador_modos[1], el sprite si cabe y, si sobra algo
 * (g_sangre_dentro), llama a Marcador_DibujaSangreDentro. */
void Marcador_ColocaSangre(void)
{
    int s;
    int a;

    g_sangre_dentro = 0;
    g_sprite_sangre.x0 = g_sangre_x + 0xF0;
    g_sprite_sangre.y0 = g_sangre_y + 0x1D;
    s = 0;
    a = g_sangre_alto;
    if (g_sangre_y + 0x25 + a >= 0xE4 - g_barra_vida_max_hecha) {
        if (g_sangre_y + 0x25 < 0xE4 - g_barra_vida_max_hecha) {
            if (g_sangre_y + 0x25 + a >= 0xE4 - g_barra_vida_hecha) {
                g_sangre_llega = 1;
            }
            g_sangre_alto = 0xBF - g_sangre_y - g_barra_vida_max_hecha;
            s = a - g_sangre_alto;
        } else {
            s = 0xBF - g_barra_vida_hecha - g_sangre_y;
            if (s < a) {
                g_sangre_llega = 1;
            }
        }
        if (g_barra_vida_hecha == g_barra_vida_tope - 3 && g_parte_anima[PARTE_SALPICADURA] == 0) {
            g_parte_anima[PARTE_SALPICADURA] = 1;
            g_parte_paso[PARTE_SALPICADURA] = 0;
            g_marcador_cambios |= CAMBIO_SALPICADURA;
        }
        if (g_barra_vida_hecha > g_barra_vida_max_hecha) {
            s = 0;
        }
        if (s > 0) {
            g_sangre_dentro = 1;
        }
    }
    g_sprite_sangre.w = g_sangre_ancho;
    g_sprite_sangre.h = g_sangre_alto;
    g_sprite_sangre.u0 = 0;
    g_sprite_sangre.v0 = 0;
    DrawPrim(&g_marcador_modos[1]);
    if (g_sangre_y + 0x25 < 0xE4 - g_barra_vida_max_hecha) {
        DrawPrim(&g_sprite_sangre);
    }
    if (g_sangre_dentro != 0) {
        Marcador_DibujaSangreDentro(s);
    }
}
