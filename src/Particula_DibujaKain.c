#include "variables.h"

/* 0x80035F10: dibuja las particulas de la nube activa (g_sistemas[g_sistema_kain])
 * con los TILE de g_tiles_cuerpo, respecto a la posicion en pantalla de Kain (pantalla_x,
 * pantalla_y). Resta 1 en cada cuadro al rojo, al verde y al azul de cada una y solo
 * pone en la tabla g_lista_particulas[ot] las que no han llegado a negro. Al pasar del
 * ultimo cuadro apunta 1 en g_sistemas_libres y deja g_sistema_kain a -1. */
void Particula_DibujaKain(int ot)
{
    TILE *t;
    SistemaParticulas *b;
    Particula *p;
    int x;
    int y;
    int i;
    int n;

    t = g_tiles_cuerpo;
    b = &g_sistemas[g_sistema_kain];
    ClearOTag(&g_lista_particulas[ot], 1);
    b->cuenta++;
    n = b->ini;
    b->dibujadas = 0;
    p = b->part;
    for (i = 0; i < n; t++, p++, i++) {
        x = g_kain->pantalla_x + (p->x >> 8);
        y = g_kain->pantalla_y + ((p->y - (p->z >> 3)) >> 8);
        t->x0 = x;
        t->y0 = y;
        *(long *)&t->r0 = b->color[i];
        if (t->b0 != 0) {
            t->b0--;
        }
        if (t->g0 != 0) {
            t->g0--;
        }
        if (t->r0 != 0) {
            t->r0--;
        }
        b->color[i] = *(long *)&t->r0;
        if (*(long *)&t->r0 & 0xFFFFFF) {
            AddPrim(&g_lista_particulas[ot], t);
        }
        b->dibujadas++;
    }
    if (b->cuenta >= b->tope || b->dibujadas == 0) {
        g_sistemas_libres[g_sistema_kain] = 1;
        g_sistema_kain = -1;
    }
    DrawSync(0);
    DrawOTag(&g_lista_particulas[ot]);
}
