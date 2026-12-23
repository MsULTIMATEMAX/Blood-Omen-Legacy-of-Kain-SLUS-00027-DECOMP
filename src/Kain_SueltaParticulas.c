#include "funciones.h"

/* 0x8004AB58: llama a Particula_PreparaDeSprite con el cuadro actual del sprite de
 * g_kain (hacia donde mira y la ficha de su cuadro). */
void Kain_SueltaParticulas(void)
{
    Particula_PreparaDeSprite(g_kain->dir, &g_kain->fichas[g_kain->cuadro], 0, 0);
}
