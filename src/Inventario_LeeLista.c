#include "variables.h"

/* 0x8001DF2C: lo que hay en el sitio i de una de las tres listas del inventario (LISTA_). */
int Inventario_LeeLista(int tipo, int i)
{
    if (tipo == LISTA_OBJETOS) {
        return g_inventario.objetos[i];
    }
    if (tipo == LISTA_EQUIPO) {
        return g_inventario.equipo[i];
    }
    return g_inventario.hechizos[i];
}
