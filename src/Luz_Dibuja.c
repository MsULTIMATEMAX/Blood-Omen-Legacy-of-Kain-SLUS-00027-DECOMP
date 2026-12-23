#include "funciones.h"

/* 0x800225BC: dibuja el objeto n de g_mapa.luces. Si es el elegido (g_luz_humo) lo hace
 * Particula_DibujaHumo; si no, y tiene LUZ_ENCENDIDA, pone el cuadro que toca de su animacion: 10
 * cuadros de 4 pasos (o de 12 pasos si g_mapa.luces_dibujos vale de 0x27 a 0x2B). El paso se guarda
 * en g_luces_paso. */
void Luz_Dibuja(int n)
{
    int t;
    int c;
    int fr;
    int dibujo;

    if (n != g_luz_humo) {
        if (g_mapa.luces[n].estado & LUZ_ENCENDIDA) {
            t = g_mapa.luces[n].clase;
            dibujo = g_mapa.luces_dibujos[t];
            if (dibujo != 0) {
                c = g_luces_paso[n];
                if (dibujo < 0x27 || dibujo > 0x2B) {
                    c++;
                    if (c >= 40) {
                        c = 0;
                    }
                    fr = c / 4;
                } else {
                    c++;
                    if (c >= 120) {
                        c = 0;
                    }
                    fr = c / 12;
                }
                g_poli_luz.clut = getClut(0x300, t + 0xE9);
                Poligono_ColocaCuadroFT4(&g_poli_luz, (g_mapa.luces[n].x << 21) | 0x100000,
                              (g_mapa.luces[n].y << 21) | 0x100000, &g_luces_fichas[t][fr]);
                Sprite_SubeCuadroCeros(g_luces_pixeles[t], &g_luces_fichas[t][fr], 0, 1);
                g_poli_luz.tpage = g_paginas_8bits[1];
                DrawPrim(&g_poli_luz);
                g_poli_luz.tpage = g_pagina_efectos;
                g_luces_paso[n] = c;
            }
        }
    } else {
        Particula_DibujaHumo(1, 0, (g_mapa.luces[n].x << 21) | 0x100000, (g_mapa.luces[n].y << 21) | 0x100000, n);
    }
}
