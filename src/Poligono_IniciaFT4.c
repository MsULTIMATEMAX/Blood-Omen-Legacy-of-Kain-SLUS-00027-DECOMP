#include "funciones.h"

/* 0x80024D9C: prepara un POLY_FT4 (cuadrilatero con textura) con su
 * semitransparencia (abe) y si la textura se sombrea o no (tge). */
void Poligono_IniciaFT4(POLY_FT4 *p, int abe, int tge)
{
    SetPolyFT4(p);
    SetSemiTrans(p, abe);
    SetShadeTex(p, tge);
}
