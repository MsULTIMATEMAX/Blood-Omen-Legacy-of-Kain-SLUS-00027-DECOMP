#include "variables.h"

/* 0x8004BF3C: espera segundos segundos (60 fotogramas por segundo). */
void Pantalla_EsperaSegundos(int segundos)
{
    int fotograma;

    do {
        for (fotograma = 0; fotograma < 60; fotograma++) {
            VSync(0);
        }
    } while (--segundos != 0);
}
