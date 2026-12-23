#include "funciones.h"

/* 0x80032660: prepara el sistema de particulas de un objeto o, con o = 0, el de Kain (busca uno
 * libre con Particula_ReservaSistema y lo deja en g_sistema_kain; CUERPO_REVIENTA, o CUERPO_ENTERO
 * con FORMA_NIEBLA). Descomprime el cuadro f del sprite en g_bufer_trabajo y recorre sus pixeles:
 * cada uno que no este vacio (Particula_HayPixel, Particula_TomaColor) es una particula de su
 * color, con una velocidad segun el tipo:
 * - CUERPO_SE_DESHACE: solo en y, segun una tabla al azar por columnas (se va cayendo a trozos).
 * - CUERPO_REVIENTA, CUERPO_SE_DESPELLEJA y CUERPO_ESTALLA: al azar, mas la direccion dir (el
 *   ultimo, sin direccion).
 * - CUERPO_TROZOS: en vez de particulas, los 6 trozos de g_trozos, de 48 x 48.
 * - CUERPO_SANGRA, CUERPO_SANGRA_A_KAIN y CUERPO_BEBIDO: nada; las pone Particula_PreparaSangre.
 * Menos CUERPO_SE_DESHACE y CUERPO_ARDE, llaman ademas a Particula_PreparaSangre si el objeto tiene
 * sangre (con ARMADURA_CARNE, los dos CUERPO_SANGRA hacia atras). CUERPO_ARDE apunta hasta 50
 * puntos en g_llamas_x y g_llamas_y (Objeto_DibujaLlamas). */
void Particula_PreparaDeSprite(long dir, FichaCuadro *f, Objeto *o, SpriteObjeto *b)
{
    short tab[64];
    RECT rect;
    int sx;
    int sy;
    int h;
    int paso;
    int kain;
    int vx;
    int vy;
    int dx;
    int w;
    TILE *q;
    Particula *p;
    SistemaParticulas *s;
    unsigned char *src;
    int fila;
    int i;
    int k;
    int x;
    int y;
    int u;
    int v;
    int flip;
    POLY_FT4 *t;
    int clut;

    dx = 1;
    vx = (g_paso_x[dir] * 0x300) >> 1;
    vy = (g_paso_y[dir] * 0x300) >> 1;
    if (o == 0) {
        g_sistema_kain = Particula_ReservaSistema();
        s = &g_sistemas[g_sistema_kain];
        if (g_kain->forma == FORMA_NIEBLA) {
            s->tipo = CUERPO_ENTERO;
        } else {
            s->tipo = CUERPO_REVIENTA;
        }
        src = g_kain->pixeles + f->pos;
        s->tope = 120;
        s->pasos = 100;
        s->cuenta = 0;
    } else {
        s = &g_sistemas[o->sistema];
        fila = o->plantilla;
        src = b->pixeles + f->pos;
    }
    w = f->ancho;
    h = f->alto;
    paso = 3;
    Sprite_DescomprimeCeros(src, w * h);
    if ((s->tipo == CUERPO_IMPLOTA || s->tipo == CUERPO_REVIENTA || s->tipo == CUERPO_SE_DESPELLEJA
         || s->tipo == CUERPO_ESTALLA || s->tipo == CUERPO_SANGRA || s->tipo == CUERPO_SANGRA_A_KAIN
         || s->tipo == CUERPO_BEBIDO || s->tipo == CUERPO_TROZOS)
        && o != 0) {
        kain = 1;
    } else {
        kain = 0;
    }
    if (s->tipo == CUERPO_SE_DESHACE) {
        for (i = 0; i < w / 2; i++) {
            tab[i] = -(Azar_DeTabla() + 400);
        }
        paso = 2;
    }
    q = g_tiles_cuerpo;
    p = s->part;
    g_tiles_vacias = 0;
    s->ini = 0;
    if (s->tipo == CUERPO_ARDE) {
        g_llamas_cuantas = 0;
        g_poli_llama.r0 = 0x80;
        g_poli_llama.g0 = 0x80;
        g_poli_llama.b0 = 0x80;
    }
    if (s->tipo == CUERPO_TROZOS) {
        clut = getClut(0x100, fila + 0xF0);
        t = &g_trozos[o->sistema].prim;
        p = g_trozos[o->sistema].part;
        for (k = 0; k < 6; p++, k++) {
            g_trozos[o->sistema].angulo[k] = 0;
            g_trozos[o->sistema].giro[k] = Azar_Entre(5, 20);
            p->vx = Azar_Entre(-0x180, 0x180);
            p->vy = Azar_Entre(-0x180, 0x180);
            p->vz = Azar_Entre(0x1900, 0x3200);
            t->clut = clut;
            t->tpage = g_pagina_personajes;
            Poligono_IniciaFT4(t, 1, 0);
            t->r0 = 0x80;
            t->g0 = 0x80;
            t->b0 = 0x80;
            p->x = k << 8;
            p->y = k << 8;
            p->z = (rand() % 20 + 60) << 8;
            u = (k % 2) * 0x30;
            v = (k >> 1) * 0x30;
            t->u0 = u + 2;
            t->v0 = v + 2;
            t->u1 = u + 0x2F;
            t->v1 = v + 2;
            t->u2 = u + 2;
            t->v2 = v + 0x2F;
            t->u3 = u + 0x2F;
            t->v3 = v + 0x2F;
        }
    } else if (s->tipo != CUERPO_SANGRA && s->tipo != CUERPO_SANGRA_A_KAIN && s->tipo != CUERPO_BEBIDO) {
        if (o != 0) {
            rect.x = 0;
            rect.y = o->plantilla + 0xF0;
            rect.w = 0x100;
            rect.h = 1;
        } else {
            rect.x = 0x300;
            rect.y = 0xD0;
            rect.w = 0x100;
            rect.h = 1;
        }
        StoreImage(&rect, (unsigned long *)g_paleta_trabajo);
        DrawSync(0);
        for (y = 0; y < h - 1; y += paso - 1) {
            for (x = 0; x < w; x += dx) {
                if ((o == 0 || Particula_HayPixel(x, y, w, o) != 0) && s->ini < 768) {
                    if (s->tipo == CUERPO_SE_DESHACE) {
                        p->vy = -tab[x >> 1] / ((y >> 2) + 1);
                        p->vx = 0;
                        p->vz = 0;
                    } else if (s->tipo == CUERPO_REVIENTA || s->tipo == CUERPO_SE_DESPELLEJA
                               || s->tipo == CUERPO_ESTALLA) {
                        if (s->tipo == CUERPO_ESTALLA) {
                            vx = vy = 0;
                        }
                        p->vx = Azar_Entre(-0x180, 0x180) + vx;
                        p->vy = Azar_Entre(-0x180, 0x180) + vy;
                        p->vz = Azar_Entre(0xC80, 0x1900);
                    } else if (s->tipo == CUERPO_IMPLOTA || s->tipo == CUERPO_ARDE || s->tipo != CUERPO_ENTERO
                               || o == 0) {
                        p->vy = 0;
                        p->vx = 0;
                        p->vz = 0;
                    }
                    p->x = x << 8;
                    p->y = y << 8;
                    p->z = (y + 1) << 8;
                    if (o != 0) {
                        Particula_DaOrigen(&sx, &sy, o, f);
                    } else {
                        sx = g_kain->pantalla_x;
                        sy = g_kain->pantalla_y;
                    }
                    if (o != 0) {
                        flip = o->dir >= DIR_ABAJO_IZQUIERDA;
                    } else {
                        flip = g_kain->dir >= DIR_ABAJO_IZQUIERDA;
                    }
                    if (Particula_TomaColor((unsigned char *)q, x, y, w, flip, o == 0) != 0) {
                        q->x0 = sx;
                        q->y0 = sy;
                        dx = rand() % 2 + 1;
                        q->w = dx;
                        q->h = 2;
                        if (o == 0) {
                            SetSemiTrans(q, 1);
                        }
                        if (s->tipo == CUERPO_ARDE) {
                            q->r0 += 50;
                            q->g0 += 20;
                            q->b0 += 20;
                            p->z = 0;
                        } else if (s->tipo == CUERPO_SE_DESHACE) {
                            if (q->r0 > 40) {
                                q->r0 -= 40;
                            } else {
                                q->r0 = 0;
                            }
                            if (q->b0 > 40) {
                                q->b0 -= 40;
                            } else {
                                q->b0 = 0;
                            }
                        }
                        s->color[s->ini] = *(long *)&q->r0;
                        s->ini++;
                        q++;
                        p++;
                    }
                } else {
                    g_tiles_vacias++;
                }
            }
        }
    }
    if (kain) {
        if (o->efecto == CUERPO_TROZOS) {
            s->tipo = CUERPO_IMPLOTA;
        }
        if ((o->efecto == CUERPO_SANGRA || o->efecto == CUERPO_SANGRA_A_KAIN) && g_kain->armadura == ARMADURA_CARNE) {
            if (o->sangre != SANGRE_NINGUNA) {
                Particula_PreparaSangre((dir - 4) & 7, s, o, b);
            } else {
                s->max = 0;
            }
        } else {
            if (o->sangre != SANGRE_NINGUNA) {
                Particula_PreparaSangre(dir, s, o, b);
            } else {
                s->max = 0;
            }
        }
        if (o->efecto == CUERPO_TROZOS) {
            s->tipo = CUERPO_TROZOS;
        }
    } else if (s->tipo == CUERPO_ARDE) {
        int n;
        n = (s->ini / 50 + 1) * 2;
        for (i = 0, p = s->part; i < s->ini; i += n, p += n) {
            if (g_llamas_cuantas >= 50) {
                break;
            }
            g_llamas_x[g_llamas_cuantas] = p->x >> 8;
            g_llamas_y[g_llamas_cuantas] = p->y >> 8;
            g_llamas_paso[g_llamas_cuantas++] = rand() % 40;
        }
    }
    if (o == 0) {
        Sonido_TocaHeridaKain();
        Sonido_TocaEn(SONIDO_EXPLODE, 0x400, g_kain->x, g_kain->y);
    }
}
