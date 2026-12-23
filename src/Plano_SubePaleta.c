#include "variables.h"

/* 0x80042800: sube a la VRAM en (0x300, 0xD3) la paleta de 8 colores
 * g_plano_paleta; sin el flag, con rojo y azul intercambiados en los colores 1 y
 * 2. */
void Plano_SubePaleta(unsigned char flag)
{
    RECT r;
    Paleta8 p;
    short a;
    short b;

    r.x = 0x300;
    r.y = 0xD3;
    r.w = 8;
    r.h = 1;
    p = g_plano_paleta;
    if (flag == 0) {
        a = g_plano_paleta.c[1];
        b = g_plano_paleta.c[2];
        p.c[1] = ((a & 0x1F) << 10) | (a & 0x3E0) | ((a & 0x7C00) >> 10) | (a & 0x8000);
        p.c[2] = ((b & 0x1F) << 10) | (b & 0x3E0) | ((b & 0x7C00) >> 10) | (b & 0x8000);
        LoadImage(&r, (unsigned long *)&p);
    } else {
        LoadImage(&r, (unsigned long *)&p);
    }
    DrawSync(0);
}
