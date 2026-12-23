#include "funciones.h"

/* 0x80023048: como Recogida_DibujaVida, para las de energia de g_mapa.recogidas,
 * RECOGIDA_ENERGIA_80 a RECOGIDA_ENERGIA_400 (t = estado - RECOGIDA_ENERGIA_80): dibuja
 * g_poli_energia con el ancho y la u de las tablas locales ancho y u (en .sdata) y llama a
 * Luz_Ilumina con el color rgb[t] (tabla local en .rodata). */
void Recogida_DibujaEnergia(int t, int i)
{
    unsigned char ancho[5] = { 20, 22, 24, 26, 28 };
    unsigned char u[5] = { 0, 20, 42, 66, 92 };
    unsigned char rgb[5][3] = { { 31, 0, 31 }, { 0, 0, 31 }, { 0, 31, 0 }, { 31, 31, 0 }, { 31, 0, 0 } };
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
    k = g_mapa.recogidas[i].lado;
    f = v >> 5;
    w = (ancho[t] * g_escala) >> 12;
    h = (g_escala * 45) >> 12;
    if (g_salto_cuenta >= 3 && c >= 2) {
        if (c < 0x1C) {
            c++;
        }
        g_salto_dado = 1;
    }
    if (k != 0) {
        w = w * c / 28;
        h = h * c / 28;
        Poligono_ColocaFT4(&g_poli_energia, ((x << 5) + 0x10 + g_salto_x[f - 1][c >> 1] + g_energia_x) << 16,
                      ((y << 5) + g_salto_y[c >> 1] + g_energia_y) << 16, w, h, 0);
    } else {
        Poligono_ColocaFT4(&g_poli_energia, ((x << 5) + 0x10 + g_energia_x) << 16,
                      ((y << 5) + g_energia_y) << 16, w, h, 0);
    }
    g_poli_energia.u0 = u[t];
    g_poli_energia.v0 = 0x82;
    g_poli_energia.u1 = u[t] + ancho[t];
    g_poli_energia.v1 = 0x82;
    g_poli_energia.u2 = u[t];
    g_poli_energia.v2 = 0xAF;
    g_poli_energia.u3 = u[t] + ancho[t];
    g_poli_energia.v3 = 0xAF;
    g_poli_energia.clut = 0x34F0;
    DrawPrim(&g_poli_energia);
    Luz_Ilumina(2, 2, x, y, rgb[t][0], rgb[t][1], rgb[t][2], ALUMBRA_CUADRO, 0);
    g_mapa.recogidas[i].salto = c + (f << 5);
}
