#include "funciones.h"

/* 0x80024098: como Recogida_DibujaSinLuz, para RECOGIDA_VIDA_MAX (Recogida_Dibuja): dibuja el
 * POLY_FT4 g_poli_vida_max (20 x 42 por la escala g_escala) sobre la casilla (x, y) de la entrada
 * i, subido g_vida_max_y pixeles, y le pone luz con Luz_Ilumina. Si lado no es 0 lo desplaza con
 * las tablas g_salto_x y g_salto_y y lo encoge segun el paso c (salto & 0x1F) / 28. Con
 * g_salto_cuenta >= 3 avanza el paso hasta 0x1C y pone g_salto_dado. */
void Recogida_DibujaVidaMax(int i)
{
    int x;
    int y;
    int c;
    int f;
    int w;
    int h;
    unsigned int v;
    int k;

    v = g_mapa.recogidas[i].salto;
    x = g_mapa.recogidas[i].x;
    y = g_mapa.recogidas[i].y;
    c = v & 0x1F;
    h = (g_escala * 42) >> 12;
    w = (g_escala * 20) >> 12;
    k = g_mapa.recogidas[i].lado;
    f = v >> 5;
    if (g_salto_cuenta >= 3 && c >= 2) {
        if (c < 0x1C) {
            c++;
        }
        g_salto_dado = 1;
    }
    if (k != 0) {
        w = w * c / 28;
        h = h * c / 28;
        Poligono_ColocaFT4(&g_poli_vida_max, ((x << 5) + 0x10 + g_salto_x[f - 1][c >> 1]) << 16,
                      ((y << 5) + g_salto_y[c >> 1] - g_vida_max_y) << 16,
                      w, h, 0);
    } else {
        Poligono_ColocaFT4(&g_poli_vida_max, ((x << 5) + 0x10) << 16,
                      ((y << 5) - g_vida_max_y) << 16, w, h, 0);
    }
    g_poli_vida_max.u0 = 0x6C;
    g_poli_vida_max.v0 = 0x58;
    g_poli_vida_max.u1 = 0x80;
    g_poli_vida_max.v1 = 0x58;
    g_poli_vida_max.u2 = 0x6C;
    g_poli_vida_max.v2 = 0x82;
    g_poli_vida_max.u3 = 0x80;
    g_poli_vida_max.v3 = 0x82;
    DrawPrim(&g_poli_vida_max);
    Luz_Ilumina(2, 2, x, y, 0x1F, 0x1F, 5, ALUMBRA_CUADRO, 0);
    g_mapa.recogidas[i].salto = c + (f << 5);
}
