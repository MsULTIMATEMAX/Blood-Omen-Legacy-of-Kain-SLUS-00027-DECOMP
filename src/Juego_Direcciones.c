/* 0x8008931C-0x800893AC: hacia donde lleva cada direccion, que son solo datos. No se sabe en que
 * archivo del original estaba. */
#include "funciones.h"

/* Uno por DIR_, desde DIR_ARRIBA en el sentido del reloj; el ultimo es DIR_NINGUNA. La y crece hacia
 * abajo */

/* Para multiplicar por la velocidad. En diagonal son 181, que es 256 entre la raiz de 2: asi se anda
 * igual de rapido en las ocho direcciones (Kain_DaPaso, Objeto_DaPaso) */
long g_avance_x[9] = { 0, 181, 256, 181, 0, -181, -256, -181, 0 }; /* lo que se avanza en x en cada direccion, 256 en
                                                                    * recto y 181 en diagonal, para multiplicar por
                                                                    * la velocidad (Kain_DaPaso, Objeto_DaPaso) */
long g_avance_y[9] = { -256, -181, 0, 181, 256, 181, 0, -181, 0 }; /* lo que se avanza en y en cada direccion, 256 en
                                                                    * recto y 181 en diagonal, para multiplicar por
                                                                    * la velocidad */

/* La casilla de al lado */
long g_paso_x[9] = { 0, 1, 1, 1, 0, -1, -1, -1, 0 }; /* paso en x de cada una de las 8 direcciones */
long g_paso_y[9] = { -1, -1, 0, 1, 1, 1, 0, -1, 0 }; /* paso en y de cada una de las 8 direcciones */
