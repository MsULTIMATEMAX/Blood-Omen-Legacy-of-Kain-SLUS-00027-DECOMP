#include "variables.h"

/* 0x80039984: como Objeto_PoneCuadroInicial con la columna 5 fija:
 * g_personajes_primero[plantilla][dir_anim][5] mas el primer byte apuntado por
 * g_personajes_orden[plantilla][5], menos 1. Lo guarda Hechizo_RemataObjeto en
 * o->cuadro_golpeado. */
int Objeto_DaCuadroGolpeado(Objeto *o)
{
    return g_personajes_primero[o->plantilla][o->dir_anim][ANIM_EMPUJADO]
        + *g_personajes_orden[o->plantilla][ANIM_EMPUJADO] - 1;
}
