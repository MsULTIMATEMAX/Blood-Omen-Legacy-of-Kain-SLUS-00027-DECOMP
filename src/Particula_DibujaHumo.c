#include "funciones.h"

/* 0x8004A7F0: como Kain_DibujaHumo, pero con el grupo n de g_humo y las
 * particulas nuevas en (x, y): las 12 suben y crecen hasta 32, y se dibujan con
 * g_poli_humo. Con nuevo crea a veces una mas; con rojo salen rojas, mas grandes
 * y repartidas en x. g_humo_dibujadas cuenta las dibujadas. */
void Particula_DibujaHumo(int nuevo, int rojo, long x, long y, int n)
{
    Humo *p;
    int i;
    int s;

    g_humo_dibujadas = 0;
    p = g_humo[n];
    if (rojo != 0) {
        g_poli_humo.r0 = 0x8C;
        g_poli_humo.g0 = 0x1E;
        g_poli_humo.b0 = 0x1E;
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
            g_humo_dibujadas++;
            if (p->tam > 0x20) {
                p->tam = 0;
            } else {
                p->y -= p->tam << 12;
            }
        } else if (nuevo != 0 && Azar_DeTabla() < 0x10) {
            p->x = x;
            p->y = y;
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
}
