#include "variables.h"

/* 0x8003AB14: si la marca g_parte_anima[3 + tramo] del elemento g_tramo_energia
 * esta a 0, la activa y pone g_parte_paso[3 + tramo] = g_parte_fin[3 + tramo] +
 * 0xF4. */
void Marcador_EmpiezaTramo(void)
{
    if (g_parte_anima[PARTE_TRAMO + g_tramo_energia] == 0) {
        g_parte_anima[PARTE_TRAMO + g_tramo_energia] = 1;
        g_parte_paso[PARTE_TRAMO + g_tramo_energia] = g_parte_fin[PARTE_TRAMO + g_tramo_energia] + 0xF4;
    }
}
