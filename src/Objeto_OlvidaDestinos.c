#include "variables.h"

/* 0x8002CDB4: recorre los objetos de g_mapa.objetos hasta el primer hueco libre (OBJETO_LIBRE) y
 * borra destino_x, destino_y y con_destino de todos menos Bane, que elige los suyos. */
void Objeto_OlvidaDestinos(void)
{
    Objeto *obj;
    int i;

    obj = g_mapa.objetos;
    for (i = 0; i < 32; i++) {
        if (obj->estado == OBJETO_LIBRE) {
            break;
        }
        if (obj->tipo != PERSONAJE_BANE) {
            obj->destino_x = 0;
            obj->destino_y = 0;
            obj->con_destino = 0;
        }
        obj++;
    }
}
