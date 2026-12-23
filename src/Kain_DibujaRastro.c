#include "funciones.h"

/* 0x80025474: rastro de Kain. Cada 4 llamadas (cuenta g_rastro_cuenta) corre las
 * g_rastro_copias copias de g_rastro una posicion, guarda en la ultima la
 * posicion, la ficha y la pagina actuales de Kain, y coloca todas las copias
 * (Poligono_ColocaCuadroFT4, y Poligono_VolteaFT4 si la direccion de Kain era 5
 * o mas) con un gris que se apaga hacia las mas viejas. Despues dibuja Kain y
 * las copias (las copias primero si la direccion de Kain va de 2 a 6). */
void Kain_DibujaRastro(void)
{
    int i;
    int c;
    unsigned char v;
    Rastro *r;

    c = g_rastro_cuenta--;
    if (c == 0) {
        g_rastro_cuenta = 3;
        for (i = 0; i < g_rastro_copias - 1; i++) {
            g_rastro[i] = g_rastro[i + 1];
        }
        g_rastro[g_rastro_copias - 1].px = g_kain->px;
        g_rastro[g_rastro_copias - 1].py = g_kain->py;
        g_rastro[g_rastro_copias - 1].f = &g_kain->fichas[g_kain->cuadro];
        g_rastro[g_rastro_copias - 1].pix = g_kain->pixeles;
        r = g_rastro;
        g_rastro[g_rastro_copias - 1].giro = g_kain->dir >= DIR_ABAJO_IZQUIERDA;
        for (i = 0; i < g_rastro_copias; r++, i++) {
            Poligono_ColocaCuadroFT4(&r->prim, r->px, r->py, r->f);
            if (r->giro != 0) {
                Poligono_VolteaFT4(&r->prim, r->f->x, r->f->ancho);
            }
            v = 0xC0 - (g_rastro_copias - i) * 144 / g_rastro_copias;
            r->prim.r0 = v;
            r->prim.g0 = v;
            r->prim.b0 = v;
        }
    }
    if (g_kain->dir >= DIR_DERECHA && g_kain->dir <= DIR_IZQUIERDA) {
        for (i = 0; i < g_rastro_copias; i++) {
            Sprite_SubeCuadro(g_rastro[i].pix, g_rastro[i].f, 0, g_kain_bits == 8);
            DrawPrim(&g_rastro[i]);
        }
        Sprite_SubeCuadro(g_kain->pixeles, &g_kain->fichas[g_kain->cuadro], 0, g_kain_bits == 8);
        DrawPrim(&g_kain->prim);
    } else {
        Sprite_SubeCuadro(g_kain->pixeles, &g_kain->fichas[g_kain->cuadro], 0, g_kain_bits == 8);
        DrawPrim(&g_kain->prim);
        for (i = 0; i < g_rastro_copias; i++) {
            Sprite_SubeCuadro(g_rastro[i].pix, g_rastro[i].f, 0, g_kain_bits == 8);
            DrawPrim(&g_rastro[i]);
        }
    }
}
