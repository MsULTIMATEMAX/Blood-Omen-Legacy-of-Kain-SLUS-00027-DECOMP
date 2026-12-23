#include "funciones.h"

/* 0x800422F8: hace copias semitransparentes de 8 paletas de 256 colores: lee las
 * de las filas 0xC8 a 0xCF de la VRAM (x = 0x300), pone el bit 15 en todos sus
 * colores menos el primero y las carga en las filas 0xF1 a 0xF8. Guarda su CLUT
 * en g_paletas_mezcla. */
void Paleta_CopiaSemitransparentes(void)
{
    RECT r;
    RECT r2;
    short pal[256];
    int i;
    int j;

    for (i = 0; i < 8; i++) {
        r.x = 0x300;
        r.y = i + 0xC8;
        r.w = 0x100;
        r.h = 1;
        StoreImage(&r, (unsigned long *)pal);
        DrawSync(0);
        j = 1;
        do {
            pal[j] |= 0x8000;
            j++;
        } while (j < 0x100);
        r2.x = 0x300;
        r2.y = i + 0xF1;
        r2.w = 0x100;
        r2.h = 1;
        LoadImage(&r2, (unsigned long *)pal);
        DrawSync(0);
        g_paletas_mezcla[i] = getClut(0x300, i + 0xF1);
    }
}
