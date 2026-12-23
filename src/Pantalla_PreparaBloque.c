#include "funciones.h"

/* 0x80017504: ajusta los dos entornos de dibujo del bloque b al recuadro
 * (x, y)-(w, h) con la pagina de textura (1, 0, 256, 0), prepara sus
 * primitivas (Pantalla_PreparaPoligonos) y deja en negro el rectangulo de fondo
 * (240x240) y los 200 rectangulos siguientes. */
void Pantalla_PreparaBloque(EntornoMapa *b, int x, int y, int w, int h)
{
    int i;
    TILE *t;

    b->draw2.tpage = GetTPage(COLORES_8BITS, MEZCLA_MITAD, 0x100, 0);
    b->draw2.clip.x = b->draw2.ofs[0] + x;
    b->draw2.clip.y = b->draw2.ofs[1] + y;
    b->draw2.clip.w = w - x;
    b->draw2.clip.h = h - y;
    b->draw3.tpage = GetTPage(COLORES_8BITS, MEZCLA_MITAD, 0x100, 0);
    b->draw3.clip.x = b->draw3.ofs[0] + x;
    b->draw3.clip.y = b->draw3.ofs[1] + y;
    b->draw3.clip.w = w - x;
    b->draw3.clip.h = h - y;
    Pantalla_PreparaPoligonos(b);
    SetTile(&b->fondo);
    b->fondo.w = 0xF0;
    b->fondo.h = 0xF0;
    b->fondo.r0 = 0;
    b->fondo.g0 = 0;
    b->fondo.b0 = 0;
    for (i = 0, t = b->negras; i < 200; i++, t++) {
        SetTile(t);
        t->r0 = 0;
        t->g0 = 0;
        t->b0 = 0;
    }
}
