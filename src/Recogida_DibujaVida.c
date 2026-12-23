#include "funciones.h"

/* 0x80023544: como Recogida_DibujaSinLuz, pero con el POLY_FT4 g_poli_vida, otro
 * tamano, el desplazamiento g_vida_x/g_vida_y, la paleta 0x34F0 y una
 * llamada a Luz_Ilumina al final. */
void Recogida_DibujaVida(int i, int n)
{
    int x;
    int y;
    int c;
    int f;
    int w;
    int h;
    unsigned int v;
    int k;

    w = ((n * 3 + 0x16) * g_escala) >> 12;
    h = ((n * 5 + 0x22) * g_escala) >> 12;
    v = g_mapa.recogidas[i].salto;
    x = g_mapa.recogidas[i].x;
    y = g_mapa.recogidas[i].y;
    k = g_mapa.recogidas[i].lado;
    c = v & 0x1F;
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
        Poligono_ColocaFT4(&g_poli_vida, ((x << 5) + 0x10 + g_salto_x[f - 1][c >> 1] + g_vida_x) << 16,
                      ((y << 5) + g_salto_y[c >> 1] + g_vida_y) << 16, w, h, 0);
    } else {
        Poligono_ColocaFT4(&g_poli_vida, ((x << 5) + 0x10 + g_vida_x) << 16,
                      ((y << 5) + g_vida_y) << 16, w, h, 0);
    }
    g_poli_vida.u0 = 0x56;
    g_poli_vida.v0 = 0x60;
    g_poli_vida.u1 = 0x6C;
    g_poli_vida.v1 = 0x60;
    g_poli_vida.u2 = 0x56;
    g_poli_vida.v2 = 0x82;
    g_poli_vida.u3 = 0x6C;
    g_poli_vida.v3 = 0x82;
    g_poli_vida.clut = 0x34F0;
    DrawPrim(&g_poli_vida);
    Luz_Ilumina(2, 2, x, y, 0x1F, 5, 5, ALUMBRA_CUADRO, 0);
    g_mapa.recogidas[i].salto = c + (f << 5);
}
