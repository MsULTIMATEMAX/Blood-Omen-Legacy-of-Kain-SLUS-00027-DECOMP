#include "funciones.h"

/* 0x80023AF0: hermana de Recogida_DibujaVida para la entrada i de
 * g_mapa.recogidas: dibuja el POLY_FT4 g_poli_energia_max (tamano segun el paso
 * c) y detras el POLY_F4 g_poli_energia_max_fondo. Al final ilumina la casilla
 * con Luz_Ilumina y el color g_paleta_tramo[g_energia_max_color / 8] (5 bits
 * por componente). */
void Recogida_DibujaEnergiaMax(int i)
{
    int x;
    int y;
    int c;
    int f;
    int w;
    int h;
    unsigned int v;
    int k;
    int col;
    short px;
    int r;
    int g;
    int b;

    v = g_mapa.recogidas[i].salto;
    x = g_mapa.recogidas[i].x;
    y = g_mapa.recogidas[i].y;
    c = v & 0x1F;
    w = (g_escala * 19) >> 12;
    h = (g_escala * 23) >> 12;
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
        Poligono_ColocaFT4(&g_poli_energia_max, ((x << 5) + 0x10 + g_salto_x[f - 1][c >> 1]) << 16,
                      ((y << 5) + g_salto_y[c >> 1] - g_energia_max_y) << 16, w, h, 0);
    } else {
        Poligono_ColocaFT4(&g_poli_energia_max, ((x << 5) + 0x10) << 16, ((y << 5) - g_energia_max_y) << 16, w, h, 0);
    }
    px = g_poli_energia_max.x0;
    g_poli_energia_max.u0 = 0;
    g_poli_energia_max.v0 = 0x60;
    g_poli_energia_max.u1 = 0x13;
    g_poli_energia_max.v1 = 0x60;
    g_poli_energia_max.u2 = 0;
    g_poli_energia_max.v2 = 0x77;
    g_poli_energia_max.u3 = 0x13;
    g_poli_energia_max.v3 = 0x77;
    h = (g_escala * 14) >> 12;
    g_poli_energia_max_fondo.x0 = px + 1;
    g_poli_energia_max_fondo.y0 = g_poli_energia_max.y0 + (((g_energia_max_y >> 1) + 8) * g_escala >> 12);
    g_poli_energia_max_fondo.x1 = px + 1 + w;
    g_poli_energia_max_fondo.y1 = g_poli_energia_max_fondo.y0;
    g_poli_energia_max_fondo.x2 = px + 1;
    g_poli_energia_max_fondo.y2 = g_poli_energia_max_fondo.y0 + h;
    g_poli_energia_max_fondo.x3 = px + 1 + w;
    g_poli_energia_max_fondo.y3 = g_poli_energia_max_fondo.y0 + h;
    g_poli_energia_max_fondo.x0 += 2;
    g_poli_energia_max_fondo.x1 += 2;
    g_poli_energia_max_fondo.y0 += g_energia_max_y >> 2;
    g_poli_energia_max_fondo.y1 += g_energia_max_y >> 2;
    g_poli_energia_max_fondo.y2 += g_energia_max_y >> 2;
    g_poli_energia_max_fondo.y3 += g_energia_max_y >> 2;
    DrawPrim(&g_poli_energia_max_fondo);
    DrawPrim(&g_poli_energia_max);
    col = g_paleta_tramo[g_energia_max_color >> 3];
    g = (col >> 5) & 0x1F;
    r = col & 0x1F;
    b = (col >> 10) & 0x1F;
    Luz_Ilumina(2, 2, x, y, r, g, b, ALUMBRA_CUADRO, 0);
    g_mapa.recogidas[i].salto = c + (f << 5);
}
