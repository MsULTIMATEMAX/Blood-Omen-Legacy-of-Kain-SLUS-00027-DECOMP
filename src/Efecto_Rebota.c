#include "variables.h"

/* 0x80048FF0: devuelve un proyectil: invierte y dobla su paso (vel_x y vel_y), pone lanzador =
 * NUMERO_DEVUELTO y borra persigue y el primer byte de banderas. */
void Efecto_Rebota(Efecto *e)
{
    e->lanzador = NUMERO_DEVUELTO;
    e->persigue = 0;
    e->objetivo = 0;
    e->vel_x = -e->vel_x << 1;
    e->vel_y = -e->vel_y << 1;
}
