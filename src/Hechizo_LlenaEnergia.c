#include "variables.h"

/* 0x80042E78: da valor a varias variables y pone g_kain->energia = 400. */
void Hechizo_LlenaEnergia(void)
{
    g_enerbank_paso = 2;
    g_enerbank_espera = 1;
    g_enerbank = 0x4EA;
    g_enerbank_y = 0;
    g_enerbank_x = 0;
    g_kain->energia = 400;
}
