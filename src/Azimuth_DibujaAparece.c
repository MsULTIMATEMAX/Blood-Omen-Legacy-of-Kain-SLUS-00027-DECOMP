#include "funciones.h"

/* 0x8006A050: llama a Objeto_DibujaAparece(obj, p) y cuenta en desvanece hasta 0x61; al llegar, lo
 * vuelve a 0 y pone MODO_ACECHA. */
void Azimuth_DibujaAparece(Objeto *obj, POLY_GT4 *p)
{
    Objeto_DibujaAparece(obj, p);
    if (obj->desvanece < 0x61) {
        obj->desvanece++;
    } else {
        obj->modo = MODO_ACECHA;
        obj->desvanece = 0;
    }
}
