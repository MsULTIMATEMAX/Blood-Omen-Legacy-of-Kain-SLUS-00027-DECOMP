#include "funciones.h"

/* 0x80024FA0: dibuja a Kain. Sobre CASILLA_AGUA o CASILLA_CHARCO (sin FORMA_NIEBLA, salto ni
 * parpadeo) recorta la parte baja de su POLY_GT4 (10 pixeles en el agua, 2 en el charco). Despues
 * de Hechizo_DibujaDetras lo dibuja segun el caso: Kain_MueveMurcielagos (con g_volando), su rastro
 * (Kain_DibujaRastro), las particulas de g_sistemas (Particula_MueveCuerpo), Kain_DibujaTeleport,
 * el destello (Kain_Destella), el parpadeo (Kain_DibujaParpadeo), Kain_DibujaAparece o DrawPrim
 * (con la pagina g_pagina_efectos o g_pagina_personajes y su ficha subida). Al final llama a
 * Kain_DibujaHumo y Kain_DibujaOndas segun g_lluvia_hiere, g_humo_vivas y la casilla, y a
 * Hechizo_DibujaDelante. `h` puede quedar sin valor (como en el original). */
void Kain_Dibuja(int ot)
{
    int t;
    int h;
    int d;
    int c;
    int e;
    int u;
    FichaCuadro *f;

    t = g_mapa.tipos[g_kain->x][g_kain->y];
    if ((t == CASILLA_AGUA || t == CASILLA_CHARCO) && g_kain->forma != FORMA_NIEBLA && g_kain->salto == 0
        && g_parpadeo == 0) {
        h = 2;
        if (t == CASILLA_AGUA) {
            h = 10;
        }
        f = &g_kain->fichas[g_kain->cuadro];
        d = f->alto + f->y + h;
        g_kain->prim.v2 -= d;
        g_kain->prim.v3 -= d;
        c = (h * g_escala) >> 12;
        e = ((d - h) * g_escala) >> 12;
        g_kain->prim.y0 += c;
        g_kain->prim.y1 += c;
        g_kain->prim.y2 -= e;
        g_kain->prim.y3 -= e;
    }
    Hechizo_DibujaDetras();
    if (g_volando == 0) {
        if (g_rastro_copias != 0) {
            Kain_DibujaRastro();
        } else if (g_sistema_kain != -1) {
            Particula_MueveCuerpo(ot, 1, &g_sistemas[g_sistema_kain], 0);
        } else if (g_hechizo == HECHIZO_TELEPORT && g_efecto_kain->estado == MARCHA_SI) {
            Kain_DibujaTeleport();
        } else if (g_destello != 0) {
            Kain_Destella();
        } else {
            if (g_kain_bits == 8) {
                g_kain->prim.tpage = g_pagina_efectos;
            } else {
                g_kain->prim.tpage = g_pagina_personajes;
            }
            Sprite_SubeCuadro(g_kain->pixeles, &g_kain->fichas[g_kain->cuadro], 0, g_kain_bits == 8);
            if (g_parpadeo != 0) {
                g_parpadeo--;
                Kain_DibujaParpadeo();
            } else if (g_aparece != 0) {
                Kain_DibujaAparece();
            } else {
                DrawPrim(&g_kain->prim);
            }
        }
    } else {
        Kain_MueveMurcielagos(&g_kain->prim);
    }
    if (g_lluvia_hiere != 0 || g_humo_vivas != 0) {
        Kain_DibujaHumo(g_lluvia_hiere, 0, 1);
    }
    t = g_mapa.tipos[g_kain->x][g_kain->y];
    if ((t == CASILLA_QUEMA || g_humo_vivas != 0) && g_kain->forma != FORMA_NIEBLA && g_parpadeo == 0) {
        Kain_DibujaHumo(t == CASILLA_QUEMA, 0, 0);
    }
    u = g_mapa.tipos[g_kain->x][g_kain->y];
    if ((u == CASILLA_AGUA || u == CASILLA_CHARCO) && g_kain->forma != FORMA_NIEBLA && g_parpadeo == 0
        && g_kain->accion != ACCION_QUIETO) {
        if (h == 10) {
            Kain_DibujaOndas(6);
            Kain_DibujaHumo(1, 1, 0);
            Sonido_TocaHeridaKain();
        } else if (g_kain->salto == 0) {
            Kain_DibujaOndas(2);
            Kain_DibujaHumo(1, 1, 0);
        }
    }
    Hechizo_DibujaDelante();
}
