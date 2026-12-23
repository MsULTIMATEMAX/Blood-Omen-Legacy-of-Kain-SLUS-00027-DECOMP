#include "variables.h"

/* 0x80047C94: pone ACCION_QUIETO al jugador (g_kain) y coloca en su sitio el objeto g_efecto_kain,
 * parado (cuadro = -1) y con el dibujo g_paginas_8bits[0]. Si g_hechizo es HECHIZO_TELEPORT y
 * g_teleport_cuenta es negativo, lo pone a 1. */
void Hechizo_EmpiezaPropio(void)
{
    Kain *k;

    k = g_kain;
    k->anim = DIR_ABAJO;
    k->dir = DIR_ABAJO;
    g_efecto_kain->estado = MARCHA_SI;
    g_efecto_kain->px = g_kain->px;
    g_efecto_kain->py = g_kain->py;
    g_efecto_kain->paso = 0;
    g_efecto_kain->cuadro = -1;
    g_efecto_kain->prim.tpage = g_paginas_8bits[0];
    g_efecto_kain->espera_normal = 1;
    g_efecto_kain->espera = g_kain->espera;
    g_efecto_kain->lento = 0;
    g_efecto_kain->espera_cuenta = g_kain->espera_cuenta;
    if (g_hechizo == HECHIZO_TELEPORT && g_teleport_cuenta < 0) {
        g_teleport_cuenta = 1;
    }
}
