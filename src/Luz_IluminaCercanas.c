#include "funciones.h"

/* 0x800172C4: como Luz_IluminaTodas pero solo con las entradas de g_mapa.luces cerca de la vista
 * (desde 5 casillas antes de g_vista_x y g_vista_y hasta 5 despues de su final): las activas con
 * LUZ_ENCENDIDA llaman a Luz_Ilumina (si cuenta no es 0, solo las de PARPADEO_TIEMBLA), y las demas
 * descuentan espera y al llegar a 0 llaman a Luz_Enciende(i). No hace nada si g_mapa.interior es 0
 * y g_tramo_dia es 2. */
void Luz_IluminaCercanas(void)
{
    Luz *e;
    int i;
    int t;

    e = g_mapa.luces;
    if (g_mapa.interior == 0 && g_tramo_dia == TRAMO_DIA) {
        return;
    }
    for (i = 0; i < 64; i++, e++) {
        if (e->clase < 0) {
            return;
        }
        if (g_vista_x - 5 < e->luz_x && e->luz_x < g_vista_x + g_casillas_vista + 5 &&
            g_vista_y - 5 < e->luz_y && e->luz_y < g_vista_y + g_casillas_vista + 5) {
            if (e->parpadeo != PARPADEO_NUNCA && (e->estado & LUZ_ENCENDIDA)) {
                t = e->parpadeo == PARPADEO_TIEMBLA;
                if (e->cuenta == 0 || t) {
                    Luz_Ilumina(e->alto, e->ancho, e->luz_x, e->luz_y, e->rojo, e->verde, e->azul, e->modo, t);
                }
            } else if (e->espera != 0) {
                if (--e->espera == 0) {
                    Luz_Enciende(i);
                }
            }
        }
    }
}
