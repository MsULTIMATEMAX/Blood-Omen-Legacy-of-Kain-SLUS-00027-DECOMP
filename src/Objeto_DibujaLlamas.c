#include "variables.h"

/* 0x80036144: dibuja g_llamas_cuantas animaciones de 12 x 36 (las de
 * Particula_AnimaLlama, con el POLY_FT4 g_poli_llama) sobre el dibujo del
 * objeto o, cada una en su sitio (g_llamas_x, g_llamas_y) y con su cuadro (8
 * cuadros de 5 pasos, g_llamas_paso). Todo a la escala g_escala. El color baja
 * 2 cada vez que una vuelve a empezar. */
void Objeto_DibujaLlamas(Objeto *o)
{
    FichaCuadro *f;
    long v[2];
    int x;
    int y;
    int w;
    int z;
    int h;
    int i;

    z = g_escala;
    x = (((o->px >> 16) * g_escala) >> 12) - ((g_vista_px * g_escala) >> 12);
    y = (((o->py >> 16) * g_escala) >> 12) - ((g_vista_py * g_escala) >> 12);
    f = g_personajes_sprite[o->plantilla].fichas + o->cuadro;
    v[0] = x + ((f->x * g_escala) >> 12);
    h = (z * 36) >> 12;
    v[1] = y + ((f->y * g_escala) >> 12) - h;
    w = (z * 12) >> 12;
    for (i = 0; i < g_llamas_cuantas; i++) {
        if (g_llamas_paso[i] == 0) {
            if (g_poli_llama.r0 != 0) {
                g_poli_llama.r0 -= 2;
            }
            if (g_poli_llama.g0 != 0) {
                g_poli_llama.g0 -= 2;
            }
            if (g_poli_llama.b0 != 0) {
                g_poli_llama.b0 -= 2;
            }
        }
        g_poli_llama.x0 = v[0] + ((g_escala * g_llamas_x[i]) >> 12);
        g_poli_llama.y0 = v[1] + ((g_escala * g_llamas_y[i]) >> 12);
        g_poli_llama.x1 = v[0] + ((g_escala * g_llamas_x[i]) >> 12) + w;
        g_poli_llama.y1 = v[1] + ((g_escala * g_llamas_y[i]) >> 12);
        g_poli_llama.x2 = v[0] + ((g_escala * g_llamas_x[i]) >> 12);
        g_poli_llama.y2 = v[1] + ((g_escala * g_llamas_y[i]) >> 12) + h;
        g_poli_llama.x3 = v[0] + ((g_escala * g_llamas_x[i]) >> 12) + w;
        g_poli_llama.y3 = v[1] + ((g_escala * g_llamas_y[i]) >> 12) + h;
        g_poli_llama.u0 = g_llamas_paso[i] / 5 * 12;
        g_poli_llama.v0 = 0x68;
        g_poli_llama.u1 = g_llamas_paso[i] / 5 * 12 + 12;
        g_poli_llama.v1 = 0x68;
        g_poli_llama.u2 = g_llamas_paso[i] / 5 * 12;
        g_poli_llama.v2 = 0x8C;
        g_poli_llama.u3 = g_llamas_paso[i] / 5 * 12 + 12;
        g_poli_llama.v3 = 0x8C;
        DrawPrim(&g_poli_llama);
        g_llamas_paso[i]++;
        g_llamas_paso[i] %= 40;
    }
}
