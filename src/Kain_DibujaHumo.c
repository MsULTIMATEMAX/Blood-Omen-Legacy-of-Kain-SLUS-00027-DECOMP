#include "funciones.h"

/* 0x8004A2B8: 12 particulas (g_humo) que suben desde Kain y crecen hasta
 * 32; las dibuja con g_poli_humo. Con nuevo crea a veces una mas. Con rojo
 * cambia el color de g_poli_ondas (no el de g_poli_humo, que es la que dibuja) y
 * deja que la primitiva use su color propio mientras dibuja. */
void Kain_DibujaHumo(int nuevo, int rojo, int tipo)
{
    Humo *p;
    int i;
    int s;

    p = g_humo[0];
    g_humo_vivas = 0;
    if (rojo != 0) {
        g_poli_ondas.r0 = 0x8C;
        g_poli_ondas.g0 = 0x1E;
        g_poli_ondas.b0 = 0x1E;
        setShadeTex(&g_poli_humo, 0);
    }
    for (i = 0; i < 12; i++, p++) {
        if (p->tam != 0) {
            s = (p->tam * g_escala) >> 12;
            Poligono_ColocaFT4(&g_poli_humo, p->x - g_camara_antes_px, p->y - g_camara_antes_py, s, s, 0);
            DrawPrim(&g_poli_humo);
            if (Azar_DeTabla() < 0x32) {
                p->tam++;
            }
            p->paso++;
            g_humo_vivas++;
            if (p->tam > 0x20) {
                p->tam = 0;
            } else {
                p->y -= p->tam << 12;
            }
        } else if (nuevo != 0 && Azar_DeTabla() < 0x10) {
            if (tipo != 0) {
                p->x = (Azar_Entre(-13, 13) << 16) + g_kain->px;
            } else {
                p->x = g_kain->px;
            }
            p->y = g_kain->py - (tipo * 13 << 17);
            if (rojo != 0) {
                p->tam = 8;
                p->x += (16 - (Azar_DeTabla() >> 2)) << 16;
            } else {
                p->tam = 1;
            }
            i--;
            p--;
            nuevo = 0;
        }
    }
    if (rojo != 0) {
        setShadeTex(&g_poli_humo, 1);
    }
    g_lluvia_hiere = 0;
}
