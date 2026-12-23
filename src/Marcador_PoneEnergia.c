#include "variables.h"

/* 0x8003A8B4: copia g_kain->energia a g_energia_mostrada y energia x 136 / 400 a
 * g_barra_energia. */
void Marcador_PoneEnergia(void)
{
    g_energia_mostrada = g_kain->energia;
    g_barra_energia = g_kain->energia * 136 / 400;
}
