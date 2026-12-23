#include "funciones.h"

/* 0x800496DC: prepara las 6 entradas de g_murcielagos: posicion de g_murcielagos_sitio,
 * su numero, velocidad al azar de 3 a 5, tam = 60 y dir = rumbo al azar de 0 a 7.
 * Pone g_murcielagos_vuelven = 0. */
void Kain_PreparaMurcielagos(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        g_murcielagos[i].x = g_murcielagos_sitio[i][0];
        g_murcielagos[i].y = g_murcielagos_sitio[i][1];
        g_murcielagos[i].aleteo = i;
        g_murcielagos[i].velocidad = Azar_Entre(3, 5);
        g_murcielagos[i].tam = 0x3C;
        g_murcielagos[i].dir = g_murcielagos[i].rumbo = Azar_Entre(0, 7);
    }
    g_murcielagos_vuelven = 0;
}
