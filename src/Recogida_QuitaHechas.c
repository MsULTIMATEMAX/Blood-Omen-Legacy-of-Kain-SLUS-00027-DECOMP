#include "variables.h"

/* 0x8004BF90: marca como recogidas (RECOGIDA_HECHA) las entradas de g_mapa.recogidas cuyo bit ya
 * esta puesto en la tabla de bits g_recogidas_hechas. */
void Recogida_QuitaHechas(void)
{
    Recogida *e;
    int i;

    e = g_mapa.recogidas;
    for (i = 0; i < 50; i++) {
        if (e->estado != RECOGIDA_HECHA && ((g_recogidas_hechas[e->bit >> 3] >> (e->bit & 7)) & 1)) {
            e->estado = RECOGIDA_HECHA;
        }
        e++;
    }
}
