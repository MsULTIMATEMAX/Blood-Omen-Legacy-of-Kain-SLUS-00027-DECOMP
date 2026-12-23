#include "variables.h"

/* 0x800367A0: mueve y dibuja las chispas de g_chispas. Cada una avanza con su
 * velocidad mientras esta por encima del suelo (z > 0) y se queda quieta al
 * tocarlo; las que siguen en el aire se dibujan con los TILE de g_tiles_cuerpo,
 * con la escala g_escala y el origen de la camara (g_vista_px, g_vista_py).
 * Al llegar al ultimo cuadro se apaga el efecto. */
void Efecto_DibujaChispas(int ot)
{
    TILE *t;
    Chispas *d;
    Chispa *c;
    int cx;
    int cy;
    int sx;
    int sy;
    int z;
    int alto;
    int i;

    t = g_tiles_cuerpo;
    d = &g_chispas;
    if (g_chispas.activo == 0) {
        return;
    }
    ClearOTag(&g_lista_particulas[ot], 1);
    cx = (((d->x >> 16) - g_vista_px) * g_escala) >> 12;
    cy = (((d->y >> 16) - g_vista_py) * g_escala) >> 12;
    c = d->c;
    for (i = 0; i < 20; t++, c++, i++) {
        z = c->z >> 8;
        if (z > 0) {
            c->vz -= 0x15F;
            c->x += c->vx;
            c->y += c->vy;
            c->z += c->vz;
        }
        sx = cx + ((c->x * g_escala) >> 20);
        alto = c->z >> 3;
        sy = cy + ((((c->y * g_escala) >> 12) - alto) >> 8);
        if (z <= 0) {
            c->vx = 0;
            c->vy = 0;
            c->vz = 0;
        } else {
            t->x0 = sx;
            t->y0 = sy;
            *(long *)&t->r0 = d->color[i];
            AddPrim(&g_lista_particulas[ot], t);
        }
    }
    DrawSync(0);
    DrawOTag(&g_lista_particulas[ot]);
    if (d->cuadro >= d->fin) {
        d->activo = 0;
    } else {
        d->cuadro++;
    }
}
