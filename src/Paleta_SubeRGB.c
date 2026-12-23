#include "variables.h"

/* 0x8001EEAC: pasa una paleta de 256 colores RGB (3 bytes cada uno) a 15 bits
 * y la carga con LoadClut en la esquina de rect. Si sepia no es 0, usa el gris
 * medio * 0.8 con +20 en verde y +30 en azul. Un color 0 (transparente) se
 * cambia por 0x421, salvo el primero. */
void Paleta_SubeRGB(RECT *rect, ColorRGB *paleta, int sepia)
{
    unsigned short clut[256];
    int i;
    short c;
    short g;
    short t;

    for (i = 0; i < 256; i++) {
        if (sepia) {
            t = paleta[i].b + paleta[i].g + paleta[i].r;
            g = t / 3;
            g = g * 80 / 100;
            c = (((g + 30) >> 3) << 10) + (((g + 20) >> 3) << 5) + (g >> 3);
        } else {
            c = ((paleta[i].b >> 3) << 10) + ((paleta[i].g >> 3) << 5) | (paleta[i].r >> 3);
        }
        if (c == 0 && i != 0) {
            c = 0x421;
        }
        clut[i] = c;
    }
    LoadClut((unsigned long *)clut, rect->x, rect->y);
}
