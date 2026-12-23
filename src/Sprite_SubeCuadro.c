#include "variables.h"

/* 0x8004B36C: descomprime el cuadro f de src en g_bufer_trabajo y lo sube a la VRAM en
 * (0x340, 0). Un byte distinto de 0 y 0xFF se copia tal cual; un 0 o un 0xFF va
 * seguido de c y deja c bytes iguales. Rellena de 4 en 4 bytes, con los sueltos
 * antes y despues. Con b los pixeles son de 8 bits y sin el de 4; a no se usa. */
void Sprite_SubeCuadro(unsigned char *src, FichaCuadro *f, int a, int b)
{
    RECT r;
    int i = 0;
    int total;
    unsigned char v;
    unsigned char relleno;
    int c;

    src += f->pos;
    if (b) {
        total = f->ancho * f->alto;
    } else {
        total = f->ancho * f->alto >> 1;
    }
    while (i < total) {
        v = *src;
        relleno = v;
        if (v != 0 && v != 0xFF) {
            g_bufer_trabajo[i++] = v;
        } else if (relleno == 0) {
            RELLENA(&g_bufer_trabajo[i], 0, c = *++src)
            i += c;
        } else {
            RELLENA(&g_bufer_trabajo[i], -1, c = *++src)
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
