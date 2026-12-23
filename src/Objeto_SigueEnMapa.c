#include "variables.h"

/* 0x80030C68: devuelve 1 si el bit numero bit (unsigned short) de la tabla de
 * bits g_objetos_quitados esta a 0. */
int Objeto_SigueEnMapa(unsigned int bit)
{
    int v;
    int m;

    bit &= 0xFFFF;
    v = bit >> 3;
    bit &= 7;
    m = 1;
    v = g_objetos_quitados[v];
    m <<= bit;
    return (v & m) == 0;
}
