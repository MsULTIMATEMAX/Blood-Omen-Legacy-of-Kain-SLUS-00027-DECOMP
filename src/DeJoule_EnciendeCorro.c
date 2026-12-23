#include "variables.h"

/* 0x8006CC74: pone a 0 el campo BRILLO de las 24 entradas de g_efectos. */
void DeJoule_EnciendeCorro(void)
{
    Efecto *p;
    int i;

    p = g_efectos;
    for (i = 23; i >= 0; i--) {
        BRILLO(p) = 0;
        p++;
    }
}
