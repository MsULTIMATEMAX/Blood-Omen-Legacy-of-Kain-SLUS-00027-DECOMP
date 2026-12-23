#include "funciones.h"

/* 0x8002B8B8: si Kain_BuscaCercano devuelve un objeto n (de 1 en adelante; el
 * objeto g_mapa.objetos[n - 1]) con voz distinto de 0xFFFF y en un estado menor
 * que 8, llama a Voz_Encola(voz). */
void Kain_OyeCercano(void)
{
    int n;
    Objeto *obj;

    n = Kain_BuscaCercano();
    if (n != 0) {
        obj = &g_mapa.objetos[n - 1];
        if (obj->voz != 0xFFFF && obj->estado < OBJETO_ATURDIDO) {
            Voz_Encola(obj->voz);
        }
    }
}
