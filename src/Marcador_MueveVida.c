#include "variables.h"

/* 0x8003A950: acerca g_barra_vida_hecha un paso a g_barra_vida (solo hacia arriba si g_sangre_llega
 * no es 0) y marca CAMBIO_VIDA en g_marcador_cambios. Como Marcador_MueveEnergia. */
void Marcador_MueveVida(void)
{
    if (g_barra_vida_hecha < g_barra_vida) {
        if (g_sangre_llega != 0) {
            g_barra_vida_hecha++;
            g_vida_sube = 1;
            g_marcador_cambios |= CAMBIO_VIDA;
        }
    } else {
        g_barra_vida_hecha--;
        g_vida_sube = 0;
        g_marcador_cambios |= CAMBIO_VIDA;
    }
}
