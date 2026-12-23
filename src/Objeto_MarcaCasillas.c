#include "funciones.h"

/* 0x8002CC5C: vacia el mapa g_ocupacion y vuelve a marcar en el la casilla de cada objeto (hasta el
 * primero libre) con su valor numero, salvo los zombis, los ocultos en la capa actual
 * (BANDERA_SOLO_DIA o BANDERA_SOLO_NOCHE, segun g_tramo_dia) y sin marcar los que ponen enemigos
 * (los tres PERSONAJE_CREADOR y PERSONAJE_BABOSA); pone BANDERA_OCUPA a los que trata. Al final
 * marca la de Kain con NUMERO_KAIN. */
void Objeto_MarcaCasillas(void)
{
    Objeto *o;
    int i;
    int t;
    unsigned long oculto;

    i = 0;
    Memoria_Borra(g_ocupacion, 0x1900);
    for (o = g_mapa.objetos; i < 32; i++, o++) {
        if (o->estado == OBJETO_LIBRE) {
            break;
        }
        t = o->tipo;
        if (t == PERSONAJE_ZOMBI || t == PERSONAJE_ZOMBI_GRIS) {
            continue;
        }
        if (g_tramo_dia == TRAMO_NOCHE) {
            oculto = o->banderas & BANDERA_SOLO_DIA;
        } else {
            oculto = o->banderas & BANDERA_SOLO_NOCHE;
        }
        if (oculto) {
            continue;
        }
        if (o->tipo != PERSONAJE_CREADOR && o->tipo != PERSONAJE_CREADOR2 && o->tipo != PERSONAJE_CREADOR3
               && o->tipo != PERSONAJE_BABOSA) {
            g_ocupacion[o->x][o->y] = o->numero;
        }
        o->banderas |= BANDERA_OCUPA;
    }
    g_ocupacion[g_kain->x][g_kain->y] = NUMERO_KAIN;
}
