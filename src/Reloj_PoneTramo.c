#include "variables.h"

/* 0x8005DA98: clasifica g_hora: 0x20 a 0x27 TRAMO_ANOCHECER, 0x28 a 0x47 TRAMO_NOCHE (y
 * g_kain->dano_extra = 1), 0x48 a 0x4F TRAMO_AMANECER y las demas TRAMO_DIA (dano_extra = 0).
 * Guarda tambien g_dia_luna & 7 en g_luna. */
void Reloj_PoneTramo(void)
{
    if (g_hora < 0x20 || g_hora >= 0x50) {
        g_tramo_dia = TRAMO_DIA;
        g_kain->dano_extra = 0;
    } else if (g_hora >= 0x28 && g_hora < 0x48) {
        g_tramo_dia = TRAMO_NOCHE;
        g_kain->dano_extra = 1;
    } else if (g_hora < 0x28) {
        g_tramo_dia = TRAMO_ANOCHECER;
        g_kain->dano_extra = 0;
    } else {
        g_tramo_dia = TRAMO_AMANECER;
        g_kain->dano_extra = 0;
    }
    g_luna = g_dia_luna & 7;
}
