#include "variables.h"

/* 0x80024E4C: prepara un SPRT: semitransparencia, sombreado, coordenadas de
 * textura (u, v), posicion (x, y) y tamano (w, h). */
void Poligono_IniciaSprt(SPRT *p, int semi, int shade, int u, int v, int x, int y, int w, int h)
{
    SetSprt(p);
    SetSemiTrans(p, semi);
    SetShadeTex(p, shade);
    p->u0 = u;
    p->v0 = v;
    p->x0 = x;
    p->y0 = y;
    p->w = w;
    p->h = h;
}
