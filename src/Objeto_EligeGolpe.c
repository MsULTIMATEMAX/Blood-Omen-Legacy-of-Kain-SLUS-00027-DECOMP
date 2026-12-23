#include "funciones.h"

/* 0x8004F46C: con destino (con_destino), mide la distancia en casillas hasta el (la mayor de x e
 * y). Devuelve 1 si esta dentro de alcance, con ATAQUE_CERCA, y Objeto_MiraADestino lo acepta; 2 si
 * esta dentro de alcance2, con ATAQUE_CERCA en ataque2, pasa la prueba al azar de ataque2_prob (o
 * esta fuera de alcance) y Objeto_MiraADestino lo acepta; si no, 0. */
int Objeto_EligeGolpe(Objeto *o)
{
    int r;
    int d;
    int e;

    r = 0;
    if (o->con_destino != 0) {
        d = abs(o->x - (o->destino_x >> 5));
        e = abs(o->y - (o->destino_y >> 5));
        if (d < e) {
            d = e;
        }
        if (d <= o->alcance && o->ataque != ATAQUE_NINGUNO && o->ataque == ATAQUE_CERCA
            && Objeto_MiraADestino(o) != 0) {
            r = 1;
        }
        if (o->ataque2 != ATAQUE_NINGUNO && d <= o->alcance2) {
            if (Azar_DeTabla() < o->ataque2_prob || o->alcance < d) {
                if (o->ataque2 == ATAQUE_CERCA && Objeto_MiraADestino(o) != 0) {
                    r = 2;
                }
            }
        }
    }
    return r;
}
