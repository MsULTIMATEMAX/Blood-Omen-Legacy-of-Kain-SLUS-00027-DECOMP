/* 0x8003BE60-0x8003C054: la pieza de arriba del marcador: los golpes seguidos y la sangre. */
#include "funciones.h"

/* 0x8003BE60: dibuja los golpes seguidos (el SPRT g_sprite_golpes) con el tamano de su
 * cuadro actual. Si se estan animando, pone antes su pagina de textura. */
inline void Marcador_DibujaGolpes(void)
{
    FichaCuadro *e;
    int w;
    int h;

    e = &g_parte_fichas[PARTE_GOLPES][g_parte_orden[PARTE_GOLPES][g_parte_paso[PARTE_GOLPES]]];
    h = e->alto;
    w = e->ancho;
    g_sprite_golpes.w = w;
    g_sprite_golpes.h = h;
    if (g_parte_anima[PARTE_GOLPES]) {
        DrawPrim(&g_marcador_modos[1]);
    }
    DrawPrim(&g_sprite_golpes);
}

/* 0x8003BEEC: antes de dibujar la sangre que cae: la borra de donde estaba, si no
 * llego a la barra (Marcador_BorraSangre), sube otra vez el cuadro de los golpes y
 * los dibuja, repinta la marca de vida maxima y sube el cuadro de la sangre. */
void Marcador_PreparaSangre(void)
{
    if (g_sangre_y + 0x25 < 0xE4 - g_barra_vida_hecha) {
        DrawPrim(&g_marcador_modos[0]);
        Marcador_BorraSangre();
        g_sangre_borrada = 1;
    }
    Sprite_SubeCuadroSprt(g_parte_sprite[PARTE_GOLPES], g_parte_orden[PARTE_GOLPES][g_parte_paso[PARTE_GOLPES]],
                          g_parte_fichas[PARTE_GOLPES], g_parte_pixeles[PARTE_GOLPES]);
    DrawPrim(&g_marcador_modos[1]);
    Marcador_DibujaGolpes();
    DrawPrim(&g_marcador_modos[2]);
    Marcador_PintaVidaMax();
    Sprite_SubeCuadroSprt(g_parte_sprite[PARTE_SANGRE], g_parte_orden[PARTE_SANGRE][g_parte_paso[PARTE_SANGRE]],
                          g_parte_fichas[PARTE_SANGRE], g_parte_pixeles[PARTE_SANGRE]);
    DrawPrim(&g_marcador_modos[1]);
}
