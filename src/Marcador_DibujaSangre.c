#include "funciones.h"

/* 0x8003C14C: copia los bytes 4 a 7 de la entrada g_parte_orden[1] de
 * *g_parte_fichas[1] a g_sangre_ancho..g_sangre_y (el 7 con 8 sumado) y llama a
 * Marcador_ColocaSangre. */
void Marcador_DibujaSangre(void)
{
    g_sangre_x = g_parte_fichas[PARTE_SANGRE][g_parte_orden[PARTE_SANGRE][g_parte_paso[PARTE_SANGRE]]].x;
    g_sangre_y = g_parte_fichas[PARTE_SANGRE][g_parte_orden[PARTE_SANGRE][g_parte_paso[PARTE_SANGRE]]].y + 8;
    g_sangre_alto = g_parte_fichas[PARTE_SANGRE][g_parte_orden[PARTE_SANGRE][g_parte_paso[PARTE_SANGRE]]].alto;
    g_sangre_ancho = g_parte_fichas[PARTE_SANGRE][g_parte_orden[PARTE_SANGRE][g_parte_paso[PARTE_SANGRE]]].ancho;
    Marcador_ColocaSangre();
}
