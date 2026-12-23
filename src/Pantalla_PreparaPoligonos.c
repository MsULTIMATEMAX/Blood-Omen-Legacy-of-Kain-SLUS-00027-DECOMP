#include "funciones.h"

/* 0x80017644: prepara los poligonos del mapa: los del suelo, opacos, y los de lo alto,
 * semitransparentes; todos sin sombreado de textura. */
void Pantalla_PreparaPoligonos(EntornoMapa *b)
{
    POLY_GT4 *p;
    int i;

    for (i = 0, p = b->suelo; i < 200; i++) {
        Poligono_IniciaGT4(p, 0, 0);
        p++;
    }
    for (i = 0, p = b->altas; i < 200; i++) {
        Poligono_IniciaGT4(p, 1, 0);
        p++;
    }
}
