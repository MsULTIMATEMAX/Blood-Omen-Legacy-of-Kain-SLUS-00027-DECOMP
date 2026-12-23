#include "funciones.h"

/* 0x800435FC: dibuja los efectos que van sobre Kain (Kain_Dibuja; los de
 * detras los dibuja Hechizo_DibujaDetras):
 * - con g_beguile, la animacion de Hechizo_DibujaBeguile;
 * - sin g_hechizo_detras, el sprite de g_efecto_kain si tiene cuadro;
 * - con g_cuerpo_espera, en la seccion guardada, la ficha 49 de GLOBMISS en el sitio
 *   donde quedo Kain (g_cuerpo_px, g_cuerpo_py); si no, con la cuenta g_repel,
 *   la misma ficha sobre Kain, que se apaga (un gris de la cuenta entre 5). Las
 *   dos iluminan el suelo (Luz_Ilumina);
 * - con la cuenta g_enerbank, el POLY_FT4 g_poli_enerbank dos veces: 14 x 12 encima
 *   de Kain, con un brillo que sube y baja cada 32 vueltas, y un trozo de 14 x 3
 *   a 12 de una imagen al azar 6 pixeles mas abajo. Los mueve a los lados con
 *   g_enerbank_x (0 a 18), g_enerbank_paso (sentido) y g_enerbank_y (altura). Acaba al
 *   llegar a 16;
 * - con g_rayos_cuenta, Hechizo_MueveRayos. */
void Hechizo_DibujaDelante(void)
{
    POLY_FT4 *p;
    FichaCuadro *f;
    int n, c;
    int u, v, w, h;
    short k;
    unsigned char r;

    if (g_beguile != 0 && g_muriendo == 0) {
        Hechizo_DibujaBeguile();
    }
    if (g_hechizo_detras == 0 && g_efecto_kain->estado == MARCHA_SI && g_efecto_kain->cuadro >= 0) {
        Sprite_SubeCuadroCeros(g_efecto_kain->pixeles, &g_efecto_kain->fichas[g_efecto_kain->cuadro], 0, 1);
        DrawPrim(&g_efecto_kain->prim);
    }
    if (g_cuerpo_espera != 0) {
        if (g_num_mapa == g_cuerpo_mapa && g_seccion == g_cuerpo_seccion) {
            p = g_poli_globmiss;
            f = g_globmiss_fichas + 49;
            p->r0 = 0x80;
            p->g0 = 0x80;
            p->b0 = 0x80;
            SetSemiTrans(p, 1);
            p->clut = 0x3FB0;
            Poligono_ColocaCuadroFT4(p, g_cuerpo_px, g_cuerpo_py, f);
            Sprite_SubeCuadroCeros(g_globmiss_pixeles, f, 0, 1);
            DrawPrim(p);
            Luz_Ilumina(3, 3, g_cuerpo_px >> 21, g_cuerpo_py >> 21, 0, 0, 0x1B, ALUMBRA_CUADRO, 0);
        }
    } else if (g_repel != 0) {
        g_repel--;
        p = g_poli_globmiss;
        f = g_globmiss_fichas + 49;
        if (g_repel % 5 == 0) {
            r = g_repel / 5;
            p->r0 = r;
            p->g0 = r;
            p->b0 = r;
        }
        Poligono_ColocaCuadroFT4(p, g_kain->px, g_kain->py, f);
        Sprite_SubeCuadroCeros(g_globmiss_pixeles, f, 0, 1);
        DrawPrim(p);
        Luz_Ilumina(3, 3, g_kain->px >> 21, g_kain->py >> 21, 0, 0, 0x1B, ALUMBRA_CUADRO, 0);
    }
    if (g_enerbank != 0) {
        g_enerbank_espera--;
        g_enerbank--;
        if (g_enerbank_espera == 0) {
            g_enerbank_x += g_enerbank_paso;
            if (g_enerbank_x % 18 == 0) {
                g_enerbank_paso = -g_enerbank_paso;
            }
            if (g_enerbank_x < 1 || g_enerbank_x > 18) {
                g_enerbank_espera = 8;
            } else if ((unsigned char)g_enerbank_x == 10) {
                g_enerbank_espera = 4;
            } else {
                g_enerbank_espera = 6;
            }
            g_enerbank_y = (9 - abs(g_enerbank_x - 9)) / 2;
            g_enerbank_y = g_enerbank_y > 2 ? 2 : g_enerbank_y;
            g_enerbank_y *= g_enerbank_paso >> 1;
            if (g_enerbank_x == 0) {
                g_enerbank_x = 2;
            } else if (g_enerbank_x == 18) {
                g_enerbank_x = 16;
            }
        }
        p = &g_poli_enerbank;
        k = g_enerbank % 32;
        c = (k >= 16 ? k - 15 : 16 - k) * 14 + 0x1F;
        p->r0 = c;
        p->g0 = c;
        p->b0 = c;
        p->u0 = 0x72;
        p->v0 = 0;
        p->u1 = 0x80;
        p->v1 = 0;
        p->u2 = 0x72;
        p->v2 = 12;
        p->u3 = 0x80;
        p->v3 = 12;
        h = (g_escala * 12) >> 12;
        w = (g_escala * 14) >> 12;
        Poligono_ColocaFT4(p, (g_enerbank_x - 6 << 16) + g_kain->px,
                      (g_enerbank_y - 0x50 << 16) + g_kain->py, w, h, 0);
        DrawPrim(p);
        u = Azar_Entre(100, 0x72);
        n = Azar_Entre(3, 12);
        v = Azar_Entre(12, 0x3E - n);
        p->u0 = u;
        p->v0 = v;
        p->u1 = u + 14;
        p->v1 = v;
        p->u2 = u;
        p->v2 = v + n;
        p->u3 = u + 14;
        p->v3 = v + n;
        h = (n * g_escala) >> 12;
        Poligono_ColocaFT4(p, (g_enerbank_x - 6 << 16) + g_kain->px,
                      (g_enerbank_y - 0x4A << 16) + g_kain->py, w, h, 0);
        DrawPrim(p);
        if (g_enerbank == 16) {
            g_enerbank = 0;
            g_kain->energia = 0;
        }
    }
    if (g_rayos_cuenta != 0) {
        Hechizo_MueveRayos();
    }
}
