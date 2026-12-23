/* 0x8005AA68-0x8005AC3C: el descompresor LZSS de los mapas .CMP y otros archivos
 * (docs/MAPAS.md). */
#include "funciones.h"

/* 0x8005AA68: siguiente byte de los datos, o -1 si ya se han leido size (cuenta los
 * leidos en *count). Va en linea dentro de Lzss_Descomprime. */
inline int Lzss_LeeByte(unsigned char *p, int size, int *count)
{
    if (++*count > size) {
        return -1;
    }
    return *p;
}

/* 0x8005AA90: descomprime size bytes de src en dst. Es el LZSS clasico de Haruhiko Okumura: una
 * ventana de 4096 bytes llena de espacios al empezar, que se escribe desde 0xFEE, y un byte de
 * banderas por cada 8 operaciones (1, un byte tal cual; 0, una referencia con 12 bits de posicion
 * y 4 de longitud + 2). */
void Lzss_Descomprime(unsigned char *src, int size, unsigned char *dst)
{
    int count;
    int i, j, k, r, c;
    unsigned int flags;

    count = 0;
    for (i = 0; i < 0xFEE; i++) {
        g_lzss_ventana[i] = ' ';
    }
    r = 0xFEE;
    flags = 0;
    for (;;) {
        if (((flags >>= 1) & 0x100) == 0) {
            c = Lzss_LeeByte(src++, size, &count);
            if (c == -1) {
                break;
            }
            flags = c | 0xFF00; /* el bit 8 marca cuando hay que leer banderas nuevas */
        }
        if (flags & 1) {
            c = Lzss_LeeByte(src++, size, &count);
            if (c == -1) {
                break;
            }
            *dst++ = c;
            g_lzss_ventana[r++] = c;
            r &= 0xFFF;
        } else {
            i = Lzss_LeeByte(src++, size, &count);
            if (i == -1) {
                break;
            }
            j = Lzss_LeeByte(src++, size, &count);
            if (j == -1) {
                break;
            }
            i |= (j & 0xF0) << 4;
            j = (j & 0x0F) + 2;
            for (k = 0; k <= j; k++) {
                c = g_lzss_ventana[(i + k) & 0xFFF];
                *dst = c;
                dst++;
                g_lzss_ventana[r++] = c;
                r &= 0xFFF;
            }
        }
    }
}
