#include "variables.h"

/* 0x8005F0DC: devuelve 1 si la casilla de 32 pixeles que contiene (a, b) es la de Kain (NUMERO_KAIN
 * en g_ocupacion) (a elige la fila, b la columna). */
int Nupraptor_FilaTocaAKain(int a, int b)
{
    int fila = a >> 5;
    int col = b >> 5;

    return g_ocupacion[fila][col] == NUMERO_KAIN;
}
