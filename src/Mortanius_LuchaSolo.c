#include "funciones.h"

/* 0x8006B3CC: si Mortanius (g_mortanius_objeto) esta en OBJETO_FUERA y g_mortanius_caido llego a 0,
 * mientras queden g_mortanius_vidas lo vuelve a poner en el mapa en (0x24, 0x34 o 0x26) en
 * OBJETO_ATACA y recarga g_mortanius_caido con 200; sin g_mortanius_vidas llama a
 * Juego_HaceTransicion(VIDEO_ACT15B). Cuando g_mortanius_copia_espera llega a 0 busca otro objeto
 * (Objeto_BuscaHueco): si lo encuentra, lo lleva con Objeto_CreaCopia a una casilla libre cerca de
 * Kain (Casilla_BuscaCercaDeKain) y lo deja en OBJETO_CAE, y recarga g_mortanius_copia_espera al
 * azar entre 0x28 y 0x3C. */
void Mortanius_LuchaSolo(void)
{
    int x;
    int y;

    if (g_mortanius_objeto->estado == OBJETO_FUERA) {
        if (g_mortanius_caido == 0 && g_mortanius_vidas != 0) {
            Objeto_PoneEnCasilla(g_mortanius_objeto, 0x24, (g_mortanius_objeto->py >> 21) < 0x28 ? 0x34 : 0x26);
            Objeto_CentraEnCasilla(g_mortanius_objeto);
            g_ocupacion[g_mortanius_objeto->x][g_mortanius_objeto->y] = g_mortanius_objeto->numero;
            g_mortanius_objeto->estado = OBJETO_ATACA;
            g_mortanius_objeto->anim = ANIM_ATACA;
            g_mortanius_caido = 200;
            g_mortanius_vidas--;
        } else if (g_mortanius_objeto->estado == OBJETO_FUERA) {
            if (g_mortanius_vidas == 0) {
                Juego_HaceTransicion(VIDEO_ACT15B);
            } else {
                g_mortanius_caido--;
            }
        }
    }
    g_mortanius_copia_espera--;
    if (g_mortanius_copia_espera == 0 && g_mortanius_objeto->estado != OBJETO_CAE
        && g_mortanius_objeto->estado != OBJETO_FUERA) {
        Objeto_BuscaHueco();
        if (g_hueco != 0) {
            if (g_mortanius_objeto->estado != OBJETO_ATACA) {
                g_mortanius_objeto->estado = OBJETO_ATACA;
                g_mortanius_objeto->anim = ANIM_ATACA;
            }
            g_mortanius_copia_espera = Azar_Entre(0x28, 0x3C);
            if (Casilla_BuscaCercaDeKain(&x, &y, Mortanius_DaRadio(g_kain->x, g_kain->y,
                                                    g_mortanius_objeto->x, g_mortanius_objeto->y))) {
                g_mortanius_objeto->plantilla_crea = 6;
                Objeto_CreaCopia(g_hueco, g_mortanius_objeto, x, y, g_hueco_numero);
                Objeto_CentraEnCasilla(g_hueco);
                g_hueco->estado = OBJETO_CAE;
                g_hueco->anim = ANIM_CAE;
                g_hueco->dir = DIR_ABAJO;
                g_hueco->dir_anim = DIR_ABAJO;
                g_hueco->paso = 1;
                g_hueco->fase = FASE_NINGUNA;
            }
        }
    }
}
