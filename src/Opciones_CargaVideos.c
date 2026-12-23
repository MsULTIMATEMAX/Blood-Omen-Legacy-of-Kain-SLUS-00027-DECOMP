#include "funciones.h"

/* 0x8005CE74: lee VIDEOS.SDP (Sprite_CargaConPaletas), prepara el POLY_FT4
 * g_sprite_video (clut 0x3870) y carga HIVIDEO.TIM en la VRAM en (0x140, 0x100) y
 * LOVIDEO.TIM en (0, 0x100), 320 x 240 cada una; luego copia esta ultima a la
 * zona de dibujo del bufer activo. */
void Opciones_CargaVideos(void)
{
    Sprite_CargaConPaletas("VIDEOS.SDP", g_videos_fichas, g_videos_pixeles);
    g_sprite_video.clut = 0x3870;
    Poligono_IniciaSprt(&g_sprite_video, 0, 1, 0, 0, 0x25, 0x2F, 0xB2, 0x85);
    Imagen_Lee(&g_imagen_pantalla, "HIVIDEO.TIM");
    g_imagen_pantalla.rect.x = 0x140;
    g_imagen_pantalla.rect.y = 0x100;
    g_imagen_pantalla.rect.w = 0x140;
    g_imagen_pantalla.rect.h = 0xF0;
    LoadImage(&g_imagen_pantalla.rect, g_imagen_pantalla.pixeles);
    DrawSync(0);
    Imagen_Lee(&g_imagen_pantalla, "LOVIDEO.TIM");
    g_imagen_pantalla.rect.x = 0;
    g_imagen_pantalla.rect.y = 0x100;
    g_imagen_pantalla.rect.w = 0x140;
    g_imagen_pantalla.rect.h = 0xF0;
    LoadImage(&g_imagen_pantalla.rect, g_imagen_pantalla.pixeles);
    DrawSync(0);
    MoveImage(&g_imagen_pantalla.rect, g_bufer->draw.clip.x, g_bufer->draw.clip.y);
    DrawSync(0);
}
