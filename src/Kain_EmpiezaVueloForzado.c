#include "funciones.h"

unsigned char g_vuelo_forzado = 0; /* 1 desde Kain_EmpiezaVueloForzado hasta que Kain cambia de forma */

/* 0x8004AE58: corta el audio en streaming si suena, vacia la cola de voces, llama a
 * Efecto_QuitaDeKain y, segun la forma de Kain: con un arma (menor que FORMA_LOBO), la guarda en
 * g_forma_antes, pone velocidad = velocidad_normal = 0x21C y *p = 1 y se convierte en
 * FORMA_MURCIELAGO (Kain_CambiaForma); con FORMA_POSEIDO, Kain_VuelveASuCuerpo; con las demas, deja
 * la que tiene (Kain_CambiaForma) y pone *p = 2 y g_vuelo_forzado = 1. */
void Kain_EmpiezaVueloForzado(unsigned char *p)
{
    if (g_audio_activo != 0) {
        Audio_Pausa();
    }
    g_voces_primera = g_voces_ultima;
    Efecto_QuitaDeKain();
    g_beguile = 0;
    if (g_kain->forma < FORMA_LOBO) {
        g_forma_antes = g_kain->forma;
        g_kain->velocidad = 0x21C;
        g_kain->velocidad_normal = 0x21C;
        *p = 1;
        Kain_CambiaForma(FORMA_MURCIELAGO);
    } else if (g_kain->forma == FORMA_POSEIDO) {
        Kain_VuelveASuCuerpo();
    } else {
        Kain_CambiaForma(g_kain->forma);
        *p = 2;
        g_vuelo_forzado = 1;
    }
}
