#include "funciones.h"

/* 0x8001463C: muestra la pantalla fija n (FIJA_; docs/SPRITES.md). La lee de PILL.BIG y la sube a
 * la VRAM en (0, 0), 480x240. Con otro n sube la que ya habia. */
void Pantalla_MuestraFija(int n)
{
    switch (n) {
    case FIJA_ATRACTNS:
        Imagen_Lee(&g_imagen_pantalla, "ATRACTNS.TIM");
        break;
    case FIJA_FEATURE:
        Imagen_Lee(&g_imagen_pantalla, "FEATURE.TIM");
        break;
    case FIJA_CONCEPT:
        Imagen_Lee(&g_imagen_pantalla, "CONCEPT.TIM");
        break;
    case FIJA_KAINLOG2:
        Imagen_Lee(&g_imagen_pantalla, "KAINLOG2.TIM");
        break;
    }
    PutDispEnv(&g_pantalla_24);
    g_imagen_pantalla.rect.x = 0;
    g_imagen_pantalla.rect.y = 0;
    g_imagen_pantalla.rect.w = 480;
    g_imagen_pantalla.rect.h = 240;
    LoadImage(&g_imagen_pantalla.rect, g_imagen_pantalla.pixeles);
    DrawSync(0);
}
