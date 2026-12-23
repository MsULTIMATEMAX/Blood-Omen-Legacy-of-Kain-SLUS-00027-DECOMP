#include "funciones.h"

/* 0x8005D4B8: lee de PILL.BIG la imagen HICONFIG.TIM y la sube a la VRAM en
 * (0x140, 0x100); despues LOCONFIG.TIM en (0, 0x100). Las dos de 320x240. */
void Opciones_CargaBotones(void)
{
    Imagen_Lee(&g_imagen_pantalla, "HICONFIG.TIM");
    g_imagen_pantalla.rect.x = 0x140;
    g_imagen_pantalla.rect.y = 0x100;
    g_imagen_pantalla.rect.w = 0x140;
    g_imagen_pantalla.rect.h = 0xF0;
    LoadImage(&g_imagen_pantalla.rect, g_imagen_pantalla.pixeles);
    DrawSync(0);
    Imagen_Lee(&g_imagen_pantalla, "LOCONFIG.TIM");
    g_imagen_pantalla.rect.x = 0;
    g_imagen_pantalla.rect.y = 0x100;
    g_imagen_pantalla.rect.w = 0x140;
    g_imagen_pantalla.rect.h = 0xF0;
    LoadImage(&g_imagen_pantalla.rect, g_imagen_pantalla.pixeles);
    DrawSync(0);
}
