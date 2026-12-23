#include "variables.h"

/* 0x8004BFFC: para cada entrada de g_mapa.zonas con su bit activo en g_zonas_abiertas, pone
 * ZONA_ABIERTA y borra su rectangulo en el mapa g_mapa.tipos. */
void Zona_AbreHechas(void)
{
    Zona *e;
    int i;
    int r;
    int c;
    unsigned char *row;

    for (i = 0, e = g_mapa.zonas; i < 255; i++, e++) {
        if ((g_zonas_abiertas[e->bit >> 3] >> (e->bit & 7)) & 1) {
            e->estado = ZONA_ABIERTA;
            for (r = e->fila; r < e->fila + e->alto; r++) {
                row = g_mapa.tipos[r];
                for (c = e->col; c < e->col + e->ancho; c++) {
                    row[c] = CASILLA_LIBRE;
                }
            }
        }
    }
}
