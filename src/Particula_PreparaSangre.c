#include "funciones.h"

/* 0x800330E0: pone en el sistema s el segundo grupo de particulas de o, detras de las ini primeras
 * (colores al azar: rojas, verdes, azules o casi negras segun su sangre). Salen de los pixeles del
 * cuadro del sprite, de dos en dos, con velocidad al azar mas la direccion dir; con los dos
 * CUERPO_SANGRA salen todas de un punto cerca del centro, y con CUERPO_BEBIDO y CUERPO_IMPLOTA del
 * centro. */
void Particula_PreparaSangre(int dir, SistemaParticulas *s, Objeto *o, SpriteObjeto *b)
{
    int sx;
    int sy;
    TILE *q;
    Particula *p;
    int rx;
    int ry;
    int vx;
    int vy;
    FichaCuadro *f;
    int w;
    int h;
    int px;
    int py;
    int x;
    int y;
    int aw;
    int ah;
    int paso;

    f = &b->fichas[o->cuadro];
    w = f->ancho;
    h = f->alto;
    Sprite_DescomprimeCeros(b->pixeles + f->pos, w * h);
    if (s->tipo != CUERPO_IMPLOTA && s->tipo != CUERPO_BEBIDO) {
        vx = g_paso_x[dir] * 0x300;
        vy = g_paso_y[dir] * 0x300;
    } else {
        vx = vy = 0;
    }
    q = g_tiles_sangre;
    s->max = 0;
    p = &s->part[s->ini];
    if (s->tipo == CUERPO_SANGRA || s->tipo == CUERPO_SANGRA_A_KAIN) {
        if (s->ritmo > 30) {
            vx = g_paso_x[dir] * 0x300;
            vy = g_paso_y[dir] * 0x300;
            rx = Azar_Entre(-0x180, 0x180) + vx;
            ry = Azar_Entre(-0x180, 0x180) + vy;
        } else {
            rx = Azar_Entre(-0x180, 0x180) + vx;
            ry = Azar_Entre(-0x180, 0x180) + vy;
        }
        px = ((rand() % 10 - 5) * g_escala) >> 5;
        py = ((rand() % 10 - 5) * g_escala) >> 5;
    }
    paso = 3;
    for (y = 0; y < h - 1; y += paso - 1) {
        for (x = 0; x < w; x += paso - 1) {
            if (s->tipo == CUERPO_SANGRA || s->tipo == CUERPO_SANGRA_A_KAIN || Particula_HayPixel(x, y, w, o) != 0) {
                if (s->max + s->ini < 768 && s->max < 512) {
                    if (o->sangre == SANGRE_ROJA) {
                        q->r0 = Azar_Entre(0x2B, 0x82);
                        q->g0 = 5;
                        q->b0 = 5;
                    } else if (o->sangre == SANGRE_AZUL) {
                        q->r0 = 5;
                        q->g0 = 5;
                        q->b0 = Azar_Entre(0x2B, 0x82);
                    } else if (o->sangre == SANGRE_VERDE) {
                        q->r0 = 5;
                        q->g0 = Azar_Entre(0x2B, 0x82);
                        q->b0 = 5;
                        SetSemiTrans(q, 1);
                    } else if (o->sangre == SANGRE_NEGRA) {
                        q->r0 = Azar_Entre(2, 10);
                        q->g0 = Azar_Entre(2, 10);
                        q->b0 = Azar_Entre(2, 10);
                    }
                    if (s->tipo == CUERPO_BEBIDO) {
                        p->vx = 0;
                        p->vy = 0;
                    } else if (s->tipo == CUERPO_SANGRA || s->tipo == CUERPO_SANGRA_A_KAIN) {
                        p->vx = (rx >> 1) + Azar_Entre(-0x60, 0x60);
                        p->vy = (ry >> 1) + Azar_Entre(-0x60, 0x60);
                        ry = Azar_Entre(-0x180, 0x180) + vy;
                        if (s->max > s->tope * s->ritmo) {
                            y = h;
                            x = w;
                        }
                    } else {
                        p->vx = Azar_Entre(-0x180, 0x180) + vx;
                        p->vy = Azar_Entre(-0x180, 0x180) + vy;
                    }
                    if (o->efecto == CUERPO_TROZOS) {
                        p->vz = Azar_Entre(0x1900, 0x3200);
                    } else {
                        p->vz = Azar_Entre(0xC80, 0x1900);
                    }
                    if (s->tipo == CUERPO_SANGRA || s->tipo == CUERPO_SANGRA_A_KAIN) {
                        p->x = px;
                        p->y = py;
                    } else if (s->tipo == CUERPO_BEBIDO) {
                        p->x = ((rand() % 10 - 5) * g_escala) >> 5;
                        p->y = ((rand() % 10 - 5) * g_escala) >> 5;
                    } else if (s->tipo == CUERPO_IMPLOTA) {
                        p->x = (w / 2) << 8;
                        p->y = (h / 2) << 8;
                    } else {
                        p->x = x << 8;
                        p->y = y << 8;
                    }
                    p->z = (y + 1) << 8;
                    Particula_DaOrigen(&sx, &sy, o, f);
                    aw = Azar_DeTabla() > 50 ? 2 : 1;
                    ah = Azar_DeTabla() > 50 ? 2 : 1;
                    q->w = aw;
                    q->h = ah;
                    q->x0 = sx;
                    q->y0 = sy;
                    s->color2[s->max] = *(long *)&q->r0;
                    s->max++;
                    q++;
                    p++;
                }
            }
        }
    }
}
