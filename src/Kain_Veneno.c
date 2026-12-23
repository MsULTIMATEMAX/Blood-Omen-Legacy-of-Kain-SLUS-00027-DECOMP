/* 0x8003C788-0x8003CD00: el veneno y la barra de vida. */
#include "funciones.h"

/* 0x8003C788: prepara con Paleta_Tine los 16 colores de g_paleta_vida y sube
 * g_paleta_trabajo a la fila de VRAM (0x380, 0xDF); deja g_barra_veneno entre 0
 * y g_barra_vida_hecha, aplica el entorno de dibujo con la pagina
 * g_marcador_paginas[2] y dibuja g_sprite_barra. */
inline void Marcador_PintaVeneno(void)
{
    RECT r;

    r.x = 0x380;
    r.y = 0xDF;
    r.w = 0x10;
    r.h = 1;
    Paleta_Tine(g_paleta_vida, 0x10, TINTE_VERDE, g_veneno_tinte >> 1);
    LoadImage(&r, (unsigned long *)g_paleta_trabajo);
    DrawSync(0);
    if (g_barra_veneno == -1) {
        g_barra_veneno = 0;
    }
    if (g_barra_vida_hecha < g_barra_veneno) {
        g_barra_veneno = g_barra_vida_hecha;
    }
    g_bufer->draw.tpage = g_marcador_paginas[2];
    PutDrawEnv(&g_bufer->draw);
    DrawPrim(&g_sprite_barra);
}

/* 0x8003C868: salvo con g_parte_anima[2], aplica el entorno de dibujo y dibuja dos
 * veces el sprite g_sprite_barra en x = 0xF8: una franja de alto g_barra_veneno desde
 * y = 0xE4 - g_barra_vida_hecha y un cuadro de 13x13 (u = 0x1C, v = 0x8A) en
 * y = 0xD9 - g_barra_vida_max_hecha. Suma 2 a g_barra_veneno. */
inline void Marcador_SubeVeneno(void)
{
    if (g_parte_anima[PARTE_SALPICADURA] != 0) {
        return;
    }
    PutDrawEnv(&g_bufer->draw);
    g_sprite_barra.x0 = 0xF8;
    g_sprite_barra.w = 0xD;
    g_sprite_barra.u0 = 0;
    g_sprite_barra.y0 = 0xE4 - g_barra_vida_hecha;
    g_sprite_barra.h = g_barra_veneno;
    g_sprite_barra.v0 = 0xA0 - g_barra_vida_hecha;
    DrawPrim(&g_sprite_barra);
    g_barra_veneno += 2;
    g_sprite_barra.u0 = 0x1C;
    g_sprite_barra.w = 0xD;
    g_sprite_barra.h = 0xD;
    g_sprite_barra.v0 = 0x8A;
    g_sprite_barra.x0 = 0xF8;
    g_sprite_barra.y0 = 0xD9 - g_barra_vida_max_hecha;
    DrawPrim(&g_sprite_barra);
}

/* 0x8003C988: si g_veneno es positivo le resta cantidad; si llega a 0 o
 * menos lo deja en -1. */
void Kain_BajaVeneno(unsigned char cantidad)
{
    if (g_veneno > 0) {
        g_veneno_baja = 1;
        g_veneno -= cantidad;
        g_sangre_normal = 0;
        if (g_veneno <= 0) {
            g_veneno = -1;
        }
    }
}

/* 0x8003C9DC: cada 240 pasos de g_vueltas resta 10 a la vida de Kain, llama
 * a Kain_CompruebaVida y descuenta g_veneno. Mientras g_veneno sea positivo,
 * g_veneno_tinte sube hasta 200; si no, baja hasta 0 (y al pasar de 0 lo borra
 * todo). Si g_veneno_tinte no es 200 dibuja la barra: Marcador_PintaVeneno y
 * Marcador_SubeVeneno van aqui dentro (inline). */
void Kain_SufreVeneno(void)
{
    if (g_vueltas % 240 == 0) {
        g_kain->vida -= 10;
        Kain_CompruebaVida();
        g_veneno--;
    }
    if (g_veneno > 0) {
        if (++g_veneno_tinte > 200) {
            g_veneno_tinte = 200;
            g_barra_veneno = g_barra_vida_hecha;
        }
    } else {
        g_veneno = -1;
        g_veneno_tinte--;
        g_barra_veneno = g_barra_vida_hecha;
        if (g_veneno_tinte < 0) {
            g_veneno_tinte = 0;
            g_veneno = 0;
            g_barra_veneno = 0;
        }
    }
    if (g_veneno_tinte == 200) {
        return;
    }
    Marcador_PintaVeneno();
    Marcador_SubeVeneno();
}
