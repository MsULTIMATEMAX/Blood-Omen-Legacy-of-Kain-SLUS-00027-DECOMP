#include "funciones.h"

/* 0x80017450: recorre g_mapa.luces hasta la primera entrada libre (clase negativo) y llama a
 * Luz_Ilumina con los campos de las activas (parpadeo) que tienen LUZ_ENCENDIDA. */
void Luz_IluminaTodas(void)
{
    Luz *e;
    int i;

    e = g_mapa.luces;
    for (i = 0; i < 64; i++, e++) {
        if (e->clase < 0) {
            return;
        }
        if (e->parpadeo != PARPADEO_NUNCA && (e->estado & LUZ_ENCENDIDA)) {
            Luz_Ilumina(e->alto, e->ancho, e->luz_x, e->luz_y, e->rojo, e->verde, e->azul, e->modo, 0);
        }
    }
}
