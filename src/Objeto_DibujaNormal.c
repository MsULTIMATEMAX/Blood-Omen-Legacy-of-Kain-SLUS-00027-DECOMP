#include "funciones.h"

/* 0x80026288: si se ve (ESCENA_SE_VE): para un objeto en OBJETO_FUERA con desvanece llama a
 * Objeto_DesvaneceDespellejado (con QUITADO_DESPELLEJADO) o a Objeto_DesvaneceQuitado; si no,
 * dibuja p. */
void Objeto_DibujaNormal(Objeto *o, POLY_GT4 *p, ElementoEscena *e)
{
    if (e->banderas & ESCENA_SE_VE) {
        if (o->estado == OBJETO_FUERA && o->desvanece) {
            if (o->quitado != QUITADO_DESPELLEJADO) {
                Objeto_DesvaneceQuitado(o, p, e);
            } else {
                Objeto_DesvaneceDespellejado(o, p, e);
            }
        } else {
            DrawPrim(p);
        }
    }
}
