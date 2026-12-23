#include "variables.h"

/* 0x8006C368: pone un corro de DeJoule en g_efectos, desde la entrada g_dejoule_corros * 8: 8
 * efectos con CORRO_DEJOULE_DENTRO la primera vez y 16 con CORRO_DEJOULE_FUERA la segunda
 * (g_dejoule_corros * 16 + 16). Pone BRILLO a -47 (van apareciendo), los angulos a i * 45 >>
 * g_dejoule_corros (mas 45 >> g_dejoule_corros con CORRO_DEJOULE_FUERA) y su POLY_FT4 (clut 0x3E70,
 * pagina g_pagina_objetos_suma, 17 x 24 desde (0, 0xB0)). Despues suma 1 a g_dejoule_corros. */
void DeJoule_LanzaCorro(void)
{
    Efecto *e;
    int i;
    int t;
    int v;

    for (i = 0, e = &g_efectos[g_dejoule_corros * 8]; i < g_dejoule_corros * 8 + 8; i++, e++) {
        e->paso = 0;
        e->dir = DIR_ARRIBA;
        e->lanzador = 0;
        e->estado = g_dejoule_corros * 16 + 16;
        BRILLO(e) = -47;
        t = (i * 45) >> g_dejoule_corros;
        if (e->estado == CORRO_DEJOULE_FUERA) {
            v = t + (45 >> g_dejoule_corros);
        } else {
            v = t;
        }
        ANGULO(e) = v;
        e->tipo_lanzador = PERSONAJE_DEJOULE;
        e->tipo = PROYECTIL_CORRO_DEJOULE;
        e->prim.clut = 0x3E70;
        e->prim.tpage = g_pagina_objetos_suma;
        SetShadeTex(&e->prim, 0);
        e->prim.r0 = 0x80;
        e->prim.g0 = 0x80;
        e->prim.b0 = 0x80;
        e->prim.u0 = 0;
        e->prim.v0 = 0xB0;
        e->prim.u1 = 0x11;
        e->prim.v1 = 0xB0;
        e->prim.u2 = 0;
        e->prim.v2 = 0xC8;
        e->prim.u3 = 0x11;
        e->prim.v3 = 0xC8;
        e->avisado = 0;
    }
    g_dejoule_corros++;
}
