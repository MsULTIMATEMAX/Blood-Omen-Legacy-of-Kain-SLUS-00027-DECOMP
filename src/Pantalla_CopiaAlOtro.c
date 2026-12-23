#include "variables.h"

/* 0x800423F4: copia en VRAM el area de dibujo actual (320x240) al otro bufer:
 * cambia de bufer, aplica su entorno, mueve la imagen, espera, y vuelve al
 * bufer original. */
void Pantalla_CopiaAlOtro(void)
{
    RECT r;

    r.x = g_bufer->draw.clip.x;
    r.y = g_bufer->draw.clip.y;
    r.w = 0x140;
    r.h = 0xF0;
    g_bufer = (g_bufer == g_buferes) ? &g_buferes[1] : g_buferes;
    PutDrawEnv(&g_bufer->draw);
    MoveImage(&r, g_bufer->draw.clip.x, g_bufer->draw.clip.y);
    DrawSync(0);
    g_bufer = (g_bufer == g_buferes) ? &g_buferes[1] : g_buferes;
    PutDrawEnv(&g_bufer->draw);
}
