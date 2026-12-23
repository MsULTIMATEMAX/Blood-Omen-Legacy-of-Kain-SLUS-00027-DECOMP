#include "funciones.h"

/* 0x8004FDF4: espera a que el cuadro este completo. Si tarda demasiado, lo da
 * por terminado y pasa a la otra zona de la pantalla. count es volatile: el
 * original lo lee y escribe en la pila en cada vuelta (espera activa). */
void Video_EsperaCuadro(DecVideo *dec, int modo)
{
    volatile unsigned long count;

    count = 0x800000;
    while (dec->isdone == 0) {
        if (--count == 0) {
            dec->isdone = 1;
            dec->rectid = dec->rectid == 0;
            dec->slice.x = dec->rect[dec->rectid].x;
            dec->slice.y = dec->rect[dec->rectid].y;
        }
    }
    dec->isdone = 0;
}
