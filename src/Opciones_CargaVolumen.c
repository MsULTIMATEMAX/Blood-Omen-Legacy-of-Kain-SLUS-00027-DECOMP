#include "funciones.h"

/* 0x8005C4D8: como Opciones_CargaMenu (imagen HIVOLUME.TIM en (0x140, 0x100) y
 * LOVOLUME.TIM en (0, 0x100), 320x240) y al final copia esa zona a la esquina
 * del area de dibujo activa. */
void Opciones_CargaVolumen(void)
{
    Imagen_Lee(&g_imagen_pantalla, "HIVOLUME.TIM");
    g_imagen_pantalla.rect.x = 0x140;
    g_imagen_pantalla.rect.y = 0x100;
    g_imagen_pantalla.rect.w = 0x140;
    g_imagen_pantalla.rect.h = 0xF0;
    LoadImage(&g_imagen_pantalla.rect, g_imagen_pantalla.pixeles);
    DrawSync(0);
    Imagen_Lee(&g_imagen_pantalla, "LOVOLUME.TIM");
    g_imagen_pantalla.rect.x = 0;
    g_imagen_pantalla.rect.y = 0x100;
    g_imagen_pantalla.rect.w = 0x140;
    g_imagen_pantalla.rect.h = 0xF0;
    LoadImage(&g_imagen_pantalla.rect, g_imagen_pantalla.pixeles);
    DrawSync(0);
    MoveImage(&g_imagen_pantalla.rect, g_bufer->draw.clip.x, g_bufer->draw.clip.y);
    DrawSync(0);
}
