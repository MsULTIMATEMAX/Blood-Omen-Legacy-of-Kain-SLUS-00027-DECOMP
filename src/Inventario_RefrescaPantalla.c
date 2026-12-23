#include "funciones.h"

/* Zona de la VRAM de la primera imagen de GAME/VORTTIM.ALL. */
#define FONDO g_inv_fondo.rect

/* 0x8001DF7C: refresca la pantalla del menu: mientras g_inventario_kain sea 2 o mas lo
 * descuenta (con 3 llama a Audio_Detiene y Inventario_DibujaKain(0); si no,
 * copia una franja de 123 x 240 de la pantalla visible a la de dibujo). Las dos
 * primeras veces (g_inventario_fondos) copia el fondo de 320 x 240 desde (0, 0x100) y
 * luego solo la parte (0x80, 0x100) de 192 x 132. Despues dibuja los iconos
 * (Inventario_DibujaElegido, Inventario_AnimaIconos, Inventario_DibujaIconos) y
 * cambia de bufer. */
void Inventario_RefrescaPantalla(void)
{
    RECT r;

    if (g_inventario_kain >= 2) {
        if (g_inventario_kain == 3) {
            Audio_Detiene();
            Inventario_DibujaKain(0);
        } else {
            r.x = g_bufer->disp.disp.x;
            r.y = g_bufer->disp.disp.y;
            r.w = 0x7B;
            r.h = 0xF0;
            MoveImage(&r, g_bufer->draw.clip.x, g_bufer->draw.clip.y);
            DrawSync(0);
        }
        g_inventario_kain--;
    }
    if (g_inventario_fondos < 2) {
        FONDO.x = 0;
        FONDO.y = 0x100;
        FONDO.w = 0x140;
        FONDO.h = 0xF0;
        MoveImage(&FONDO, g_bufer->draw.clip.x, g_bufer->draw.clip.y);
        DrawSync(0);
        g_inventario_fondos++;
        if (g_inventario_fondos == 2) {
            FONDO.x = 0x80;
            FONDO.y = 0x100;
            FONDO.w = 0xC0;
            FONDO.h = 0x84;
        }
    } else {
        MoveImage(&FONDO, g_bufer->draw.clip.x + 0x80, g_bufer->draw.clip.y);
        DrawSync(0);
    }
    Inventario_DibujaElegido();
    Inventario_AnimaIconos();
    Inventario_DibujaIconos(g_inventario_icono);
    Pantalla_CambiaBufer();
}
