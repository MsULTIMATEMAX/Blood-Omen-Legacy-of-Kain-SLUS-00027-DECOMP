#include "funciones.h"

/* 0x8005DF28: pone una fila de 9 efectos de Nupraptor en las casillas 14 a 22, en el grupo
 * g_nupraptor_grupo de g_efectos. La fila (0x12 o 0x1E) y hacia donde van salen de g_nupraptor_fase. La
 * tabla t dice cuales son de cada clase: PROYECTIL_FILA (imagen en v = 0x88) o PROYECTIL_FILA_FIJA
 * (v = 0xA8); el cuadro es al azar (cuadro). Despues pasa al grupo siguiente (o al anterior, con
 * g_nupraptor_fase impar). El original escribe clut y tpage dos veces. */
void Nupraptor_LanzaFila(void)
{
    Efecto *e = &g_efectos[g_nupraptor_grupo * 9];
    char t[5][9] = {
        { 1, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0, 0, 0, 1, 1, 1, 0, 0, 0 },
        { 1, 1, 0, 0, 0, 0, 0, 1, 1 },
        { 0, 0, 0, 0, 1, 0, 0, 0, 0 },
        { 1, 1, 1, 1, 1, 1, 1, 1, 1 }
    };
    unsigned char dir[4] = { DIR_ABAJO, DIR_ARRIBA, DIR_ABAJO, DIR_ARRIBA };
    unsigned char fila[4] = { 0x12, 0x1E, 0x12, 0x1E };
    int i;

    for (i = 0; i < 9; i++, e++) {
        e->px = ((i + 14) * 32 + 16) << 16;
        e->py = fila[g_nupraptor_fase] << 21;
        e->lanzador = 0;
        e->dir = dir[g_nupraptor_fase];
        e->estado = FILA_EMPIEZA;
        e->tipo_lanzador = PERSONAJE_NUPRAPTOR;
        if (t[g_nupraptor_grupo][i] != 0) {
            e->tipo = PROYECTIL_FILA;
            e->prim.u0 = (e->cuadro >> 1) << 5;
            e->prim.v0 = 0x88;
            e->prim.u1 = ((e->cuadro >> 1) << 5) | 0x1F;
            e->prim.v1 = 0x88;
            e->prim.u2 = (e->cuadro >> 1) << 5;
            e->prim.v2 = 0xA8;
            e->prim.u3 = ((e->cuadro >> 1) << 5) | 0x1F;
            e->prim.v3 = 0xA8;
        } else {
            e->tipo = PROYECTIL_FILA_FIJA;
            e->prim.u0 = (e->cuadro >> 1) << 5;
            e->prim.v0 = 0xA8;
            e->prim.u1 = ((e->cuadro >> 1) << 5) | 0x1F;
            e->prim.v1 = 0xA8;
            e->prim.u2 = (e->cuadro >> 1) << 5;
            e->prim.v2 = 0xC8;
            e->prim.u3 = ((e->cuadro >> 1) << 5) | 0x1F;
            e->prim.v3 = 0xC8;
        }
        SetShadeTex(e, 0);
        e->prim.r0 = 0x80;
        e->prim.g0 = 0x80;
        e->prim.b0 = 0x80;
        e->prim.clut = 0x34F0;
        e->prim.tpage = g_pagina_jefe;
        e->prim.clut = 0x3E70;
        e->prim.tpage = g_pagina_jefe_suma;
        BRILLO(e) = -0x2F;
        e->avisado = 0;
        CUENTA(e) = 0;
        e->cuadro = Azar_Entre(0, 0xF);
    }
    if (g_nupraptor_fase & 1) {
        g_nupraptor_grupo += 3;
    } else {
        g_nupraptor_grupo++;
    }
    g_nupraptor_grupo %= 4;
}
