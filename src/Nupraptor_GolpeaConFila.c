#include "funciones.h"

/* 0x8005F114: golpe a Kain del efecto e (PROYECTIL_FILA o PROYECTIL_FILA_FIJA): le resta 5 o 10 de
 * vida (tabla local en .sdata), llama a Kain_CompruebaVida, lo pone en KAIN_EMPUJADO, deja empuje =
 * el doble del golpe y dir_empuje = direccion del efecto. */
void Nupraptor_GolpeaConFila(Efecto *e)
{
    long golpe[2] = { 5, 10 };
    Kain *k;

    g_kain->vida -= golpe[e->tipo - PROYECTIL_FILA];
    Kain_CompruebaVida();
    k = g_kain;
    k->golpe = 0;
    k->paso = 0;
    g_kain->accion = ACCION_EMPUJADO;
    g_kain->estado = KAIN_EMPUJADO;
    g_kain->empuje = golpe[e->tipo - PROYECTIL_FILA] << 1;
    g_kain->dir_empuje = e->dir;
}

