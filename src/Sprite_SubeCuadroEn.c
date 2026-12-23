#include "funciones.h"

/* 0x8004B58C: descomprime el cuadro f de base (Sprite_DescomprimeCeros) en
 * g_bufer_trabajo y lo sube a la VRAM en (0x3C0 + x / 2, y) (4 bits por pixel). */
void Sprite_SubeCuadroEn(unsigned char *base, FichaCuadro *f, int x, int y)
{
    RECT rect;

    Sprite_DescomprimeCeros(base + f->pos, f->ancho * f->alto);
    rect.x = (x >> 1) + 0x3C0;
    rect.y = y;
    rect.w = f->ancho >> 1;
    rect.h = f->alto;
    LoadImage(&rect, (unsigned long *)g_bufer_trabajo);
    DrawSync(0);
}
