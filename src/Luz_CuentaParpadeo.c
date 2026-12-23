#include "variables.h"

/* 0x80017238: cada dos llamadas (g_luz_parpadeo_turno), avanza el contador cuenta de las entradas
 * de g_mapa.luces hasta la primera libre (clase negativo); lo vuelve a 0 cuando pasa de parpadeo o
 * si parpadeo es PARPADEO_FIJA o PARPADEO_TIEMBLA. */
void Luz_CuentaParpadeo(void)
{
    Luz *e;
    int i;
    unsigned char old;

    g_luz_parpadeo_turno = (g_luz_parpadeo_turno + 1) & 1;
    if (g_luz_parpadeo_turno == 0) {
        e = g_mapa.luces;
        for (i = 0; i < 64; i++) {
            if (e->clase < 0) {
                return;
            }
            old = e->cuenta;
            e->cuenta = old + 1;
            if (e->parpadeo < old || e->parpadeo >= PARPADEO_FIJA) {
                e->cuenta = 0;
            }
            e++;
        }
    }
}
