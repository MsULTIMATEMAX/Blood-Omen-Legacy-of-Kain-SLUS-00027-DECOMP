#include "funciones.h"

/* 0x80047D68: mira si el efecto e choca en el punto (x, y) en pixeles. Fuera del mapa o en una
 * casilla de g_mapa.dibujos con el bit 0x400 devuelve 1. Si en g_ocupacion hay algo distinto de
 * e->lanzador: a Kain (NUMERO_KAIN, si no tiene salto) le afecta segun Efecto_TocaAKain y
 * Kain_RecibeEfecto (con FORMA_NIEBLA no le afecta, salvo con PEGA_NIEBLA); otro objeto
 * (g_mapa.objetos[v - 1]; solo si e->lanzador es NUMERO_DEVUELTO o hay g_hate) segun su estado,
 * Efecto_TocaObjeto y Efecto_ChocaConObjeto. Devuelve 1 si choca. */
int Efecto_ChocaEnPunto(int x, int y, Efecto *e)
{
    Objeto *o;
    short m;
    int v;

    x >>= 5;
    y >>= 5;
    if (x <= 0 || x >= 80 || y <= 0 || y >= 80) {
        return 1;
    }
    m = g_mapa.dibujos[x][y];
    if (m != -1 && (m & 0x400)) {
        return 1;
    }
    v = g_ocupacion[x][y];
    if (v == 0) {
        return 0;
    }
    if (v == e->lanzador) {
        return 0;
    }
    if (v == NUMERO_KAIN && g_kain->salto == 0) {
        if (Efecto_TocaAKain(e) == 0) {
            return 0;
        }
        if (g_kain->empuje > 0) {
            return 0;
        }
        if (g_kain->forma == FORMA_NIEBLA && !(e->banderas & PEGA_NIEBLA) && g_parpadeo != 0) {
            return 0;
        }
        return Kain_RecibeEfecto(e) != 0;
    }
    if (e->lanzador != NUMERO_DEVUELTO && g_hate == 0) {
        return 0;
    }
    o = &g_mapa.objetos[v - 1];
    if (o->estado == OBJETO_CAE || o->estado == OBJETO_FUERA || o->desvanece != 0 || g_jefe == JEFE_DEJOULE) {
        return 0;
    }
    if (Efecto_TocaObjeto(o, e) == 0) {
        return 0;
    }
    return Efecto_ChocaConObjeto(o, e) != 0;
}
