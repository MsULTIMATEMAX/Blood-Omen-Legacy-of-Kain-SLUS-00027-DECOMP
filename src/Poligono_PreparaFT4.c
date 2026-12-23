#include "variables.h"

/* 0x8004B0D0: prepara el POLY_FT4 p (SetPolyFT4, SetShadeTex, SetSemiTrans)
 * con la pagina de textura tpage y pone a 0 algunas coordenadas de textura
 * (u0, v0, v1 y u2). */
void Poligono_PreparaFT4(POLY_FT4 *p, unsigned short tpage, int shade, int semi)
{
    SetPolyFT4(p);
    SetShadeTex(p, shade);
    SetSemiTrans(p, semi);
    p->tpage = tpage;
    p->u0 = 0;
    p->v0 = 0;
    p->v1 = 0;
    p->u2 = 0;
}
