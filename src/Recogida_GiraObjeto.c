#include "variables.h"

/* 0x80023970: dos contadores (g_recogida_giro y g_recogida_giro_sombra) que
 * avanzan en pasos g_recogida_giro_paso y g_recogida_sombra_paso y cambian de
 * sentido en los multiplos de 32. Cada g_recogida_giro_espera cuadros (1, 3 u 8
 * segun g_recogida_giro) avanzan y el color gris de g_poli_carta pasa a 0x80 -
 * (32 - g_recogida_giro) * 80 / 32. Cuando g_recogida_giro vale 2,
 * g_recogida_cara cambia entre 0 y 1. */
void Recogida_GiraObjeto(void)
{
    int g;

    if (!(g_recogida_giro & 0x1F)) {
        g_recogida_giro_paso = -g_recogida_giro_paso;
        g_recogida_giro += g_recogida_giro_paso;
    }
    if (!(g_recogida_giro_sombra & 0x1F)) {
        g_recogida_sombra_paso = -g_recogida_sombra_paso;
        g_recogida_giro_sombra += g_recogida_sombra_paso;
    }
    g_recogida_giro_espera--;
    if (g_recogida_giro_espera == 0) {
        g = 0x80 - (0x20 - g_recogida_giro) * 80 / 32;
        g_poli_carta.r0 = g;
        g_poli_carta.g0 = g;
        g_poli_carta.b0 = g;
        g_recogida_giro = g_recogida_giro + g_recogida_giro_paso;
        g_recogida_giro_sombra += g_recogida_sombra_paso;
        if (g_recogida_giro < 0x18) {
            g_recogida_giro_espera = 1;
        } else if (g_recogida_giro < 0x1F) {
            g_recogida_giro_espera = 3;
        } else {
            g_recogida_giro_espera = 8;
        }
    }
    if (g_recogida_giro == 2) {
        g_recogida_cara ^= 1;
    }
}
