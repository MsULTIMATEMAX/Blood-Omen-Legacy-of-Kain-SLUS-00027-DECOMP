#include "funciones.h"

/* 0x80068F6C: suma de control (Partida_AvanzaCrc) de la partida g_partida desde
 * +0x100 (tras la cabecera): g_partida_sitio bytes, o 4 menos si entero == 0. */
unsigned int Partida_CalculaSuma(int entero)
{
    unsigned int crc;
    unsigned char *p;
    int n;
    int i;

    crc = 0;
    p = g_partida + 0x100;
    n = g_partida_sitio;
    if (entero == 0) {
        n -= 4;
    }
    for (i = 0; i < n; i++) {
        crc = Partida_AvanzaCrc(crc, *p++);
    }
    return crc;
}
