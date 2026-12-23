#include "funciones.h"

/* 0x8006E514: lee de PILL.BIG la imagen PRESTIGE.TIM y la sube a la VRAM en
 * (0, 0x100), 256x176; despues lee STATUS.TIM y la sube en (0x140, 0x100),
 * 320x240. */
void Resultados_Carga(void)
{
    Imagen_Lee(&g_imagen_pantalla, "PRESTIGE.TIM");
    g_imagen_pantalla.rect.x = 0;
    g_imagen_pantalla.rect.y = 0x100;
    g_imagen_pantalla.rect.w = 0x100;
    g_imagen_pantalla.rect.h = 0xB0;
    LoadImage(&g_imagen_pantalla.rect, g_imagen_pantalla.pixeles);
    DrawSync(0);
    Imagen_Lee(&g_imagen_pantalla, "STATUS.TIM");
    g_imagen_pantalla.rect.x = 0x140;
    g_imagen_pantalla.rect.y = 0x100;
    g_imagen_pantalla.rect.w = 0x140;
    g_imagen_pantalla.rect.h = 0xF0;
    LoadImage(&g_imagen_pantalla.rect, g_imagen_pantalla.pixeles);
    DrawSync(0);
}
