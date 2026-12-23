#include "variables.h"

/* 0x8003BDC4: da valores iniciales a tres variables globales. */
void Marcador_EmpiezaSangre(void)
{
    g_sangre_empieza = 0;
    g_parte_anima[PARTE_SANGRE] = 1;
    g_parte_paso[PARTE_SANGRE] = 0;
}
