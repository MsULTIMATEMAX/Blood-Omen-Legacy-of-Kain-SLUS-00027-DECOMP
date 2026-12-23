#include "variables.h"

/* 0x8006B9A8: da valores iniciales a las ocho cuentas de la lucha contra Mortanius. */
void Mortanius_Empieza(void)
{
    g_mortanius_quedan = 10;
    g_mortanius_fase = 0;
    g_mortanius_vivos = 0;
    g_mortanius_turno = 0;
    g_mortanius_primeros = 2;
    g_mortanius_copia_espera = 200;
    g_mortanius_caido = 200;
    g_mortanius_vidas = 2;
}
