#include "variables.h"

/* 0x8003AA18: acerca g_barra_energia_hecha un paso a g_barra_energia y marca CAMBIO_ENERGIA en
 * g_marcador_cambios. */
void Marcador_MueveEnergia(void)
{
    if (g_barra_energia_hecha < g_barra_energia) {
        g_barra_energia_hecha++;
        g_energia_sube = 1;
    } else {
        g_barra_energia_hecha--;
        g_energia_sube = 0;
    }
    g_marcador_cambios |= CAMBIO_ENERGIA;
}
