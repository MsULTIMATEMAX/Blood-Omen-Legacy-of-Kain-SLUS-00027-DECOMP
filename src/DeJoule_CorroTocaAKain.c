#include "variables.h"

/* 0x8006C928: dice si la casilla en (x, y) (pixeles; casillas de 32) es la de Kain (NUMERO_KAIN). */
int DeJoule_CorroTocaAKain(int y, int x)
{
    y >>= 5;
    x >>= 5;
    return g_ocupacion[y][x + 1] == NUMERO_KAIN;
}
