#include "variables.h"

/* 0x8005EFAC: en las 36 primeras entradas de g_efectos (salvo las libres y
 * las 0x40) marca avisado = 1 y da la vuelta a su direccion; busca la de py mas
 * grande (con el bit 0 de g_nupraptor_fase) o mas pequena y borra avisado en las 9
 * entradas de su grupo. */
void Nupraptor_DaVueltaFilas(void)
{
    Efecto *e;
    int k;
    int best;
    int i;
    int v;

    k = 0;
    best = 0x7FFFFFFF;
    if (g_nupraptor_fase & 1) {
        best = 0;
    }
    for (i = 0, e = g_efectos; i < 36; i++, e++) {
        if (e->estado == EFECTO_LIBRE || e->estado == FILA_SE_ACABA) {
            continue;
        }
        e->avisado = 1;
        e->dir = (e->dir + 4) & 7;
        if (g_nupraptor_fase & 1) {
            v = e->py;
            if (best >= v) {
                continue;
            }
        } else {
            v = e->py;
            if (v >= best) {
                continue;
            }
        }
        best = v;
        k = i / 9;
    }
    e = &g_efectos[k * 9];
    for (i = k * 9; i < (k + 1) * 9; i++, e++) {
        e->avisado = 0;
    }
}
