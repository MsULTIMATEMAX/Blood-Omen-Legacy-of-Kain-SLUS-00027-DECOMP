#include "variables.h"

/* 0x80069260: con Malek (obj) en OBJETO_EMPUJADO cuenta en g_malek_empujones y al llegar a 3 lo
 * pasa a OBJETO_CAE; en ese estado, al terminar la animacion (paso) lo vuelve a OBJETO_ANDA y,
 * segun g_malek_caidas, lo manda hacia Kain o a (0x23F, 0x1AE). Lo llama Malek_Avanza. */
void Malek_AtiendeGolpe(Objeto *obj)
{
    signed char dx[8] = { 0, 1, 1, 1, 0, -1, -1, -1 };
    signed char dy[8] = { -1, -1, 0, 1, 1, 1, 0, -1 };
    short x;
    short y;

    y = obj->y;
    x = obj->x + dx[obj->dir_empuje];
    y += dy[obj->dir_empuje];
    if (obj->estado == OBJETO_EMPUJADO && (obj->empuje < 2 || g_mapa.tipos[x][y] != CASILLA_LIBRE)) {
        obj->empuje = 0;
        if (++g_malek_empujones >= 3) {
            obj->estado = OBJETO_CAE;
            obj->anim = ANIM_CAE;
            obj->paso = 1;
            obj->dir_anim = DIR_ABAJO;
            obj->dir = DIR_ABAJO;
            obj->espera_cuenta = 0;
            obj->espera++;
            g_malek_empujones = 0;
            g_malek_caidas++;
        } else if (g_malek_caidas >= 2) {
            g_malek_repite = 1;
            g_malek_espera = 5;
        }
    } else if (obj->estado == OBJETO_CAE) {
        if (obj->paso == g_animaciones[17][g_tipos_animaciones[PERSONAJE_MALEK][ANIM_CAE]] - 1) {
            obj->estado = OBJETO_ANDA;
            obj->anim = ANIM_ANDA;
            obj->paso = 0;
            obj->ataque = ATAQUE_CERCA;
            obj->modo = MODO_ANDA;
            if (g_malek_caidas < 4) {
                obj->espera_cuenta = 0;
                obj->espera--;
                g_malek_repite = 1;
                obj->destino_x = g_kain->px >> 16;
                g_malek_espera = 5;
                obj->destino_y = g_kain->py >> 16;
            } else {
                g_malek_fase = 1;
                g_malek_caidas = -1;
                g_malek_empujones = 0;
                g_malek_espera = 0;
                obj->velocidad = obj->velocidad_paseo = g_kain->velocidad << 1;
                obj->destino_x = 0x23F;
                obj->destino_y = 0x1AE;
            }
        }
    }
}
