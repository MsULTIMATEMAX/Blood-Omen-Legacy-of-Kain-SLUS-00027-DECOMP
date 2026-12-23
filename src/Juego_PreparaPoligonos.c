#include "funciones.h"

/* 0x800246F4: prepara al empezar (Juego_ReparteBuferes) las paginas de textura
 * y los poligonos del juego: las ocho paginas de (0x340, 0), de 8 y 4 bits con
 * las cuatro mezclas; Kain, con sus fichas y pixeles; las 6 copias de su rastro
 * (g_rastro); los 10 personajes (g_personajes_sprite, cada uno con su paleta); los
 * sprites g_efecto_kain y g_poli_globmiss; y los de los efectos y menus
 * (Recogida_PreparaPoligono, Poligono_IniciaFT4, Hechizo_PreparaPoligonos). */
void Juego_PreparaPoligonos(void)
{
    RECT tw = { 0, 0, 256, 256 };
    POLY_GT4 *p;
    POLY_FT4 *q;
    FichaCuadro *f;
    int i;

    g_paginas_8bits[0] = GetTPage(COLORES_8BITS, MEZCLA_MITAD, 0x340, 0);
    g_paginas_8bits[1] = GetTPage(COLORES_8BITS, MEZCLA_SUMA, 0x340, 0);
    g_paginas_8bits[2] = GetTPage(COLORES_8BITS, MEZCLA_RESTA, 0x340, 0);
    g_paginas_8bits[3] = GetTPage(COLORES_8BITS, MEZCLA_SUMA_CUARTO, 0x340, 0);
    g_paginas_4bits[0] = GetTPage(COLORES_4BITS, MEZCLA_MITAD, 0x340, 0);
    g_paginas_4bits[1] = GetTPage(COLORES_4BITS, MEZCLA_SUMA, 0x340, 0);
    g_paginas_4bits[2] = GetTPage(COLORES_4BITS, MEZCLA_RESTA, 0x340, 0);
    g_paginas_4bits[3] = GetTPage(COLORES_4BITS, MEZCLA_SUMA_CUARTO, 0x340, 0);
    Memoria_Rellena(g_escena, 0, 0x800);
    g_pagina_personajes = GetTPage(COLORES_4BITS, MEZCLA_MITAD, 0x340, 0);
    g_pagina_efectos = GetTPage(COLORES_8BITS, MEZCLA_MITAD, 0x340, 0);
    SetDrawMode(&g_modo_efectos, 0, 0, g_pagina_efectos, &tw);
    SetDrawMode(&g_modo_tiempo, 0, 0, g_paginas_8bits[1], &tw);
    g_kain->pixeles = g_bufer_pixeles;
    g_kain->fichas = g_kain_fichas;
    g_forma_sprite->pixeles = g_forma_pixeles;
    g_forma_sprite->fichas = g_forma_fichas;
    f = &g_kain->fichas[g_kain->cuadro];
    p = &g_kain->prim;
    Poligono_PreparaGT4(p, g_pagina_personajes, 0, 1);
    p->clut = 0x3430;
    p->x0 = f->x + (g_kain->px >> 16);
    p->y0 = f->y + (g_kain->py >> 16);
    Poligono_DaTamanoGT4(p, f->ancho, f->alto);
    for (i = 0; i < 6; i++) {
        q = &g_rastro[i].prim;
        Poligono_PreparaFT4(q, g_paginas_4bits[0], 0, 1);
        q->r0 = 0x40;
        q->g0 = 0x40;
        q->b0 = 0x40;
        g_rastro[i].f = g_kain_fichas;
        g_rastro[i].prim.clut = 0x3470;
    }
    for (i = 0; i < 10; i++) {
        p = &g_personajes_sprite[i].prim;
        Poligono_PreparaGT4(p, g_pagina_personajes, 0, 1);
        p->clut = 0x3C00 + i * 0x40;
    }
    q = &g_efecto_kain->prim;
    Poligono_PreparaFT4(q, g_pagina_efectos, 1, 1);
    q->clut = 0x36F0;
    q = g_poli_globmiss;
    Poligono_PreparaFT4(q, g_paginas_8bits[1], 0, 1);
    q->clut = 0x3FB0;
    g_pagina_objetos = GetTPage(COLORES_8BITS, MEZCLA_MITAD, 0x3C0, 0);
    g_pagina_objetos_suma = GetTPage(COLORES_8BITS, MEZCLA_SUMA, 0x3C0, 0);
    g_pagina_jefe = GetTPage(COLORES_8BITS, MEZCLA_MITAD, 0x380, 0);
    g_pagina_jefe_suma = GetTPage(COLORES_8BITS, MEZCLA_SUMA, 0x380, 0);
    Recogida_PreparaPoligono(&g_poli_carta, &g_poli_carta_sombra);
    Recogida_PreparaPoligono(&g_poli_energia_max, &g_poli_energia_max_fondo);
    Recogida_PreparaPoligono(&g_poli_vida_max, &g_poli_vida_max_fondo);
    Poligono_IniciaGT4(&g_poli_zona, 1, 0);
    g_poli_zona.r0 = 0x80;
    g_poli_zona.g0 = 0x80;
    g_poli_zona.b0 = 0x80;
    g_poli_ondas.tpage = g_pagina_objetos;
    Poligono_IniciaFT4(&g_poli_ondas, 1, 0);
    g_poli_ondas.r0 = 0x80;
    g_poli_ondas.g0 = 0x80;
    g_poli_ondas.b0 = 0x80;
    g_poli_ondas.clut = 0x34F0;
    g_poli_humo.tpage = GetTPage(COLORES_8BITS, MEZCLA_SUMA_CUARTO, 0x3C0, 0);
    Poligono_IniciaFT4(&g_poli_humo, 1, 0);
    g_poli_humo.clut = 0x3E70;
    g_poli_humo.r0 = 0x80;
    g_poli_humo.g0 = 0x80;
    g_poli_humo.b0 = 0x80;
    g_poli_humo.u0 = 0x14;
    g_poli_humo.v0 = 0x60;
    g_poli_humo.u1 = 0x34;
    g_poli_humo.v1 = 0x60;
    g_poli_humo.u2 = 0x14;
    g_poli_humo.v2 = 0x80;
    g_poli_humo.u3 = 0x34;
    g_poli_humo.v3 = 0x80;
    g_poli_energia.tpage = g_pagina_objetos;
    Poligono_IniciaFT4(&g_poli_energia, 1, 1);
    g_poli_energia.r0 = 0x80;
    g_poli_energia.g0 = 0x80;
    g_poli_energia.b0 = 0x80;
    g_poli_vida.tpage = g_pagina_objetos;
    Poligono_IniciaFT4(&g_poli_vida, 1, 1);
    g_poli_vida.r0 = 0x80;
    g_poli_vida.g0 = 0x80;
    g_poli_vida.b0 = 0x80;
    g_poli_llama.tpage = GetTPage(COLORES_8BITS, MEZCLA_SUMA, 0x300, 0);
    Poligono_IniciaFT4(&g_poli_llama, 1, 0);
    g_poli_llama.clut = 0x3770;
    Hechizo_PreparaPoligonos();
    setTile(&g_tile_blanco);
    g_tile_blanco.r0 = 0xFF;
    g_tile_blanco.g0 = 0xFF;
    g_tile_blanco.b0 = 0xFF;
    g_poli_luz.tpage = g_pagina_efectos;
    Poligono_IniciaFT4(&g_poli_luz, 1, 1);
    g_poli_luz.clut = 0x3A70;
}
