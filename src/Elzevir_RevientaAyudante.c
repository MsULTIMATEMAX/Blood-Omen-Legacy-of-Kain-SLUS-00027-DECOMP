#include "variables.h"

/* 0x8006BF3C: pone obj, el ayudante de Elzevir PERSONAJE_OSITO, en OBJETO_CAE (ANIM_CAE) y guarda v en
 * g_kain_sujeto. */
void Elzevir_RevientaAyudante(Objeto *obj, unsigned char v)
{
    obj->dir = DIR_ABAJO;
    obj->dir_anim = DIR_ABAJO;
    obj->estado = OBJETO_CAE;
    obj->anim = ANIM_CAE;
    obj->paso = 1;
    obj->vida = -1;
    g_kain_sujeto = v;
}
