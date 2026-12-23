#include "funciones.h"

/* 0x8006CA60: golpe de 20 a Kain, como Nupraptor_GolpeaConFila: lo pone en KAIN_EMPUJADO con empuje
 * = 30, y dir_empuje = la direccion opuesta a d / 2 (tabla local en .rodata). */
void DeJoule_GolpeaConCorro(int d)
{
    long opuesta[8] = { 4, 3, 2, 1, 0, 7, 6, 5 };
    Kain *k;

    g_kain->vida -= 20;
    Kain_CompruebaVida();
    k = g_kain;
    k->golpe = 0;
    k->paso = 0;
    g_kain->accion = ACCION_EMPUJADO;
    g_kain->estado = KAIN_EMPUJADO;
    g_kain->empuje = 30;
    g_kain->dir_empuje = opuesta[d / 2];
}
