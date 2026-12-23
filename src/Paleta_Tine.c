#include "funciones.h"

/* 0x8003C5CC: copia a g_paleta_trabajo los n colores de pal, segun modo:
 * - TINTE_NINGUNO: tal cual.
 * - TINTE_VERDE: quita al rojo, y suma al verde, el k por ciento de lo que se diferencian.
 * - TINTE_NEGRO: los tres componentes valen el rojo entre 8 (un gris muy oscuro).
 * Los dos ultimos conservan el bit 15 de cada color. */
void Paleta_Tine(unsigned short *pal, short n, short modo, short k)
{
    int i;
    short rs = 0;
    short gs = 5;
    short bs = 10;

    if (modo == TINTE_NINGUNO) {
        for (i = 0; i < n; i++) {
            g_paleta_trabajo[i] = pal[i];
        }
    } else {
        switch (modo) {
        case TINTE_VERDE:
            for (i = 0; i < n; i++, pal++) {
                short r, g, b;
                int d;
                short c;

                c = *pal;
                r = (c >> rs) & 0x1F;
                g = (c >> gs) & 0x1F;
                d = (r - g) * 8;
                r <<= 3;
                g <<= 3;
                b = (c >> bs) & 0x1F;
                c &= ~0x7FFF;
                d = abs(d) * k / 100;
                r -= d;
                g += d;
                c |= b << bs;
                c |= (g >> 3) << gs;
                c |= (r >> 3) << rs;
                g_paleta_trabajo[i] = c;
            }
            break;
        case TINTE_NEGRO:
            for (i = 0; i < n; i++, pal++) {
                short c, gris;

                c = *pal;
                gris = (c & 0x1F) >> 3;
                g_paleta_trabajo[i] = (c & 0x8000) | (gris << 10) | (gris << 5) | gris;
            }
            break;
        }
    }
}
