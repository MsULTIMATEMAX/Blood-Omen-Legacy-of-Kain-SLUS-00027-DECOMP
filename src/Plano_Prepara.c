#include "funciones.h"

/* 0x800412D0: prepara el mapa: pone a -1 g_plano_kain_x, g_plano_kain_y, g_plano_centro_x
 * y g_plano_centro_y, carga MAPNEW0.TIM en la VRAM en (0, 0x100) (500 x 200) y
 * MAPNEW1.TIM en (0x200, 0x100) (500 x 250), llama a Plano_TapaDesconocidas, lee
 * MAPGLOW.SDT (Sprite_CargaEntero), aplica la fila de paleta (0x300, 0xD3) con
 * Paleta_Sube y guarda sus 8 primeros colores en g_plano_paleta. */
void Plano_Prepara(void)
{
    RECT r;
    RECT r2;

    g_plano_kain_x = -1;
    g_plano_kain_y = -1;
    g_plano_centro_x = -1;
    g_plano_centro_y = -1;
    Imagen_Lee(&g_imagen_pantalla, "MAPNEW0.TIM");
    g_imagen_pantalla.rect.x = 0;
    g_imagen_pantalla.rect.y = 0x100;
    g_imagen_pantalla.rect.w = 0x1F4;
    g_imagen_pantalla.rect.h = 0xC8;
    LoadImage(&g_imagen_pantalla.rect, g_imagen_pantalla.pixeles);
    DrawSync(0);
    Imagen_Lee(&g_imagen_pantalla, "MAPNEW1.TIM");
    g_imagen_pantalla.rect.x = 0x200;
    g_imagen_pantalla.rect.y = 0x100;
    g_imagen_pantalla.rect.w = 0x1F4;
    g_imagen_pantalla.rect.h = 0xFA;
    LoadImage(&g_imagen_pantalla.rect, g_imagen_pantalla.pixeles);
    DrawSync(0);
    Plano_TapaDesconocidas();
    Sprite_CargaEntero("MAPGLOW.SDT", g_plano_fichas, g_plano_pixeles);
    r.x = 0x300;
    r.y = 0xD3;
    r.w = 0x100;
    r.h = 1;
    Paleta_Sube(&r);
    r2.x = 0x300;
    r2.y = 0xD3;
    r2.w = 8;
    r2.h = 1;
    StoreImage(&r2, (unsigned long *)&g_plano_paleta);
    DrawSync(0);
}
