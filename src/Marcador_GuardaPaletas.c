#include "variables.h"

/* 0x8003C50C: guarda en memoria tres filas de VRAM: (0x380, 0xDF) de 16 pixeles
 * en g_paleta_vida, (0x320, 0xE3) de 32 en g_paleta_salpicadura y (0x39D, 0xE4)
 * de 99 en g_paleta_sangre. */
void Marcador_GuardaPaletas(void)
{
    RECT r;

    r.x = 0x380;
    r.y = 0xDF;
    r.w = 0x10;
    r.h = 1;
    StoreImage(&r, (unsigned long *)g_paleta_vida);
    DrawSync(0);
    r.x = 0x320;
    r.y = 0xE3;
    r.w = 0x20;
    r.h = 1;
    StoreImage(&r, (unsigned long *)g_paleta_salpicadura);
    DrawSync(0);
    r.x = 0x39D;
    r.y = 0xE4;
    r.w = 0x63;
    r.h = 1;
    StoreImage(&r, (unsigned long *)g_paleta_sangre);
    DrawSync(0);
}
