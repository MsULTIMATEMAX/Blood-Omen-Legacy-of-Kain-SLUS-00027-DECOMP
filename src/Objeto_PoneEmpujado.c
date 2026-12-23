#include "variables.h"

/* 0x80039968: pone el objeto obj en OBJETO_EMPUJADO (ANIM_EMPUJADO). */
void Objeto_PoneEmpujado(Objeto *obj)
{
    obj->estado = OBJETO_EMPUJADO;
    obj->anim = ANIM_EMPUJADO;
    obj->espera_cuenta = 0;
    obj->paso = 0;
}
