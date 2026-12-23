#include "funciones.h"

/* 0x80024DF4: igual que Poligono_IniciaFT4 pero con un POLY_GT4 (con degradado). */
void Poligono_IniciaGT4(POLY_GT4 *p, int abe, int tge)
{
    SetPolyGT4(p);
    SetSemiTrans(p, abe);
    SetShadeTex(p, tge);
}
