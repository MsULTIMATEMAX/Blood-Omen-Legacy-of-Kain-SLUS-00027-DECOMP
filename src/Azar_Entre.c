#include "variables.h"

/* 0x800158B8: numero aleatorio entre min y max, ambos incluidos. */
int Azar_Entre(int min, int max)
{
    return rand() % (max - min + 1) + min;
}
