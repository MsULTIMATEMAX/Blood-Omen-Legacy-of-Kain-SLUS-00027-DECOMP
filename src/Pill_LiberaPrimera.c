#include "variables.h"

/* 0x8005A4A8: marca como libre la primera peticion de lectura de PILL.BIG. */
void Pill_LiberaPrimera(int n)
{
    g_peticiones[0].estado = PETICION_LIBRE;
}
