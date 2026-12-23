#include "funciones.h"

/* 0x8004AF2C: rellena la tabla de 1024 bytes del scratchpad (0x1F800000) con
 * numeros aleatorios de 0 a 100. Azar_DeTabla la recorre despues. */
void Azar_LlenaTabla(void)
{
    unsigned char *p;
    int i;

    p = (unsigned char *)0x1F800000;
    for (i = 0; i < 0x400; i++) {
        *p++ = Azar_Entre(0, 100);
    }
}
