#include "variables.h"

/* 0x80032098: recorre los objetos g_mapa.objetos (hasta el primero con bit = 0xFFFF) y pone
 * OBJETO_FUERA a los que tienen senal = -1 y BANDERA_SOLO_DIA (BANDERA_SOLO_NOCHE si g_tramo_dia no
 * es 0). */
void Objeto_QuitaSegunHora(void)
{
    int i = 0;
    Objeto *o = g_mapa.objetos;

    if (g_tramo_dia == TRAMO_NOCHE) {
        while (i < 32 && o->bit != 0xFFFF) {
            if ((o->banderas & BANDERA_SOLO_DIA) && o->senal == -1) {
                o->estado = OBJETO_FUERA;
            }
            i++;
            o++;
        }
    } else {
        while (i < 32 && o->bit != 0xFFFF) {
            if ((o->banderas & BANDERA_SOLO_NOCHE) && o->senal == -1) {
                o->estado = OBJETO_FUERA;
            }
            i++;
            o++;
        }
    }
}
