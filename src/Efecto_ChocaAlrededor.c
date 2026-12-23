#include "funciones.h"

/* 0x80047F6C: como Efecto_ChocaEnPunto, mira si el efecto e choca en el punto (x, y) en pixeles.
 * Fuera del mapa o en una casilla de g_mapa.dibujos con el bit 0x400 devuelve 1. Si es
 * PROYECTIL_ENERBOLT y la casilla tiene una ESPECIAL_REGLA cuya regla tiene ACTIVA_PROYECTIL, llama
 * a Regla_Aplica y devuelve 1. Despues mira las 3 x 3 casillas de alrededor en g_ocupacion: el
 * primer objeto distinto de e->lanzador (solo si e->lanzador es NUMERO_KAIN o NUMERO_DEVUELTO, o
 * hay g_hate) que no este en OBJETO_CAE ni OBJETO_FUERA ni tenga desvanece decide el resultado con
 * DeJoule_GastaCorro (en su lucha, si e->lanzador es NUMERO_KAIN), Efecto_TocaObjeto y
 * Efecto_ChocaConObjeto. */
int Efecto_ChocaAlrededor(int x, int y, Efecto *e)
{
    Objeto *o;
    CasillaEspecial *n;
    Regla *c;
    short m;
    int i;
    int cx;
    int cy;
    int v;
    int k;

    x >>= 5;
    y >>= 5;
    if (x <= 0 || x >= 80 || y <= 0 || y >= 80) {
        return 1;
    }
    m = g_mapa.dibujos[x][y];
    if (m != -1 && (m & 0x400)) {
        return 1;
    }
    if (e->tipo == PROYECTIL_ENERBOLT) {
        v = g_mapa.especial[x][y];
        if (v != 0xFF) {
            n = &g_mapa.especiales[v];
            if (n->tipo == ESPECIAL_REGLA) {
                c = &g_mapa.reglas[n->regla];
                if (c->flags & ACTIVA_PROYECTIL) {
                    Regla_Aplica(n, c);
                    return 1;
                }
            }
        }
    }
    x--;
    y--;
    for (i = 0; i < 3; i++) {
        for (v = 0; v < 3; v++) {
            cx = x + i;
            cy = y + v;
            if (cx <= 0 || cx >= 80 || cy <= 0 || cy >= 80) {
                continue;
            }
            k = g_ocupacion[cx][cy];
            if (k == 0 || k == e->lanzador) {
                continue;
            }
            if (e->lanzador != NUMERO_KAIN && e->lanzador != NUMERO_DEVUELTO && g_hate == 0) {
                continue;
            }
            o = &g_mapa.objetos[k - 1];
            if (o->estado == OBJETO_CAE || o->estado == OBJETO_FUERA || o->desvanece != 0) {
                continue;
            }
            if (g_jefe == JEFE_DEJOULE && e->lanzador == NUMERO_KAIN &&
                DeJoule_GastaCorro(e->px >> 21, e->py >> 21) != 0) {
                return 1;
            }
            if (Efecto_TocaObjeto(o, e) != 0) {
                return Efecto_ChocaConObjeto(o, e) != 0;
            }
            return 0;
        }
    }
    return 0;
}
