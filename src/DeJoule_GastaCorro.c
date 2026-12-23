#include "variables.h"

/* 0x8006C9E0: busca en las 64 primeras entradas de g_efectos una en la casilla (x, y) con
 * PROYECTIL_CORRO_DEJOULE y BRILLO == 0. Si la encuentra, pone BRILLO = 0x30 y devuelve 1; si no, 0. */
int DeJoule_GastaCorro(int x, int y)
{
    Efecto *p;
    int i;

    p = g_efectos;
    for (i = 0; i < 64; i++) {
        if (p->px >> 21 == x && p->py >> 21 == y && p->tipo == PROYECTIL_CORRO_DEJOULE && BRILLO(p) == 0) {
            BRILLO(p) = 0x30;
            return 1;
        }
        p++;
    }
    return 0;
}
