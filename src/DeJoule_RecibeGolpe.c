#include "funciones.h"

/* 0x8006CB50: DeJoule (o) recibe un golpe de d puntos. Con un solo corro (g_dejoule_corros == 1) y
 * sin haber caido llama a DeJoule_EnciendeCorro y DeJoule_LanzaCorro. Si g_dejoule_golpes vale 2 lo
 * baja a 1 y le devuelve los d de vida; si vale otra cosa distinta de 0 llama a DeJoule_ApagaCorro,
 * la pone en OBJETO_CAE (vida = -1), g_dejoule_muerta = 1 y descuenta g_dejoule_golpes. */
void DeJoule_RecibeGolpe(Objeto *o, int d)
{
    if (g_dejoule_corros == 1 && g_dejoule_muerta == 0) {
        DeJoule_EnciendeCorro();
        DeJoule_LanzaCorro();
    }
    if (g_dejoule_golpes == 2) {
        g_dejoule_golpes = 1;
        o->vida += d;
    } else if (g_dejoule_golpes != 0) {
        DeJoule_ApagaCorro();
        o->dir = DIR_ABAJO;
        o->dir_anim = DIR_ABAJO;
        o->estado = OBJETO_CAE;
        o->anim = ANIM_CAE;
        o->paso = 1;
        o->vida = -1;
        g_dejoule_muerta = 1;
        g_dejoule_golpes--;
    }
}
