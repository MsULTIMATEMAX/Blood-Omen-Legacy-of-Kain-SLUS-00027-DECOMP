#include "variables.h"

/* 0x8006CC3C: en las 24 primeras entradas de g_efectos pone BRILLO = 0x30 y CORRO_DEJOULE_SE_ACABA. */
void DeJoule_ApagaCorro(void)
{
    Efecto *p;
    int i;

    p = g_efectos;
    for (i = 0; i < 24; i++) {
        BRILLO(p) = 0x30;
        p->estado |= CORRO_DEJOULE_SE_ACABA;
        p++;
    }
}
