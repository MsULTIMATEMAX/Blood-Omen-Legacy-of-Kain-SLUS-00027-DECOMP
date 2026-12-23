#include "funciones.h"

/* 0x8002630C: dibuja el POLY_GT4 p del objeto o con la ficha cuadro_golpeado de s mientras parpadea
 * (parpadeo): desde 0x22 con un brillo que va de 0x7F a 0xFF (parpadeo % 5) y por debajo con
 * parpadeo * 8 y la pagina g_paginas_4bits[1]. Cada vez resta 1 a parpadeo y al llegar a 0 pone
 * efecto a CUERPO_ENTERO. */
void Objeto_DibujaParpadeo(Objeto *o, SpriteObjeto *s, POLY_GT4 *p, ElementoEscena *e)
{
    FichaCuadro *f;
    int c;

    f = s->fichas + o->cuadro_golpeado;
    Objeto_MuevePorPaso(o, 1);
    Poligono_ColocaCuadroGT4(p, o->px, o->py, f);
    if (o->dir_golpe < DIR_ABAJO_IZQUIERDA) {
        Poligono_VolteaGT4(p, f->x, f->ancho);
    }
    Sprite_SubeCuadro(s->pixeles, f, 0, 0);
    p->clut = getClut(0x100, o->plantilla + 0xF0);
    if (o->parpadeo >= 0x22) {
        c = ((o->parpadeo % 5) << 5) + 0x7F;
        p->r0 = c;
        p->g0 = c;
        p->b0 = c;
        DrawPrim(p);
        if (o->parpadeo == 0x22) {
            o->parpadeo = 0x20;
        }
    } else {
        c = o->parpadeo * 8;
        p->tpage = g_paginas_4bits[1];
        p->r0 = c;
        p->g0 = c;
        p->b0 = c;
        DrawPrim(p);
        p->tpage = g_paginas_4bits[0];
    }
    p->r0 = 0x80;
    p->g0 = 0x80;
    p->b0 = 0x80;
    Objeto_MuevePorPaso(o, 0);
    p->clut = (o->plantilla + 0xF0) << 6;
    o->parpadeo--;
    if (o->parpadeo == 0) {
        o->efecto = CUERPO_ENTERO;
    }
}
