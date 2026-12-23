#include "variables.h"

/* 0x8004C1C8: devuelve 1 si el bit n de g_avisos_dichos esta a 0, y 0 si esta a 1. */
int Voz_FaltaAviso(int n)
{
    return ((g_avisos_dichos[n >> 3] >> (n & 7)) & 1) ^ 1;
}
