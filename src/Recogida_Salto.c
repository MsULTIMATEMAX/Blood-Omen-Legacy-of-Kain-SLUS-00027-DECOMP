/* 0x80089F00-0x80089FF0: por donde va una recogida que sale de algo al abrirlo, que son solo datos. No
 * se sabe en que archivo del original estaban. */
#include "funciones.h"

/* En pixeles, uno cada dos pasos del salto. Una fila por Recogida.lado, menos 1 */
long g_salto_x[3][15] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* no se va a los lados */
    { 16, 16, 28, 24, 20, 16, 12, 6, 0, -6, -12, -14, -16, -16, -16 }, /* acaba a la izquierda */
    { -16, -16, -28, -24, -20, -16, -12, -6, 0, 6, 12, 14, 16, 16, 16 } /* acaba a la derecha */
};

/* Sube 28 pixeles y cae */
long g_salto_y[15] = { 0, 0, -10, -16, -22, -25, -28, -25, -22, -15, -8, -4, 0, 2, 4 }; /* por donde va en cada paso una recogida
                                                                                         * que salta fuera de algo, en y */
