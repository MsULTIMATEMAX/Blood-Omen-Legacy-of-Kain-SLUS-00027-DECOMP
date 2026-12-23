#include "variables.h"

/* 0x8005D09C: copia en la VRAM el recuadro de 54 x 23 que hay en (98 + 320 x
 * g_videos_en_salir, 452) a (98, 196) dentro de la zona de dibujo actual. */
void Opciones_DibujaSalir(void)
{
    RECT rect;

    rect.x = g_videos_en_salir * 320 + 0x62;
    rect.y = 0x1C4;
    rect.w = 0x36;
    rect.h = 0x17;
    COPIA_AL_BUFER(&rect, 0x62, 0xC4);
    DrawSync(0);
}
