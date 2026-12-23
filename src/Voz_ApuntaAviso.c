#include "variables.h"

/* 0x8004C194: pone a 1 el bit n de la tabla de bits g_avisos_dichos. */
void Voz_ApuntaAviso(int n)
{
    g_avisos_dichos[n >> 3] |= 1 << (n & 7);
}
