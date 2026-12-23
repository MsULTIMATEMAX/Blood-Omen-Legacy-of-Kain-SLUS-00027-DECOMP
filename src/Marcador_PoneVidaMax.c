#include "variables.h"

/* 0x8003A854: copia g_kain->vida_max a g_vida_max_mostrada y guarda en g_barra_vida_max
 * el alto que le toca a la barra: vida_max x 163 / 400, menos los 11 de la tapa. */
void Marcador_PoneVidaMax(void)
{
    g_vida_max_mostrada = g_kain->vida_max;
    g_barra_vida_max = g_kain->vida_max * 163 / 400;
    g_barra_vida_max -= 11;
}
