#include "funciones.h"

/* 0x8001E44C: carga STWADmn.TIM (m = Kain->forma, n = Kain->armadura, el
 * hechizo) en la VRAM (0x2C0, 0x100; 36 x 103), aplica el entorno de dibujo
 * g_entorno_franja con la pagina de textura g_inv_paginas[5] y dibuja esa imagen como
 * sprite en (0x17, 0x2B). */
void Marcador_DibujaRetrato(void)
{
    char nombre[13] = "STWAD00.TIM";
    SPRT s;

    nombre[5] = g_kain->forma + '0';
    nombre[6] = g_kain->armadura + '0';
    Imagen_Carga(&g_imagen_tim, nombre, COLORES_16BITS, MEZCLA_MITAD, 0x2C0, 0x100, 0x24, 0x67, 0, 0);
    g_entorno_franja.tpage = g_inv_paginas[5];
    PutDrawEnv(&g_entorno_franja);
    DrawSync(0);
    Poligono_IniciaSprt(&s, 0, 1, 0, 0, 0x17, 0x2B, 0x24, 0x67);
    DrawSync(0);
    DrawPrim(&s);
}
