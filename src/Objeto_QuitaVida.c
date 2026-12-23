#include "funciones.h"

/* 0x80030494: resta d a vida del objeto. Si queda negativo: dir_anim = dir = DIR_ABAJO y, segun
 * aturdido, pasa a OBJETO_ATURDIDO (ANIM_ATURDIDO; o borra aturdido si ya lo estaba) o llama a
 * Sonido_TocaMuerteObjeto y pasa a OBJETO_CAE (ANIM_CAE). Siempre pone paso = 1. */
void Objeto_QuitaVida(int d, Objeto *o)
{
    o->vida -= d;
    if (o->vida < 0) {
        o->dir_anim = DIR_ABAJO;
        o->dir = DIR_ABAJO;
        if (o->aturdido != 0) {
            if (o->estado == OBJETO_ATURDIDO) {
                o->aturdido = 0;
            } else {
                o->estado = OBJETO_ATURDIDO;
                o->anim = ANIM_ATURDIDO;
            }
        } else {
            Sonido_TocaMuerteObjeto(o);
            o->estado = OBJETO_CAE;
            o->anim = ANIM_CAE;
        }
    }
    o->paso = 1;
}
