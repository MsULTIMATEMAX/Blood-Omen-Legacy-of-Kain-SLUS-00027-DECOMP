#include "variables.h"

/* 0x8001AAF8: limpia (en orden inverso) las tres tablas de ordenacion de los
 * dos buferes de dibujo, cambiando de bufer antes de cada uno; al final deja
 * g_poligono_libre en los poligonos altos del bufer activo. Pone g_suelo_dibujado = 0. */
void Pantalla_LimpiaTablas(void)
{
    g_suelo_dibujado = 0;
    g_bufer = (g_bufer == g_buferes) ? &g_buferes[1] : g_buferes;
    ClearOTagR(g_bufer->ot0, 0x204);
    ClearOTagR(g_bufer->ot1, 0x204);
    ClearOTagR(g_bufer->ot2, 0x204);
    g_bufer = (g_bufer == g_buferes) ? &g_buferes[1] : g_buferes;
    ClearOTagR(g_bufer->ot0, 0x204);
    ClearOTagR(g_bufer->ot1, 0x204);
    ClearOTagR(g_bufer->ot2, 0x204);
    g_poligono_libre = g_bufer->mapa.altas;
}
