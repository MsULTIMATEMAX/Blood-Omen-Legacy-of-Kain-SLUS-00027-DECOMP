#include "funciones.h"

/* 0x8006B1FC: toma el objeto g_mortanius_ayudantes[g_mortanius_turno]; si no esta en OBJETO_ATACA2
 * ni OBJETO_FUERA y Objeto_BuscaHueco encuentra otro (g_hueco), pasa a OBJETO_ATACA2 y, si la
 * siguiente de cuatro casillas fijas esta libre en el mapa g_ocupacion, llama a Objeto_CreaCopia
 * para llevar alli al otro, cuenta uno mas en g_mortanius_vivos, uno menos en g_mortanius_quedan,
 * alterna g_mortanius_turno y pasa a la casilla siguiente (sitio). */
void Mortanius_LlamaMas(void)
{
    unsigned char pos[4][2] = { { 0x20, 0x2E }, { 0x22, 0x30 }, { 0x27, 0x30 }, { 0x29, 0x2E } };
    static unsigned char sitio = 0; /* casilla de pos en la que sale el siguiente */
    Objeto *o;
    unsigned char *p;

    o = g_mortanius_ayudantes[g_mortanius_turno];
    if (o->estado == OBJETO_ATACA2 || o->estado == OBJETO_FUERA) {
        return;
    }
    Objeto_BuscaHueco();
    if (g_hueco == 0) {
        return;
    }
    o->estado = OBJETO_ATACA2;
    o->anim = ANIM_ATACA2;
    o->plantilla_crea = 4;
    p = pos[sitio];
    if (g_ocupacion[p[0]][p[1]] != 0) {
        return;
    }
    Objeto_CreaCopia(g_hueco, o, p[0], p[1], g_hueco_numero);
    g_mortanius_turno ^= 1;
    g_mortanius_vivos++;
    g_mortanius_quedan--;
    sitio++;
    if (sitio & 4) {
        sitio = 0;
    }
}
