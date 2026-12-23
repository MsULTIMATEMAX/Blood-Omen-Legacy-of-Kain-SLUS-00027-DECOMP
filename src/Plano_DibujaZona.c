#include "funciones.h"

/* 0x80041DB8: dibuja en pequeno un trozo del mapa de 30 x 30 casillas desde (a,
 * b), a 8 pixeles por casilla: primero el suelo (g_mapa.suelo) y despues lo que va
 * encima (g_mapa.dibujos, semitransparente): las texturas igual que el suelo y los
 * dibujos de g_mapa.hojas a la cuarta parte, centrados y apoyados abajo. Al final
 * deja en g_plano_kain_x y g_plano_kain_y el sitio de Kain en la pantalla. */
void Plano_DibujaZona(int a, int b)
{
    POLY_GT4 abajo;
    POLY_GT4 encima;
    POLY_GT4 *p = &abajo;
    POLY_GT4 *q = &encima;
    int x;
    int y;
    int t;
    int pag;
    int fila;
    int col;
    unsigned char u;
    unsigned char v;
    int w;
    int h;
    int dx;
    int dy;
    int lado = 8;
    int lim = 30;
    int x0 = a;
    int y0 = b;

    Poligono_IniciaGT4(p, 0, 0);
    Poligono_IniciaGT4(q, 1, 0);
    for (x = x0; x < x0 + lim; x++) {
        for (y = y0; y < y0 + lim; y++) {
            t = g_mapa.suelo[x][y];
            if (t == -1) {
                continue;
            }
            col = t & 7;
            pag = t >> 6;
            fila = (t - pag * 64) >> 3;
            p->clut = g_huecos_clut[pag];
            p->tpage = g_huecos_pagina[pag];
            p->u0 = col << 5;
            p->v0 = fila << 5;
            p->u1 = p->u0 + 31;
            p->v1 = p->v0;
            p->u2 = p->u0;
            p->v2 = p->v0 + 31;
            p->u3 = p->u0 + 31;
            p->v3 = p->v0 + 31;
            p->x0 = (x - x0) * lado;
            p->y0 = (y - y0) * lado;
            p->x1 = p->x0 + lado;
            p->y1 = p->y0;
            p->x2 = p->x0;
            p->y2 = p->y0 + lado;
            p->x3 = p->x0 + lado;
            p->y3 = p->y0 + lado;
            Luz_PoneEnPoligono(p, x, y);
            DrawPrim(p);
        }
    }
    for (x = x0; x < x0 + lim; x++) {
        for (y = y0; y < y0 + lim; y++) {
            t = g_mapa.dibujos[x][y];
            if (t == -1) {
                continue;
            }
            if (t & 0x8000) {
                pag = (t & 0x3FF) >> 6;
                q->clut = g_huecos_clut[pag];
                q->tpage = g_huecos_pagina[pag];
                u = g_mapa.hojas[pag][t & 0x1F].u;
                v = g_mapa.hojas[pag][t & 0x1F].v;
                w = g_mapa.hojas[pag][t & 0x1F].w;
                h = g_mapa.hojas[pag][t & 0x1F].h;
                q->u0 = u;
                q->v0 = v;
                dx = (w >> 3) - 4;
                q->x0 = (x - x0) * lado - dx;
                dy = (h >> 2) - 8;
                q->y0 = (y - y0) * lado - dy;
                q->u1 = q->u0 + w;
                q->v1 = q->v0;
                q->u2 = q->u0;
                q->v2 = q->v0 + h;
                q->u3 = q->u0 + w;
                q->v3 = q->v0 + h;
                q->x1 = q->x0 + (w >> 2);
                q->y1 = q->y0;
                q->x2 = q->x0;
                q->y2 = q->y0 + (h >> 2);
                q->x3 = q->x0 + (w >> 2);
                q->y3 = q->y0 + (h >> 2);
            } else if (!(t & 0x800)) {
                t &= 0x3FF;
                col = t & 7;
                pag = t >> 6;
                fila = (t - pag * 64) >> 3;
                q->clut = g_huecos_clut[pag];
                q->tpage = g_huecos_pagina[pag];
                q->x0 = (x - x0) * lado;
                q->y0 = (y - y0) * lado;
                q->x1 = q->x0 + lado;
                q->y1 = q->y0;
                q->x2 = q->x0;
                q->y2 = q->y0 + lado;
                q->x3 = q->x0 + lado;
                q->y3 = q->y0 + lado;
                q->u0 = col << 5;
                q->v0 = fila << 5;
                q->u1 = q->u0 + 31;
                q->v1 = q->v0;
                q->u2 = q->u0;
                q->v2 = q->v0 + 31;
                q->u3 = q->u0 + 31;
                q->v3 = q->v0 + 31;
            }
            Luz_PoneEnPoligono(q, x, y);
            DrawPrim(q);
        }
    }
    g_plano_kain_x = (lado >> 1) + ((g_kain->px >> 21) - x0) * lado;
    g_plano_kain_y = (lado >> 1) + ((g_kain->py >> 21) - y0) * lado;
}
