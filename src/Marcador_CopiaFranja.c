#include "variables.h"

/* 0x8003A5F0: copia la franja derecha (x 240 a 319) de la pantalla que se ve a
 * la zona de dibujo actual. */
void Marcador_CopiaFranja(void)
{
    RECT rect;

    rect.x = g_bufer->disp.disp.x + 240;
    rect.y = g_bufer->disp.disp.y;
    rect.w = 80;
    rect.h = 240;
    MoveImage(&rect, g_bufer->draw.clip.x + 240, g_bufer->draw.clip.y);
    DrawSync(0);
}
