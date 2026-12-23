#include "variables.h"

/* 0x800424B0: copia la pantalla que se ve (320x240) a la zona de dibujo
 * actual. */
void Pantalla_CopiaVisible(void)
{
    RECT rect;

    rect.x = g_bufer->disp.disp.x;
    rect.y = g_bufer->disp.disp.y;
    rect.w = 320;
    rect.h = 240;
    MoveImage(&rect, g_bufer->draw.clip.x, g_bufer->draw.clip.y);
    DrawSync(0);
}
