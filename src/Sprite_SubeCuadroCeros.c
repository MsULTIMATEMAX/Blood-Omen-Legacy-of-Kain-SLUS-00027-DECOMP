#include "variables.h"

/* 0x8004B1F4: como Sprite_SubeCuadro, pero solo el 0 va seguido de cuantos hay (el
 * 0xFF es un byte normal): descomprime el cuadro f de src en g_bufer_trabajo y lo sube
 * a la VRAM en (0x340, 0). */
void Sprite_SubeCuadroCeros(unsigned char *src, FichaCuadro *f, int a, int b)
{
    RECT r;
    int i = 0;
    int total;
    unsigned char v;
    int c;

    src += f->pos;
    if (b) {
        total = f->ancho * f->alto;
    } else {
        total = f->ancho * f->alto >> 1;
    }
    while (i < total) {
        v = *src;
        if (v != 0) {
            g_bufer_trabajo[i++] = v;
        } else {
            RELLENA(&g_bufer_trabajo[i], 0, c = *++src)
            i += c;
        }
        src++;
    }
    r.x = 0x340;
    r.y = 0;
    if (b) {
        r.w = f->ancho >> 1;
    } else {
        r.w = f->ancho >> 2;
    }
    r.h = f->alto;
    LoadImage(&r, (unsigned long *)g_bufer_trabajo);
    DrawSync(0);
}
