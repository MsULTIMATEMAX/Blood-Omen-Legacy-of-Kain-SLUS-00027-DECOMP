#include "variables.h"

/* 0x8006B364: cuenta en g_mortanius_vivos los ayudantes de Mortanius (PERSONAJE_ESQUELETO) que no
 * estan en OBJETO_FUERA. */
void Mortanius_CuentaAyudantes(void)
{
    Objeto *obj;
    int i;

    g_mortanius_vivos = 0;
    obj = g_mapa.objetos;
    for (i = 0; i < 32; i++) {
        if (obj->tipo == PERSONAJE_ESQUELETO && obj->estado != OBJETO_FUERA) {
            g_mortanius_vivos++;
        }
        obj++;
    }
}
