/* 0x80015960-0x80015E34: los dos buferes de dibujo. */
#include "funciones.h"

/* 0x80015960: prepara el bufer de dibujo b: limpia su primera tabla de
 * ordenacion, copia su entorno de dibujo en los dos del mapa y llama a
 * Pantalla_PreparaBloque (240x240 desde (0, 0)). */
inline void Pantalla_PreparaBufer(BuferDibujo *b)
{
    ClearOTag(b->ot0, 0x204);
    b->mapa.draw2 = b->draw;
    b->mapa.draw3 = b->draw;
    Pantalla_PreparaBloque(&b->mapa, 0, 0, 0xEF, 0xEF);
}

/* 0x80015A4C: en cada uno de los dos buferes de dibujo prepara el rectangulo
 * (en la esquina del area de dibujo) y el sprite (x = 0xF0), aplica el entorno
 * de dibujo y dibuja los dos. */
void Pantalla_DibujaFondos(void)
{
    BuferDibujo *b;
    int i;

    for (i = 0, b = g_buferes; i < 2; i++, b++) {
        b->sprite.u0 = 0;
        b->sprite.v0 = 0;
        b->sprite.x0 = 0xF0;
        b->sprite.y0 = 0;
        b->fondo.x0 = b->draw.clip.x;
        b->fondo.y0 = b->draw.clip.y;
        PutDrawEnv(&b->draw);
        DrawSync(0);
        DrawPrim(&b->fondo);
        DrawSync(0);
        DrawPrim(&b->sprite);
    }
}

/* 0x80015AF4: prepara los dos buferes de dibujo: el sprite y el rectangulo de
 * cada uno (Poligono_IniciaSprt y SetBlockFill; 320x240 en negro), los entornos de
 * dibujo y de pantalla (uno en x = 0 y otro en x = 320), g_pantalla_24, el entorno
 * g_entorno_franja (x = 640, 78x240) y las paginas de textura; despues llama a
 * Pantalla_PreparaBufer con cada bufer (va aqui dentro, inline). */
void Pantalla_PreparaBuferes(void)
{
    BuferDibujo *b;
    int i;

    for (i = 0, b = g_buferes; i < 2; i++, b++) {
        Poligono_IniciaSprt(&b->sprite, 0, 1, 0, 0, 0xF0, 0, 0x4E, 0xF0);
        SetBlockFill(&b->fondo);
        b->fondo.w = 0x140;
        b->fondo.h = 0xF0;
        b->fondo.r0 = 0;
        b->fondo.g0 = 0;
        b->fondo.b0 = 0;
    }
    SetDefDrawEnv(&g_buferes[0].draw, 0, 0, 0x140, 0xF0);
    SetDefDrawEnv(&g_buferes[1].draw, 0x140, 0, 0x140, 0xF0);
    SetDefDispEnv(&g_buferes[0].disp, 0x140, 0, 0x140, 0xF0);
    SetDefDispEnv(&g_buferes[1].disp, 0, 0, 0x140, 0xF0);
    SetDefDispEnv(&g_pantalla_24, 0, 0, 0x140, 0xF0);
    SetDefDrawEnv(&g_entorno_franja, 0x280, 0, 0x4E, 0xF0);
    g_buferes[0].draw.tpage = GetTPage(COLORES_16BITS, MEZCLA_MITAD, 0x280, 0);
    g_buferes[1].draw.tpage = GetTPage(COLORES_16BITS, MEZCLA_MITAD, 0x280, 0);
    g_pantalla_24.isinter = 0;
    g_pantalla_24.isrgb24 = 1;
    Pantalla_PreparaBufer(&g_buferes[0]);
    Pantalla_PreparaBufer(&g_buferes[1]);
}
