#include "funciones.h"

/* 0x80043394: dibuja los anadidos de Kain: en KAIN_HECHIZO con g_enerbank, el POLY_FT4
 * g_poli_enerbank (14 x 50 a la escala g_escala, desplazado por g_enerbank_x y g_enerbank_y, con
 * una de dos imagenes al azar); con g_hechizo_detras, el sprite de g_efecto_kain si tiene cuadro; y
 * con g_cuerpo_espera, en el mapa y la seccion g_cuerpo_mapa/g_cuerpo_seccion, el POLY_FT4
 * g_poli_globmiss con la ficha 50 de GLOBMISS en (g_cuerpo_px, g_cuerpo_py), semitransparente. */
void Hechizo_DibujaDetras(void)
{
    POLY_FT4 *p;
    FichaCuadro *f;
    int u;

    if (g_kain->estado == KAIN_HECHIZO && g_enerbank != 0) {
        p = &g_poli_enerbank;
        u = Azar_Entre(0, 1) * 14;
        p->u0 = u + 100;
        p->v0 = 12;
        p->u1 = u + 0x72;
        p->v1 = 12;
        p->u2 = u + 100;
        p->v2 = 0x3E;
        p->u3 = u + 0x72;
        p->v3 = 0x3E;
        Poligono_ColocaFT4(p, (g_enerbank_x - 6 << 16) + g_kain->px,
                      (g_enerbank_y - 0x4A << 16) + g_kain->py,
                      (g_escala * 14) >> 12, (g_escala * 50) >> 12, 0);
        DrawPrim(p);
    }
    if (g_hechizo_detras != 0 && g_efecto_kain->estado == MARCHA_SI && g_efecto_kain->cuadro >= 0) {
        Sprite_SubeCuadroCeros(g_efecto_kain->pixeles, &g_efecto_kain->fichas[g_efecto_kain->cuadro], 0, 1);
        DrawPrim(&g_efecto_kain->prim);
    }
    if (g_cuerpo_espera != 0 && g_num_mapa == g_cuerpo_mapa && g_seccion == g_cuerpo_seccion) {
        p = g_poli_globmiss;
        f = g_globmiss_fichas + 50;
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        SetSemiTrans(p, 0);
        p->clut = 0x3FF0;
        Poligono_ColocaCuadroFT4(p, g_cuerpo_px, g_cuerpo_py, f);
        Sprite_SubeCuadroCeros(g_globmiss_pixeles, f, 0, 1);
        DrawPrim(p);
    }
}
