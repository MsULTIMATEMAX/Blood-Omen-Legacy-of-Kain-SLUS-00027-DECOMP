#include "funciones.h"

/* 0x80069024: paso propio de Malek (obj): deja su valor (numero) en su casilla del mapa, llama a
 * Malek_AtiendeGolpe si esta en OBJETO_CAE o tiene empuje, y a Malek_RepiteAtaque si g_malek_repite
 * no es 0. */
void Malek_Avanza(Objeto *obj)
{
    g_ocupacion[obj->x][obj->y] = obj->numero;
    if (obj->estado == OBJETO_CAE || obj->empuje != 0) {
        Malek_AtiendeGolpe(obj);
    }
    if (g_malek_repite != 0) {
        Malek_RepiteAtaque(obj);
    }
}
