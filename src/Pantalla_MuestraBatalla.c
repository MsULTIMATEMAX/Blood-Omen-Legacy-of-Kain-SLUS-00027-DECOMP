#include "funciones.h"

/* 0x80041B6C: carga BATTLE0n.TIM (n = g_batalla_imagen) de PILL.BIG en g_imagen_pantalla,
 * la copia a la VRAM en la zona de dibujo del bufer activo (320 x 240),
 * cambia de bufer y muestra el otro. Con n = 6 deja a 0 g_batalla_modo,
 * g_batalla_imagen y D_800A7C61. */
void Pantalla_MuestraBatalla(void)
{
    char nombre[13] = "BATTLE00.TIM";

    nombre[7] = g_batalla_imagen + '0';
    Imagen_Lee(&g_imagen_pantalla, nombre);
    g_imagen_pantalla.rect.x = g_bufer->draw.clip.x;
    g_imagen_pantalla.rect.y = g_bufer->draw.clip.y;
    g_imagen_pantalla.rect.w = 0x140;
    g_imagen_pantalla.rect.h = 0xF0;
    LoadImage(&g_imagen_pantalla.rect, g_imagen_pantalla.pixeles);
    DrawSync(0);
    g_bufer = (g_bufer == g_buferes) ? &g_buferes[1] : g_buferes;
    PutDispEnv(&g_bufer->disp);
    if (g_batalla_imagen == 6) {
        g_batalla_modo = 0;
        g_batalla_imagen = 0;
        D_800A7C61 = 0;
    }
}
