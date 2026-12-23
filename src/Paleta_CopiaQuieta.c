#include "variables.h"

/* 0x8003A018: copia en la VRAM la fila de paleta (768, 223), 256 colores, a
 * (768, 230). */
void Paleta_CopiaQuieta(void)
{
    RECT rect;

    rect.x = 0x300;
    rect.y = 0xDF;
    rect.w = 0x100;
    rect.h = 1;
    MoveImage(&rect, 0x300, 0xE6);
    DrawSync(0);
}
