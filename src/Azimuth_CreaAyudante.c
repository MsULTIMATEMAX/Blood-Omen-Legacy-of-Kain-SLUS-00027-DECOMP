#include "funciones.h"

/* 0x8006A380: crea un ayudante de Azimuth (o) en la casilla (x, y) a partir de la plantilla n de
 * g_mapa.plantillas (MODO_PERSIGUE, FASE_LLEGA_A_KAIN, OBJETO_ANDA), con el numero que recibe;
 * borra su bit en g_objetos_quitados con Objeto_ApuntaQuitado y marca la casilla en el mapa
 * g_ocupacion. */
void Azimuth_CreaAyudante(Objeto *o, int n, int x, int y, int casilla)
{
    Objeto *t;

    t = &g_mapa.plantillas[n];
    *o = *t;
    o->modo = MODO_PERSIGUE;
    o->espera = 1;
    o->espera_cuenta = 1;
    o->fase = FASE_LLEGA_A_KAIN;
    o->senal = -1;
    o->voz = 0xFFFF;
    o->px = (x * 32 + 16) << 16;
    o->bit = 0;
    o->estado = OBJETO_ANDA;
    o->paso = 0;
    o->efecto = CUERPO_ENTERO;
    o->quitado = QUITADO_NO;
    o->anim = ANIM_ANDA;
    o->numero = casilla;
    o->plantilla = n;
    o->py = (y * 32 + 16) << 16;
    o->traslado_cuenta = o->aparece_dura;
    Objeto_ApuntaQuitado(o->bit, 0);
    g_ocupacion[x][y] = o->numero;
}
