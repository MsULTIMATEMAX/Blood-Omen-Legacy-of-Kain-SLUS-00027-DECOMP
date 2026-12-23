#include "variables.h"

/* 0x8004AFA0: busca la primera de las 4 marcas de g_sistemas_libres que este activa,
 * la borra y devuelve su numero; si no hay ninguna devuelve -1. */
int Particula_ReservaSistema(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (g_sistemas_libres[i] != 0) {
            g_sistemas_libres[i] = 0;
            return i;
        }
    }
    return -1;
}
