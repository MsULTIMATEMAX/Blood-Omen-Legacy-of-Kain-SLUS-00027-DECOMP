#include "variables.h"

/* 0x80015928: da valores iniciales a cinco variables globales. */
void Mapa_PoneValoresIniciales(void)
{
    g_fuera_seccion = 9;
    g_num_mapa = 0;
    g_seccion = 0;
    g_fuera_x = 0x4F;
    g_fuera_y = 0;
}
