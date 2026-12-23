#include "funciones.h"

/* 0x800224FC: segun el estado de la entrada i de g_mapa.recogidas llama a la funcion
 * que lo atiende: 10 o mas Recogida_DibujaObjeto, 0 a 2 Recogida_DibujaVida, 3
 * Recogida_DibujaEnergiaMax, 9 Recogida_DibujaVidaMax y el resto (4 a 8)
 * Recogida_DibujaEnergia. */
void Recogida_Dibuja(int i)
{
    Recogida *e;
    int s;

    e = &g_mapa.recogidas[i];
    s = g_mapa.recogidas[i].estado;
    if (s >= RECOGIDA_TESORO) {
        Recogida_DibujaObjeto(e, 0);
        return;
    }
    switch (s) {
    case RECOGIDA_VIDA_10:
    case RECOGIDA_VIDA_20:
    case RECOGIDA_VIDA_30:
        Recogida_DibujaVida(i, s - 1);
        break;
    case RECOGIDA_ENERGIA_MAX:
        Recogida_DibujaEnergiaMax(i);
        break;
    case RECOGIDA_VIDA_MAX:
        Recogida_DibujaVidaMax(i);
        break;
    default:
        Recogida_DibujaEnergia(s - RECOGIDA_ENERGIA_80, i);
        break;
    }
}
