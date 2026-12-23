#include "funciones.h"

/* 0x80022CC8: como Recogida_DibujaEnergia, para las entradas de g_mapa.recogidas que son tesoros (t
 * = estado - RECOGIDA_TESORO; con a distinto de 0, t = 3 y g_recogida_cara vale 0 mientras dibuja).
 * Coloca g_poli_carta con Poligono_ColocaFT4 (ancho segun g_recogida_giro, escalado por c / 14 si c
 * >= 2), le pone u y v segun t y g_recogida_cara, ajusta el marco g_poli_carta_sombra a su
 * alrededor (ancho segun g_recogida_giro_sombra) y dibuja g_inv_modos[9], g_poli_carta_sombra y
 * g_poli_carta. */
void Recogida_DibujaObjeto(Recogida *e, int a)
{
    int c;
    int t;
    int x;
    int y;
    int f;
    int w;
    int h;
    int g;

    c = e->salto & 0x1F;
    t = e->estado - RECOGIDA_TESORO;
    x = e->x;
    y = e->y;
    if (a != 0) {
        g = g_recogida_cara;
        t = 3;
        g_recogida_cara = 0;
    }
    w = (g_recogida_giro * g_escala) >> 12;
    h = (g_escala * 48) >> 12;
    f = e->salto >> 5;
    if (g_salto_cuenta >= 3 && c >= 2) {
        if (c < 14) {
            c++;
        }
        g_salto_dado = 1;
    }
    if (c >= 2) {
        w = w * c / 14;
        h = h * c / 14;
    }
    if (e->lado != 0) {
        Poligono_ColocaFT4(&g_poli_carta, ((x << 5) + g_salto_x[f - 1][c >> 1] + 0x10) << 16,
                      ((y << 5) + g_salto_y[c] - 0x10) << 16, w, h, 0);
    } else {
        Poligono_ColocaFT4(&g_poli_carta, ((x << 5) + 0x10) << 16, ((y << 5) - 0x10) << 16, w, h, 0);
    }
    g_poli_carta.u0 = t * 32;
    g_poli_carta.u1 = t * 32 + 32;
    g_poli_carta.u2 = t * 32;
    g_poli_carta.u3 = t * 32 + 32;
    w = ((g_recogida_giro_sombra + 8) * g_escala) >> 12;
    g_poli_carta_sombra.x0 = g_poli_carta.x0 + 2;
    g_poli_carta_sombra.y0 = g_poli_carta.y0 + 4;
    g_poli_carta_sombra.x1 = g_poli_carta.x0 + 2 + w;
    g_poli_carta_sombra.y1 = g_poli_carta.y0 + 4;
    g_poli_carta_sombra.x2 = g_poli_carta.x0 + 2;
    g_poli_carta_sombra.y2 = g_poli_carta.y0 + 4 + h;
    g_poli_carta_sombra.x3 = g_poli_carta.x0 + 2 + w;
    g_poli_carta_sombra.y3 = g_poli_carta.y0 + 4 + h;
    g_poli_carta_sombra.x0 += 12;
    g_poli_carta_sombra.y0 += 16;
    g_poli_carta_sombra.x1 += 12;
    g_poli_carta_sombra.y1 += 16;
    g_poli_carta.v0 = g_recogida_cara * 48;
    g_poli_carta.v1 = g_recogida_cara * 48;
    g_poli_carta.v2 = g_recogida_cara * 48 + 48;
    g_poli_carta.v3 = g_recogida_cara * 48 + 48;
    if (a == 0) {
        g_poli_carta.clut = getClut(0x300, t + g_recogida_cara * 3 + 0xD4);
    } else {
        g_poli_carta.clut = 0x34F0;
        g_recogida_cara = g;
    }
    DrawPrim(&g_inv_modos[9]);
    DrawPrim(&g_poli_carta_sombra);
    e->salto = c + (f << 5);
    DrawPrim(&g_poli_carta);
}
