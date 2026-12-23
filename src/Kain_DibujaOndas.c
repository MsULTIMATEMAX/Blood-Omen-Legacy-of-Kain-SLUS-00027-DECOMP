#include "funciones.h"

/* 0x8004A55C: dibuja el POLY_FT4 g_poli_ondas (cuadro g_ondas_cuadro de 4, de
 * 32x8 en la textura, pagina de 4 bits en (0x3C0, 0), paleta 0x3E70) centrado
 * sobre Kain, h pixeles por encima, escalado por g_escala. Al azar (1 de 16
 * veces, Azar_DeTabla) pasa al cuadro siguiente. */
void Kain_DibujaOndas(int h)
{
    g_poli_ondas.u0 = 0x34;
    g_poli_ondas.u1 = 0x54;
    g_poli_ondas.u3 = 0x54;
    g_poli_ondas.u2 = 0x34;
    g_poli_ondas.clut = 0x3E70;
    g_poli_ondas.v0 = g_ondas_cuadro * 8 + 0x60;
    g_poli_ondas.v1 = g_ondas_cuadro * 8 + 0x60;
    g_poli_ondas.v2 = g_ondas_cuadro * 8 + 0x68;
    g_poli_ondas.v3 = g_ondas_cuadro * 8 + 0x68;
    g_poli_ondas.tpage = GetTPage(COLORES_8BITS, MEZCLA_SUMA_CUARTO, 0x3C0, 0);
    Poligono_ColocaFT4(&g_poli_ondas, g_kain->px - g_camara_antes_px, g_kain->py - g_camara_antes_py - (h << 16),
                  (g_escala << 5) >> 12, (g_escala << 5) >> 14, 0);
    DrawPrim(&g_poli_ondas);
    if (Azar_DeTabla() < 16) {
        g_ondas_cuadro = (g_ondas_cuadro + 1) & 3;
    }
}
