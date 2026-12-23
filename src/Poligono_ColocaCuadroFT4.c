#include "variables.h"

/* 0x8004BBAC: coloca el POLY_FT4 p en la pantalla: el sprite de ficha f en (px,
 * py) (coma fija, << 16), menos el origen de la vista (g_vista_px, g_vista_py),
 * todo multiplicado por la escala g_escala (4096 = 1). La textura va de (0, 0)
 * al ancho y al alto de la ficha. */
void Poligono_ColocaCuadroFT4(POLY_FT4 *p, long px, long py, FichaCuadro *f)
{
    int x;
    int y;
    int w;
    int h;

    x = (px >> 16) + f->x;
    y = (py >> 16) + f->y;
    p->x0 = ((x * g_escala) >> 12) - ((g_vista_px * g_escala) >> 12);
    p->y0 = ((y * g_escala) >> 12) - ((g_vista_py * g_escala) >> 12);
    w = f->ancho;
    h = f->alto;
    p->x1 = p->x0 + ((w * g_escala) >> 12);
    p->y1 = p->y0;
    p->x2 = p->x0;
    p->y2 = p->y0 + ((h * g_escala) >> 12);
    p->x3 = p->x0 + ((w * g_escala) >> 12);
    p->y3 = p->y0 + ((h * g_escala) >> 12);
    p->u1 = w;
    p->v2 = h;
    p->u3 = w;
    p->v3 = h;
}
