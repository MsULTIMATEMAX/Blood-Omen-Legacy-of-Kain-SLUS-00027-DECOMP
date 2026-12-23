#include "funciones.h"

/* 0x80069634: mueve a Malek (o; lo llama Objeto_DibujaSegunTipo) segun la fase g_malek_fase: 1, al
 * llegar a (0x23F, 0x1AE) se queda en su sitio y, si Kain esta en las filas 13 a 17, pasa a la fase
 * 2 (OBJETO_ATACA); si no, a la 3 (espera g_malek_espera = 2). 2, se queda con 20000 de vida y, si
 * Kain sale de esas filas, vuelve a la fase 1 hacia (0x23F, 0x1AE). 3, al acabar la espera pasa a
 * la fase 100, guarda su y en g_malek_y y llama a Malek_EmpiezaBarrido. */
void Malek_SigueFase(Objeto *o)
{
    unsigned short t;

    switch (g_malek_fase) {
    case 1:
        if ((o->px >> 16) - 0x23F < 8 && (o->py >> 16) - 0x1AE < 8) {
            o->dir = DIR_ABAJO;
            o->dir_anim = DIR_ABAJO;
            o->px = o->destino_x << 16;
            o->py = o->destino_y << 16;
            if ((g_kain->py >> 21) - 13 < 5) {
                g_malek_fase = 2;
                o->estado = OBJETO_ATACA;
                o->modo = MODO_ACECHA;
                o->anim = ANIM_ATACA;
                o->ataque = ATAQUE_CERCA;
                o->paso = 0;
                o->con_destino = 0;
                o->banderas = BANDERA_OCUPA;
            } else {
                g_malek_fase = 3;
                g_malek_espera = 2;
                o->modo = MODO_ANDA;
                o->ataque = ATAQUE_CERCA;
                o->destino_x = 0x23F;
                o->estado = OBJETO_ANDA;
                o->anim = ANIM_ANDA;
                o->paso = 0;
                o->destino_y = 0x1B6;
            }
        }
        break;
    case 2:
        o->vida = 20000;
        if ((g_kain->py >> 21) - 13 >= 5) {
            t = g_kain->velocidad;
            g_malek_fase = 1;
            o->modo = MODO_ANDA;
            o->destino_x = 0x23F;
            o->estado = OBJETO_ANDA;
            o->anim = ANIM_ANDA;
            o->ataque = ATAQUE_CERCA;
            o->paso = 0;
            o->destino_y = 0x1AE;
            o->velocidad = o->velocidad_paseo = t * 2;
        }
        break;
    case 3:
        if (g_malek_espera == 0) {
            g_malek_fase = 4;
            o->estado = OBJETO_ANDA;
            o->modo = MODO_SITIO;
            o->paso = 0;
            g_malek_repite = 0;
            g_malek_caidas = 0;
            g_malek_fase = 100;
            g_malek_y = o->py;
            Malek_EmpiezaBarrido();
        } else {
            g_malek_espera--;
        }
        break;
    }
}
