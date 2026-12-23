#include "funciones.h"

/* 0x8003DB7C: animacion n de g_llamas (12 x 36 pixeles, 8 cuadros de 5 pasos). Parada (paso 0)
 * empieza mas o menos una de cada 200 veces en un sitio al azar cerca de Kain, con Luz_Ilumina y un
 * sonido (SONIDO_FLAMESW o SONIDO_FLAMESW2). Con kain va sobre Kain (paso desde 0x40, 50 pixeles
 * mas arriba). La dibuja con el POLY_FT4 g_poli_llama y suelta particulas al pie
 * (Particula_DibujaHumo, grupo 0x40). Acaba a los 40 pasos. */
void Particula_AnimaLlama(int n, int kain)
{
    Llama *p;
    int w;
    int h;
    int x;
    int y;

    p = &g_llamas[n];
    if (p->paso == 0 && Azar_Entre(0, 200) != 0 && kain == 0) {
        return;
    }
    w = (g_escala * 12) >> 12;
    h = (g_escala * 36) >> 12;
    if (p->paso == 0 && kain == 0) {
        p->x = (Azar_Entre(-120, 120) << 16) + g_kain->px;
        p->y = (Azar_Entre(-120, 120) << 16) + g_kain->py;
        Luz_Ilumina(3, 3, p->x >> 21, p->y >> 21, 0x1F, 0xF, 0xF, ALUMBRA_CUADRO, 0);
        Sonido_TocaEn(Azar_DeTabla() < 0x32 ? SONIDO_FLAMESW : SONIDO_FLAMESW2, 0x800, p->x >> 21, p->y >> 21);
    }
    if (p->paso > 0x40 || kain != 0) {
        if (kain != 0) {
            p->paso = 0x40;
        }
        p->x = g_kain->px;
        p->y = g_kain->py - (50 << 16);
    }
    x = (((p->x >> 16) * g_escala) >> 12) - ((g_vista_px * g_escala) >> 12);
    y = (((p->y >> 16) * g_escala) >> 12) - ((g_vista_py * g_escala) >> 12);
    g_poli_llama.r0 = 0x80;
    g_poli_llama.g0 = 0x80;
    g_poli_llama.b0 = 0x80;
    g_poli_llama.x0 = x;
    g_poli_llama.y0 = y;
    g_poli_llama.x1 = x + w;
    g_poli_llama.y1 = y;
    g_poli_llama.x2 = x;
    g_poli_llama.y2 = y + h;
    g_poli_llama.x3 = x + w;
    g_poli_llama.y3 = y + h;
    g_poli_llama.u0 = (p->paso & 0x3F) / 5 * 12;
    g_poli_llama.v0 = 0x68;
    g_poli_llama.u1 = (p->paso & 0x3F) / 5 * 12 + 12;
    g_poli_llama.v1 = 0x68;
    g_poli_llama.u2 = (p->paso & 0x3F) / 5 * 12;
    g_poli_llama.v2 = 0x8C;
    g_poli_llama.u3 = (p->paso & 0x3F) / 5 * 12 + 12;
    g_poli_llama.v3 = 0x8C;
    DrawPrim(&g_poli_llama);
    if ((p->paso & 0x3F) < 0x10 && (p->paso & 1)) {
        Particula_DibujaHumo(1, 0, p->x + 0x80000, p->y + 0x200000, 0x40);
    } else {
        Particula_DibujaHumo(0, 0, p->x + 0x80000, p->y + 0x200000, 0x40);
    }
    p->paso++;
    if ((p->paso & 0x3F) >= 0x28) {
        p->paso = 0;
    }
}
