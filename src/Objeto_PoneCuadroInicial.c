#include "variables.h"

/* 0x800752F4: pone paso = 0 y elige el cuadro del objeto con las tablas
 * g_personajes_primero y g_personajes_orden (como Objeto_DaCuadroGolpeado,
 * columna anim). */
void Objeto_PoneCuadroInicial(Objeto *o)
{
    int n;

    o->paso = 0;
    n = g_personajes_primero[o->plantilla][o->dir_anim][o->anim];
    o->cuadro = n + *g_personajes_orden[o->plantilla][o->anim] - 1;
}
