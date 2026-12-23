#include "funciones.h"

void *g_texto_pixeles; /* pixeles del sprite TEXT.SDR */
void *g_texto_fichas; /* fichas del sprite TEXT.SDR */

/* 0x8004C4F8: prepara el POLY_FT4 g_poli_texto (semitransparente, pagina de 16
 * bits en (0x340, 0), gris medio, paleta 0x34F0), carga el sprite TEXT.SDR en
 * g_bufer_pixeles (las fichas, 64 KB mas alla) y sube su paleta a la fila
 * (0x300, 0xD3). */
void Sprite_CargaTexto(void)
{
    RECT r;

    g_texto_pixeles = g_bufer_pixeles;
    g_texto_fichas = g_bufer_pixeles + 0x10000;
    g_poli_texto.tpage = GetTPage(COLORES_8BITS, MEZCLA_MITAD, 0x340, 0);
    Poligono_IniciaFT4(&g_poli_texto, 1, 0);
    g_poli_texto.r0 = 0x80;
    g_poli_texto.g0 = 0x80;
    g_poli_texto.b0 = 0x80;
    g_poli_texto.clut = 0x34F0;
    Sprite_AbreArchivo("TEXT.SDR");
    Sprite_LeeAbierto(g_texto_pixeles, g_texto_fichas, -1);
    r.x = 0x300;
    r.y = 0xD3;
    r.w = 0x100;
    r.h = 1;
    Paleta_Sube(&r);
}
