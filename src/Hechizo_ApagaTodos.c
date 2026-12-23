#include "variables.h"

/* 0x80013FCC: pone a cero tres variables globales. */
void Hechizo_ApagaTodos(void)
{
    g_formas_gastan = 0;
    g_beguile = 0;
    g_light = 0;
}
