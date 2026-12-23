#include "variables.h"

/* 0x8004B624: pone en cada una de las n fichas su posicion dentro de los
 * pixeles (suma de ancho x alto de las anteriores) y devuelve el total. */
int Sprite_CalculaPosiciones(FichaCuadro *f, int n)
{
    int i;
    int pos;

    pos = 0;
    for (i = 0; i < n; i++) {
        f[i].pos = pos;
        pos += f[i].ancho * f[i].alto;
    }
    return pos;
}
