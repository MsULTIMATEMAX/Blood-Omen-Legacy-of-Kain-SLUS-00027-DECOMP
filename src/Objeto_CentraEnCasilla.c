#include "variables.h"

/* 0x8006B8F0: pone la posicion en pixeles (<< 16) de obj en el centro de su
 * casilla (casillas de 32 pixeles). */
void Objeto_CentraEnCasilla(Objeto *obj)
{
    obj->px = (obj->x * 32 + 16) << 16;
    obj->py = (obj->y * 32 + 16) << 16;
}
