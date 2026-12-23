#include "funciones.h"

/* 0x8006A0A8: si la casilla n (tabla local de 4 casillas en .rodata) esta libre en g_ocupacion y
 * hay menos de 2 ayudantes de Azimuth (PERSONAJE_DEMONIO_MORADO) que no esten en OBJETO_FUERA,
 * busca un objeto (Objeto_BuscaHueco) y crea otro con la plantilla 5 en esa casilla
 * (Azimuth_CreaAyudante). */
void Azimuth_LlamaAyudante(int n)
{
    long pos[4][2] = { { 13, 17 }, { 23, 17 }, { 13, 33 }, { 23, 33 } };
    Objeto *o;
    int i;
    int cnt;

    o = g_mapa.objetos;
    cnt = 0;
    if (g_ocupacion[pos[n][0]][pos[n][1]] != 0) {
        return;
    }
    for (i = 0; i < 32; i++, o++) {
        if (o->tipo == PERSONAJE_DEMONIO_MORADO && o->estado != OBJETO_FUERA) {
            cnt++;
        }
    }
    if (cnt < 2) {
        Objeto_BuscaHueco();
        if (g_azimuth_primera != 0) {
            g_azimuth_primera = 0;
        }
        Azimuth_CreaAyudante(g_hueco, 5, pos[n][0], pos[n][1], g_hueco_numero);
    }
}
