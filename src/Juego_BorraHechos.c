#include "variables.h"

/* 0x8004C1EC: pone a cero siete tablas de bits. */
void Juego_BorraHechos(void)
{
    memset(g_reglas_puestas, 0, 0x100);
    memset(g_senales, 0, 0x100);
    memset(g_objetos_quitados, 0, 0x300);
    memset(g_recogidas_hechas, 0, 0x100);
    memset(g_zonas_abiertas, 0, 0x100);
    memset(g_casillas_hechas, 0, 0x80);
    memset(g_avisos_dichos, 0, 8);
}
