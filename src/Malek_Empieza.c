#include "variables.h"

/* 0x80069224: da valores iniciales a las seis cuentas de la lucha contra Malek. */
void Malek_Empieza(void)
{
    g_malek_empujones = 0;
    g_malek_caidas = 1;
    g_malek_repite = 0;
    g_malek_espera = 0;
    g_malek_fase = 0;
    g_malek_y = 0;
}
