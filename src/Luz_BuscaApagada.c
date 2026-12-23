#include "variables.h"

/* 0x8002BFE4: busca en g_mapa.luces la entrada con (x, y). Si la encuentra con ALUMBRA_CON_FUEGO en
 * modo y apagada (estado 0), devuelve su numero + 1; si no, 0. */
int Luz_BuscaApagada(int a, int b)
{
    Luz *e;
    int i;

    for (i = 0, e = g_mapa.luces; i < 64; i++, e++) {
        if (e->x == a && e->y == b) {
            if (!(e->modo & ALUMBRA_CON_FUEGO)) {
                return 0;
            }
            if (e->estado != 0) {
                return 0;
            }
            return i + 1;
        }
    }
    return 0;
}
