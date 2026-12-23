#include "funciones.h"

/* 0x800181D0: dibuja las casillas altas del mapa visible, por filas de abajo
 * arriba, en las tablas de una entrada b->ot_uno (una por fila); Mapa_DibujaBajas
 * va antes, con ot0, ot1 y ot2. Gasta poligonos POLY_GT4 de g_poligono_libre con la
 * luz de su casilla (Luz_PoneEnPoligono). Segun el valor de cada casilla en
 * g_mapa.dibujos (-1, nada):
 * - con el bit 0x8000, un dibujo suelto de g_mapa.hojas (pagina de los bits 6 a 9,
 *   numero en los 5 bajos) centrado en la casilla y apoyado en su borde de
 *   abajo;
 * - con el bit 0x1000 (o en la ultima fila), un cuadro de 32 x 32 y encima de
 *   el, en la misma tabla, los de las casillas de arriba hasta la primera que
 *   tenga alguno de los bits 0x7000. */
void Mapa_DibujaAltas(EntornoMapa *e, BuferDibujo *b)
{
    int i, j, n;
    int h;
    int c;
    int u, v;
    int w, a;
    int sw, sh;
    int ur, vr;

    for (j = g_vista_y + g_casillas_vista + 4; j >= g_vista_y; j--) {
        for (i = g_vista_x + g_casillas_vista + 2; i > g_vista_x - 2; i--) {
            c = g_mapa.dibujos[i][j];
            if (c == -1) {
                continue;
            }
            if (c & 0x8000) {
                h = (c & 0x3FF) >> 6;
                g_poligono_libre->clut = g_huecos_clut[h];
                g_poligono_libre->tpage = g_huecos_pagina[h];
                ur = g_mapa.hojas[h][c & 0x1F].u;
                vr = g_mapa.hojas[h][c & 0x1F].v;
                w = g_mapa.hojas[h][c & 0x1F].w;
                a = g_mapa.hojas[h][c & 0x1F].h;
                sw = (w * g_escala) >> 12;
                sh = (a * g_escala) >> 12;
                g_poligono_libre->u0 = ur;
                g_poligono_libre->v0 = vr;
                g_poligono_libre->u1 = g_poligono_libre->u0 + w;
                g_poligono_libre->v1 = g_poligono_libre->v0;
                g_poligono_libre->u2 = g_poligono_libre->u0;
                g_poligono_libre->v2 = g_poligono_libre->v0 + a;
                g_poligono_libre->u3 = g_poligono_libre->u0 + w;
                g_poligono_libre->v3 = g_poligono_libre->v0 + a;
                Luz_PoneEnPoligono(g_poligono_libre, i, j);
                g_poligono_libre->x0 = (i - g_vista_x) * g_lado_casilla + e->x + ((g_escala * 16) >> 12) - (sw >> 1);
                g_poligono_libre->y0 = (j - g_vista_y) * g_lado_casilla + e->y + ((g_escala * 32) >> 12) - sh;
                g_poligono_libre->x1 = g_poligono_libre->x0 + sw;
                g_poligono_libre->y1 = g_poligono_libre->y0;
                g_poligono_libre->x2 = g_poligono_libre->x0;
                g_poligono_libre->y2 = g_poligono_libre->y0 + sh;
                g_poligono_libre->x3 = g_poligono_libre->x0 + sw;
                g_poligono_libre->y3 = g_poligono_libre->y0 + sh;
                AddPrim(&b->ot_uno[j - g_vista_y], g_poligono_libre);
                g_poligono_libre++;
            } else if (i >= g_vista_x && i <= g_vista_x + g_casillas_vista
                       && ((c & 0x1000) || j == g_vista_y + g_casillas_vista)) {
                c &= 0x3FF;
                h = c >> 6;
                v = (c - h * 64) >> 3;
                u = c & 7;
                g_poligono_libre->clut = g_huecos_clut[h];
                g_poligono_libre->tpage = g_huecos_pagina[h];
                g_poligono_libre->x0 = (i - g_vista_x) * g_lado_casilla + e->x;
                g_poligono_libre->y0 = (j - g_vista_y) * g_lado_casilla + e->y;
                g_poligono_libre->x1 = g_poligono_libre->x0 + g_lado_casilla;
                g_poligono_libre->y1 = g_poligono_libre->y0;
                g_poligono_libre->x2 = g_poligono_libre->x0;
                g_poligono_libre->y2 = g_poligono_libre->y0 + g_lado_casilla;
                g_poligono_libre->x3 = g_poligono_libre->x0 + g_lado_casilla;
                g_poligono_libre->y3 = g_poligono_libre->y0 + g_lado_casilla;
                Luz_PoneEnPoligono(g_poligono_libre, i, j);
                g_poligono_libre->u0 = u * 32;
                g_poligono_libre->v0 = v * 32;
                g_poligono_libre->u1 = g_poligono_libre->u0 + 31;
                g_poligono_libre->v1 = g_poligono_libre->v0;
                g_poligono_libre->u2 = g_poligono_libre->u0;
                g_poligono_libre->v2 = g_poligono_libre->v0 + 31;
                g_poligono_libre->u3 = g_poligono_libre->u0 + 31;
                g_poligono_libre->v3 = g_poligono_libre->v0 + 31;
                AddPrim(&b->ot_uno[j - g_vista_y], g_poligono_libre);
                g_poligono_libre++;
                n = 1;
                c = g_mapa.dibujos[i][j - n];
                while (!(c & 0x1000) && !(c & 0x6000)) {
                    if (j - n < g_vista_y) {
                        break;
                    }
                    c &= 0x3FF;
                    u = c & 7;
                    h = c >> 6;
                    v = (c - h * 64) >> 3;
                    g_poligono_libre->clut = g_huecos_clut[h];
                    g_poligono_libre->tpage = g_huecos_pagina[h];
                    Luz_PoneEnPoligono(g_poligono_libre, i, j - n);
                    g_poligono_libre->x0 = (i - g_vista_x) * g_lado_casilla + e->x;
                    g_poligono_libre->y0 = (j - g_vista_y - n) * g_lado_casilla + e->y;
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
                    AddPrim(&b->ot_uno[j - g_vista_y], g_poligono_libre);
                    g_poligono_libre++;
                    n++;
                    c = g_mapa.dibujos[i][j - n];
                }
            }
        }
    }
}
