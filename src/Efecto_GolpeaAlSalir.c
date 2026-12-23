#include "funciones.h"

/* 0x8004E21C: mira la casilla siguiente a la entrada e en su direccion en el mapa g_ocupacion; si
 * vale NUMERO_KAIN y Kain_RecibeEfecto(e) lo acepta, la libera (EFECTO_LIBRE, paso = 0) y, con
 * PEGA_NIEBLA o PEGA_ENERGIA, deja una marca con Luz_Ilumina y llama a Efecto_PreparaChispas y
 * Sonido_TocaExplosion. */
void Efecto_GolpeaAlSalir(Efecto *e)
{
    int c;
    int x;
    int y;

    x = (e->px >> 21) + g_paso_x[e->dir];
    y = (e->py >> 21) + g_paso_y[e->dir];
    c = g_ocupacion[x][y];
    if (c != 0 && c == NUMERO_KAIN && Kain_RecibeEfecto(e) != 0) {
        e->estado = EFECTO_LIBRE;
        e->paso = 0;
        if ((e->banderas & PEGA_NIEBLA) || (e->banderas & PEGA_ENERGIA)) {
            Luz_Ilumina(3, 3, e->px >> 21, e->py >> 21, 0x1F, 0x1F, 0x1F, ALUMBRA_CUADRO, 0);
            Efecto_PreparaChispas(e);
            Sonido_TocaExplosion(e);
        }
    }
}
