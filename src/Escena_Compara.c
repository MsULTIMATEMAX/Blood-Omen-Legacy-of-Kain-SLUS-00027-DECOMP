#include "variables.h"

/* 0x800224B4: ordena dos elementos de la escena para qsort: primero el que esta mas
 * arriba y, en la misma fila, el que esta mas a la izquierda. Da 1 si a va detras de b
 * y -1 si no (nunca 0). */
int Escena_Compara(ElementoEscena *a, ElementoEscena *b)
{
    if (b->y < a->y) {
        return 1;
    }
    if (a->y < b->y) {
        return -1;
    }
    if (b->x < a->x) {
        return 1;
    }
    return -1;
}
