#include "variables.h"

/* 0x8002B7CC: si Kain esta sobre CASILLA_FUENTE, andando o quieto (KAIN_ANDA o KAIN_QUIETO), busca
 * la fuente (PERSONAJE_FUENTE) y Kain la agarra (como en Kain_Agarra); si estaba en OBJETO_FUERA
 * pasa a OBJETO_SITIO. */
void Kain_AgarraFuente(void)
{
    Objeto *o;
    int i;

    if (g_mapa.tipos[g_kain->x][g_kain->y] != CASILLA_FUENTE) {
        return;
    }
    if (g_kain->estado != KAIN_ANDA && g_kain->estado != KAIN_QUIETO) {
        return;
    }
    for (o = g_mapa.objetos, i = 0; i < 32; i++, o++) {
        if (o->tipo == PERSONAJE_FUENTE) {
            break;
        }
    }
    if (o->estado == OBJETO_FUERA) {
        o->estado = OBJETO_SITIO;
        o->anim = ANIM_SITIO;
        o->sangre = SANGRE_NEGRA;
        o->paso = 0;
        o->vida = 0;
    }
    o->aturdido = 50;
    o->vida = 0;
    g_kain->agarrado = o;
    g_kain->estado = KAIN_AGARRA;
    g_kain->accion = ACCION_AGARRA;
}
