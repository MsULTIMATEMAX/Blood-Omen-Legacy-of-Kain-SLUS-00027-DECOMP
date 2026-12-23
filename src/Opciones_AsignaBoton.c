#include "funciones.h"

/* 0x8005D6E4: tras Sonido_TocaClic, coloca v en la posicion g_opcion_boton de
 * g_botones_elegidos (con el dato b en g_botones_dibujo); si v ya estaba en
 * otra posicion, esa recibe lo que habia en g_opcion_boton. Pone
 * g_opcion_boton_dibujada = -1. */
void Opciones_AsignaBoton(long v, unsigned char b)
{
    int i;

    Sonido_TocaClic();
    for (i = 0; i < 4; i++) {
        if (g_botones_elegidos[i] == v) {
            g_botones_elegidos[i] = g_botones_elegidos[g_opcion_boton];
            g_botones_dibujo[i] = g_botones_dibujo[g_opcion_boton];
        }
    }
    g_opcion_boton_dibujada = -1;
    g_botones_elegidos[g_opcion_boton] = v;
    g_botones_dibujo[g_opcion_boton] = b;
}
