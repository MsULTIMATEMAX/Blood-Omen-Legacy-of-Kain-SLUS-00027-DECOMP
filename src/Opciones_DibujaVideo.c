#include "funciones.h"

/* 0x8005CFDC: sube la imagen actual de g_videos_fichas (indice g_opcion_video), carga
 * su paleta en la fila de VRAM (0x300, 0xE1) con Paleta_SubeRGB y dibuja
 * g_sprite_video, con su pagina de textura (g_inv_modos[4]). */
void Opciones_DibujaVideo(void)
{
    RECT r;

    r.x = 0x300;
    r.y = 0xE1;
    r.w = 0x100;
    r.h = 1;
    Inventario_SubeImagen(&g_videos_fichas[g_opcion_video], g_videos_pixeles);
    Paleta_SubeRGB(&r, g_videos_fichas[g_opcion_video].paleta, 0);
    DrawPrim(&g_inv_modos[4]);
    DrawPrim(&g_sprite_video);
}
