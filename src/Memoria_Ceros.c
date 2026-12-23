/* 0x800322E4-0x8003244C: borrar memoria y descomprimir ceros. */
#include "funciones.h"

/* 0x800322E4: pone a 0 n bytes desde p: byte a byte hasta alinear a 4, luego
 * de 4 en 4 y el resto byte a byte. Va en linea dentro de Sprite_DescomprimeCeros. */
inline void Memoria_Borra(void *destino, int n)
{
    unsigned char *p = destino;
    int k;
    int words;
    int i;
    int resto;

    k = (long)p & 3;
    if (k != 0) {
        k = 4 - k;
        n -= k;
        while (k--) {
            *p++ = 0;
        }
    }
    words = n >> 2;
    for (i = 0; i < words; i++) {
        *(long *)p = 0;
        p += 4;
    }
    resto = n & 3;
    if (resto != 0) {
        while (resto--) {
            *p++ = 0;
        }
    }
}

/* 0x80032370: descomprime en el mapa g_bufer_trabajo n bytes de src: un byte
 * distinto de 0 se copia tal cual; un 0 seguido de c deja c bytes a 0. */
void Sprite_DescomprimeCeros(unsigned char *src, int n)
{
    int i;
    unsigned char c;
    int cnt;
    unsigned char *p;

    i = 0;
    while (i < n) {
        c = *src;
        if (c != 0) {
            p = &g_bufer_trabajo[i];
            *p = c;
            i++;
        } else {
            src++;
            cnt = *src;
            Memoria_Borra(&g_bufer_trabajo[i], cnt);
            i += cnt;
        }
        src++;
    }
}
