#include "variables.h"

/* 0x800325E8: prepara los TILE de los cuerpos que se deshacen y los de la sangre:
 * 0x300 de cada. De los segundos solo caben 0x200, y los demas caen encima de las
 * variables que van detras; no se nota porque main lo hace al arrancar. */
void Particula_PreparaTiles(void)
{
    TILE *a;
    TILE *b;
    int i;

    b = g_tiles_sangre;
    a = g_tiles_cuerpo;
    for (i = 0; i < 0x300; i++) {
        SetTile(a);
        a++;
    }
    for (i = 0; i < 0x300; i++) {
        SetTile(b);
        b++;
    }
}
