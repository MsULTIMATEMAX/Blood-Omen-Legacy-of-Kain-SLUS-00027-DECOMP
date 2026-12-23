#include "funciones.h"

/* 0x8006AEDC: pone el objeto o en OBJETO_CAE (ANIM_CAE, paso = 1, dir_anim = dir = DIR_ABAJO) y le
 * devuelve velocidad de su plantilla g_mapa.plantillas[plantilla]. */
void Objeto_EmpiezaCaida(Objeto *o)
{
    o->estado = OBJETO_CAE;
    o->anim = ANIM_CAE;
    o->paso = 1;
    o->velocidad = g_mapa.plantillas[o->plantilla].velocidad_paseo;
    o->espera = 1;
    o->dir_anim = DIR_ABAJO;
    o->dir = DIR_ABAJO;
    o->espera_cuenta = 0;
}
