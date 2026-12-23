#include "funciones.h"

/* 0x8002446C: dibuja el POLY_FT4 g_poli_sin_luz sobre la casilla (x, y) de la
 * entrada i de g_mapa.recogidas, con un tamano que depende de n (y de lado) y de
 * g_escala. Si lado no es 0 lo desplaza con las tablas g_salto_x y
 * g_salto_y y escala el tamano por el paso c (salto & 0x1F) / 28. Con
 * g_salto_cuenta >= 3 avanza el paso hasta 0x1C y pone g_salto_dado. Las
 * coordenadas de textura dependen de lado. */
void Recogida_DibujaSinLuz(int i, int n, int lado)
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
    k = g_mapa.recogidas[i].lado;
    c = v & 0x1F;
    f = v >> 5;
    if (lado != 0) {
        w = ((n * 3 + 0x10) * g_escala) >> 12;
    } else {
        w = ((n * 3 + 0x1A) * g_escala) >> 12;
    }
    h = ((n * 5 + 0x22) * g_escala) >> 12;
    if (g_salto_cuenta >= 3 && c >= 2) {
        if (c < 0x1C) {
            c++;
        }
        g_salto_dado = 1;
    }
    if (k != 0) {
        w = w * c / 28;
        h = h * c / 28;
        Poligono_ColocaFT4(&g_poli_sin_luz, ((x << 5) + 0x10 + g_salto_x[f - 1][c >> 1]) << 16,
                      ((y << 5) + g_salto_y[c >> 1]) << 16, w, h, 0);
    } else {
        Poligono_ColocaFT4(&g_poli_sin_luz, ((x << 5) + 0x10) << 16, (y << 5) << 16, w, h, 0);
    }
    if (lado != 0) {
        g_poli_sin_luz.u0 = 0x6E;
        g_poli_sin_luz.v0 = 0x60;
        g_poli_sin_luz.u1 = 0x7E;
        g_poli_sin_luz.v1 = 0x60;
        g_poli_sin_luz.u2 = 0x6E;
        g_poli_sin_luz.v2 = 0x82;
        g_poli_sin_luz.u3 = 0x7E;
        g_poli_sin_luz.v3 = 0x82;
    } else {
        g_poli_sin_luz.u0 = 0x54;
        g_poli_sin_luz.v0 = 0x60;
        g_poli_sin_luz.u1 = 0x6D;
        g_poli_sin_luz.v1 = 0x60;
        g_poli_sin_luz.u2 = 0x54;
        g_poli_sin_luz.v2 = 0x82;
        g_poli_sin_luz.u3 = 0x6D;
        g_poli_sin_luz.v3 = 0x82;
    }
    DrawPrim(&g_poli_sin_luz);
    g_mapa.recogidas[i].salto = c + (f << 5);
}
