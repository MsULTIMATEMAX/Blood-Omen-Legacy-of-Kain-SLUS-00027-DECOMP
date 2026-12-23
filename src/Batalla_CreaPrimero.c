#include "funciones.h"

/* 0x8004ED94 */
void Batalla_CreaPrimero(void)
{
    int mitad;

    mitad = g_casillas_vista >> 1;
    Objeto_CreaDePlantilla(g_mapa.objetos, g_vista_x + mitad, g_vista_y + mitad, g_bando0[1], DIR_ARRIBA, 1, 0);
}
