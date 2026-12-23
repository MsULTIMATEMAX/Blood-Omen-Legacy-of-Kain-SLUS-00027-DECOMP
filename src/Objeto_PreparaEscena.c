#include "variables.h"

/* 0x800752B4: reinicia varios campos de obj y pone g_mando_bloqueado = 1. */
void Objeto_PreparaEscena(Objeto *obj)
{
    g_mando_bloqueado = 1;
    obj->dir = DIR_ABAJO;
    obj->dir_anim = DIR_ABAJO;
    obj->ataque = ATAQUE_NINGUNO;
    obj->ataque2 = ATAQUE_NINGUNO;
    obj->vision = 0;
    obj->velocidad = 0;
    obj->velocidad_caza = 0;
    obj->velocidad_paseo = 0;
    obj->estado = OBJETO_ANDA;
    obj->modo = MODO_NADA;
}
