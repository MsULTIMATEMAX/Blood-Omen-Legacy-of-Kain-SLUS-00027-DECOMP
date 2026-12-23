#include "funciones.h"

/* 0x80042D7C: borra los 0x44 bytes de *g_efecto_kain y le pone pixeles, fichas y
 * estado. */
void Hechizo_VaciaPropio(void)
{
    Memoria_Borra(g_efecto_kain, 0x44);
    g_efecto_kain->pixeles = g_propio_pixeles;
    g_efecto_kain->fichas = g_propio_fichas;
    g_efecto_kain->estado = MARCHA_NO;
}
