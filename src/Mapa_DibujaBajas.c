#include "funciones.h"

/* 0x80017814: dibuja las casillas bajas del mapa visible en las tablas ot0, ot1
 * y ot2 (Mapa_DibujaAltas va despues, con las altas). Antes calcula, con la escala
 * g_escala, el lado de una casilla en pantalla (g_lado_casilla), cuantas caben
 * (g_casillas_vista), la esquina del mapa que se ve (g_vista_px y g_vista_py en
 * pixeles; g_vista_x y g_vista_y en casillas) y donde cae en pantalla (e->x,
 * e->y). Cada casilla lleva la luz de Luz_PoneEnPoligono:
 * - el suelo g_mapa.suelo, en ot0 + su textura; si falta alguno, e->fondo;
 * - encima, un cuadro de la pagina (0x2C0, 0) en las g_mapa.especiales que ensenan algo
 *   (ESPECIAL_VOZ y ESPECIAL_IMAGEN) con sin_icono a 0; su paleta cambia con hecho;
 * - lo que va encima segun g_mapa.dibujos: con el bit 0x800, un cuadro negro
 *   en ot1; con el 0x4000, su textura en ot1 + textura + 2; con el 0x2000, en
 *   ot2 + textura. */
void Mapa_DibujaBajas(EntornoMapa *e, unsigned long *ot0, unsigned long *ot1, unsigned long *ot2)
{
    TILE *q;
    POLY_GT4 *p;
    int x0, y0;
    int ox, oy;
    int xx, yy;
    int i, j;
    int cx, cy;
    int fondo;
    int u, v, h;
    short t;
    int n, m, k;

    q = e->negras;
    fondo = 0;
    g_suelo_dibujado = 1;
    if (g_escala != g_escala_anterior) {
        g_lado_casilla = 32 - ((0x1000 - g_escala) >> 7);
        g_escala_anterior = g_escala;
        g_casillas_vista = 256 / g_lado_casilla + 1;
    }
    n = 0x78000 / g_escala;
    m = n - 120;
    g_vista_alto = n * 2;
    cx = g_camara_px;
    cy = g_camara_py;
    cx -= m;
    cy -= m;
    g_vista_px = cx;
    g_vista_py = cy;
    g_vista_x = x0 = cx >> 5;
    g_vista_y = y0 = cy >> 5;
    ox = -(((cx % 32) * g_escala) >> 12);
    oy = -(((cy % 32) * g_escala) >> 12);
    e->x = ox;
    e->y = oy;
    p = e->suelo;
    yy = 0;
    for (j = 0, cy = y0; j < g_casillas_vista; j++, cy++) {
        xx = 0;
        for (i = 0, cx = x0; i < g_casillas_vista; i++, cx++) {
            k = g_mapa.suelo[cx][cy];
            if (k >= 0) {
                u = k & 7;
                h = k >> 6;
                v = (k - h * 64) >> 3;
                p->clut = g_huecos_clut[h];
                p->tpage = g_huecos_pagina[h];
                p->x0 = xx + ox;
                p->y0 = yy + oy;
                p->x1 = p->x0 + g_lado_casilla;
                p->y1 = p->y0;
                p->x2 = p->x0;
                p->y2 = p->y0 + g_lado_casilla;
                p->x3 = p->x0 + g_lado_casilla;
                p->y3 = p->y0 + g_lado_casilla;
                p->u0 = u * 32;
                p->v0 = v * 32;
                p->u1 = p->u0 + 31;
                p->v1 = p->v0;
                p->u2 = p->u0;
                p->v2 = p->v0 + 31;
                p->u3 = p->u0 + 31;
                p->v3 = p->v0 + 31;
                Luz_PoneEnPoligono(p, cx, cy);
                AddPrim(&ot0[k], p);
                p++;
            } else {
                fondo = 1;
            }
            k = g_mapa.especial[cx][cy];
            if (k != 0xFF) {
                CasillaEspecial *en = &g_mapa.especiales[k];

                if ((en->tipo == ESPECIAL_VOZ || en->tipo == ESPECIAL_IMAGEN) && en->sin_icono == 0) {
                    if (en->hecho != 0) {
                        p->clut = 0x39B0;
                    } else {
                        p->clut = 0x37F0;
                    }
                    p->tpage = GetTPage(COLORES_8BITS, MEZCLA_MITAD, 0x2C0, 0);
                    p->x0 = xx + ox;
                    p->y0 = yy + oy;
                    p->x1 = p->x0 + g_lado_casilla;
                    p->y1 = p->y0;
                    p->x2 = p->x0;
                    p->y2 = p->y0 + g_lado_casilla;
                    p->x3 = p->x0 + g_lado_casilla;
                    p->y3 = p->y0 + g_lado_casilla;
                    p->u0 = 42;
                    p->v0 = 116;
                    p->u1 = p->u0 + 31;
                    p->v1 = p->v0;
                    p->u2 = p->u0;
                    p->v2 = p->v0 + 31;
                    p->u3 = p->u0 + 31;
                    p->v3 = p->v0 + 31;
                    Luz_PoneEnPoligono(p, cx, cy);
                    AddPrim(ot0, p);
                    p++;
                }
            }
            t = g_mapa.dibujos[cx][cy];
            if (t != -1) {
                if (t & 0x800) {
                    SetTile(q);
                    q->r0 = 0;
                    q->g0 = 0;
                    q->b0 = 0;
                    q->x0 = xx + ox;
                    q->y0 = yy + oy;
                    q->w = g_lado_casilla;
                    q->h = g_lado_casilla;
                    AddPrim(ot1, q);
                    q++;
                } else if (t & 0x4000) {
                    t &= 0x3FF;
                    u = t & 7;
                    h = t >> 6;
                    v = (t - h * 64) >> 3;
                    g_poligono_libre->clut = g_huecos_clut[h];
                    g_poligono_libre->tpage = g_huecos_pagina[h];
                    g_poligono_libre->x0 = xx + ox;
                    g_poligono_libre->y0 = yy + oy;
                    g_poligono_libre->x1 = g_poligono_libre->x0 + g_lado_casilla;
                    g_poligono_libre->y1 = g_poligono_libre->y0;
                    g_poligono_libre->x2 = g_poligono_libre->x0;
                    g_poligono_libre->y2 = g_poligono_libre->y0 + g_lado_casilla;
                    g_poligono_libre->x3 = g_poligono_libre->x0 + g_lado_casilla;
                    g_poligono_libre->y3 = g_poligono_libre->y0 + g_lado_casilla;
                    Luz_PoneEnPoligono(g_poligono_libre, cx, cy);
                    g_poligono_libre->u0 = u * 32;
                    g_poligono_libre->v0 = v * 32;
                    g_poligono_libre->u1 = g_poligono_libre->u0 + 31;
                    g_poligono_libre->v1 = g_poligono_libre->v0;
                    g_poligono_libre->u2 = g_poligono_libre->u0;
                    g_poligono_libre->v2 = g_poligono_libre->v0 + 31;
                    g_poligono_libre->u3 = g_poligono_libre->u0 + 31;
                    g_poligono_libre->v3 = g_poligono_libre->v0 + 31;
                    AddPrim(&ot1[t + 2], g_poligono_libre);
                    g_poligono_libre++;
                } else if (t & 0x2000) {
                    t &= 0x3FF;
                    u = t & 7;
                    h = t >> 6;
                    v = (t - h * 64) >> 3;
                    g_poligono_libre->clut = g_huecos_clut[h];
                    g_poligono_libre->tpage = g_huecos_pagina[h];
                    g_poligono_libre->x0 = xx + ox;
                    g_poligono_libre->y0 = yy + oy;
                    g_poligono_libre->x1 = g_poligono_libre->x0 + g_lado_casilla;
                    g_poligono_libre->y1 = g_poligono_libre->y0;
                    g_poligono_libre->x2 = g_poligono_libre->x0;
                    g_poligono_libre->y2 = g_poligono_libre->y0 + g_lado_casilla;
                    g_poligono_libre->x3 = g_poligono_libre->x0 + g_lado_casilla;
                    g_poligono_libre->y3 = g_poligono_libre->y0 + g_lado_casilla;
                    g_poligono_libre->u0 = u * 32;
                    g_poligono_libre->v0 = v * 32;
                    g_poligono_libre->u1 = g_poligono_libre->u0 + 31;
                    g_poligono_libre->v1 = g_poligono_libre->v0;
                    g_poligono_libre->u2 = g_poligono_libre->u0;
                    g_poligono_libre->v2 = g_poligono_libre->v0 + 31;
                    g_poligono_libre->u3 = g_poligono_libre->u0 + 31;
                    g_poligono_libre->v3 = g_poligono_libre->v0 + 31;
                    Luz_PoneEnPoligono(g_poligono_libre, cx, cy);
                    AddPrim(&ot2[t], g_poligono_libre);
                    g_poligono_libre++;
                }
            }
            xx += g_lado_casilla;
        }
        yy += g_lado_casilla;
    }
    if (fondo) {
        AddPrim(&ot0[0x203], &e->fondo);
    }
    SetDrawEnv(&e->env2, &e->draw2);
    AddPrim(&ot0[0x203], &e->env2);
    SetDrawEnv(&e->env3, &e->draw3);
    AddPrim(&ot2[0x203], &e->env3);
}
