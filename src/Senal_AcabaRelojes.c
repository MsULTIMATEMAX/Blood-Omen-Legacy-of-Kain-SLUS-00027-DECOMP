#include "funciones.h"

/* 0x8002C49C: para cada entrada usada de g_mapa.relojes con alguno de
 * espera_inicio, espera_en1 o espera_en0 distinto de 0, su bit activo en
 * g_senales y repite a 0, llama a Regla_AplicaNumero(bit). */
void Senal_AcabaRelojes(void)
{
    Reloj *e;
    int i;
    int set;

    for (i = 0, e = g_mapa.relojes; i < 100; i++, e++) {
        if (e->bit == -1) {
            continue;
        }
        set = (g_senales[e->bit >> 3] & (1 << (e->bit & 7))) > 0;
        if ((e->espera_inicio != 0 || e->espera_en1 != 0 || e->espera_en0 != 0) && set && e->repite == 0) {
            Regla_AplicaNumero(e->bit);
        }
    }
}
