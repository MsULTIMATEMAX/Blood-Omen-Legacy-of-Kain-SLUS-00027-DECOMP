#include "variables.h"

/* 0x8002BCAC: mueve g_kain a (px, py) (coma fija, << 21): vacia su casilla vieja del mapa
 * g_ocupacion, calcula la nueva y la marca con NUMERO_KAIN. */
void Kain_PoneEnPunto(long px, long py)
{
    g_ocupacion[g_kain->x][g_kain->y] = 0;
    g_kain->px = px;
    g_kain->py = py;
    g_kain->x = g_kain->px >> 21;
    g_kain->y = g_kain->py >> 21;
    g_ocupacion[g_kain->x][g_kain->y] = NUMERO_KAIN;
}
