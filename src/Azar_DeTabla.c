#include "funciones.h"

unsigned char *g_azar_tabla = (unsigned char *)0x1F800000; /* tabla de 1024 numeros al azar en la memoria rapida */
int g_azar_paso; /* entrada de g_azar_tabla que toca */

/* 0x8004AF7C: avanza una posicion en la tabla del scratchpad (dando la vuelta
 * a los 1024 bytes) y devuelve el byte que hay en ella. */
unsigned char Azar_DeTabla(void)
{
    g_azar_paso = (g_azar_paso + 1) & 0x3FF;
    return g_azar_tabla[g_azar_paso];
}
