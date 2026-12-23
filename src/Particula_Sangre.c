/* 0x8003378C-0x80035DA8: las particulas de los golpes: la sangre, los cuerpos que se deshacen o se
 * rompen y la muerte de Kain. */
#include "funciones.h"

/* De donde sale la sangre, x e y en pixeles, por numero de sprite (Objeto.tipo). Cinco por linea */
signed char g_sangre_sitio[210][2] = {
    { 0, 27 }, { 0, 31 }, { 0, 28 }, { 0, 27 }, { 0, 17 }, /* 0 */
    { 0, 27 }, { 0, 29 }, { 0, 30 }, { 0, 31 }, { 0, 38 }, /* 5 */
    { 0, 26 }, { 1, 30 }, { 0, 30 }, { 0, 0 }, { 0, 0 }, /* 10 */
    { 0, 28 }, { 0, 27 }, { 0, 27 }, { 0, 0 }, { 0, 30 }, /* 15 */
    { 0, 33 }, { 0, 0 }, { 0, 24 }, { 0, 20 }, { 0, 24 }, /* 20 */
    { 0, 22 }, { 0, 30 }, { 0, 26 }, { 0, 31 }, { 0, 29 }, /* 25 */
    { 0, 33 }, { 0, 35 }, { 0, 30 }, { 0, 14 }, { 0, 27 }, /* 30 */
    { 0, 27 }, { 0, 10 }, { 0, 27 }, { 0, 26 }, { 0, 20 }, /* 35 */
    { 0, 17 }, { 0, 19 }, { 0, 22 }, { 0, 24 }, { 0, 27 }, /* 40 */
    { 0, 22 }, { 0, 24 }, { 0, 23 }, { 0, 23 }, { 0, 21 }, /* 45 */
    { 0, 16 }, { 0, 36 }, { 0, 24 }, { 0, 25 }, { 0, 26 }, /* 50 */
    { 0, 26 }, { 0, 26 }, { 0, 28 }, { 0, 23 }, { 0, 26 }, /* 55 */
    { 0, 29 }, { 0, 26 }, { 0, 27 }, { 0, 20 }, { 0, 22 }, /* 60 */
    { 0, 22 }, { 0, 31 }, { 0, 0 }, { 0, 17 }, { 0, 20 }, /* 65 */
    { 0, 0 }, { 0, 1 }, { 0, 24 }, { 0, 25 }, { 0, 24 }, /* 70 */
    { 0, 26 }, { 0, 0 }, { 0, 22 }, { 0, 22 }, { 0, 21 }, /* 75 */
    { 0, 21 }, { 0, 22 }, { 0, 25 }, { 1, 29 }, { 0, 22 }, /* 80 */
    { 0, 25 }, { 0, 23 }, { 0, 27 }, { 0, 27 }, { 0, 22 }, /* 85 */
    { 0, 31 }, { 0, 23 }, { 0, 28 }, { 0, 27 }, { 0, 24 }, /* 90 */
    { 0, 28 }, { 0, 24 }, { 0, 23 }, { 0, 22 }, { 0, 31 }, /* 95 */
    { -11, 20 }, { 0, 37 }, { -19, 23 }, { 20, 22 }, { -1, 27 }, /* 100 */
    { -14, 24 }, { 16, 24 }, { 0, 28 }, { -16, 23 }, { 18, 23 }, /* 105 */
    { 0, 29 }, { -16, 22 }, { 13, 22 }, { 12, 22 }, { 0, 0 }, /* 110 */
    { 0, 30 }, { 0, 29 }, { 0, 23 }, { 0, 0 }, { 0, 0 }, /* 115 */
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 14 }, { 0, 0 }, /* 120 */
    { 0, 26 }, { 0, 23 }, { 0, 20 }, { 0, 0 }, { 0, 0 }, /* 125 */
    { 0, 0 }, { 0, 18 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, /* 130 */
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, /* 135 */
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 23 }, { 0, 0 }, /* 140 */
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 27 }, /* 145 */
    { 0, 4 }, { 0, 4 }, { 0, 8 }, { 0, 26 }, { 0, 30 }, /* 150 */
    { 0, 32 }, { 0, 28 }, { 0, 29 }, { 0, 12 }, { -26, -13 }, /* 155 */
    { 19, -16 }, { -25, -21 }, { -26, -17 }, { -25, -16 }, { 0, 25 }, /* 160 */
    { 0, 22 }, { 0, 21 }, { 0, 20 }, { 0, 7 }, { 0, 48 }, /* 165 */
    { 0, 0 }, { 0, 0 }, { 0, 29 }, { 0, 26 }, { 0, 0 }, /* 170 */
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, /* 175 */
    { 0, 0 }, { 0, 0 }, { 0, 23 }, { 0, 22 }, { 0, 16 }, /* 180 */
    { 0, 15 }, { 0, 16 }, { 0, 17 }, { 0, 32 }, { 0, 34 }, /* 185 */
    { 0, 19 }, { 0, 19 }, { 0, 28 }, { 0, 25 }, { 0, 23 }, /* 190 */
    { 0, 31 }, { 0, 0 }, { 0, 0 }, { 0, 21 }, { 0, 26 }, /* 195 */
    { 0, 28 }, { 0, 33 }, { 1, 26 }, { 0, 31 }, { 0, 21 }, /* 200 */
    { 0, 0 }, { 0, 23 }, { 0, 21 }, { 0, 18 }, { 0, 0 } /* 205 */
};

/* 0x8003378C: hiere al objeto o con el ataque a (CUERPO_, el tipo de su sistema de particulas; b,
 * cuantos pasos dura; c, su ritmo). Si queda un sistema libre lo prepara con
 * Particula_PreparaDeSprite y, segun a, suena un efecto y se ilumina el sitio (Luz_Ilumina). Si no
 * queda ninguno, el objeto muere sin particulas (OBJETO_CAE). Con CUERPO_TROZOS solo prepara el
 * sistema. */
void Objeto_RecibeAtaque(Objeto *o, int a, int b, int c)
{
    int n;
    SpriteObjeto *s;
    FichaCuadro *f;

    s = &g_personajes_sprite[o->plantilla];
    f = s->fichas + o->cuadro;
    n = Particula_ReservaSistema();
    if (a != CUERPO_SANGRA) {
        g_ocupacion[o->x][o->y] = 0;
    }
    if (a == CUERPO_TROZOS) {
        if (o->efecto == CUERPO_ENTERO && n != -1) {
            o->sistema = n;
            o->efecto = a;
            g_sistemas[o->sistema].num = n;
            g_sistemas[o->sistema].tipo = a;
            g_sistemas[o->sistema].ritmo = c;
            g_sistemas[o->sistema].tope = b;
            g_sistemas[o->sistema].pasos = 100;
            g_sistemas[o->sistema].cuenta = 0;
            g_sistemas[o->sistema].ini = 0;
            Particula_PreparaDeSprite(g_kain->dir, f, o, s);
        }
    } else if (o->efecto == CUERPO_ENTERO) {
        if (n != -1) {
            o->sistema = n;
            o->efecto = a;
            if (o->vida <= 0) {
                o->quitado = a;
                g_kain_sujeto = 0;
            }
            o->cuadro = Objeto_DaCuadroGolpeado(o);
            o->espera_cuenta = 0;
            Objeto_Anima(o);
            g_sistemas[o->sistema].num = n;
            g_sistemas[o->sistema].tope = b;
            if (a != CUERPO_SANGRA && a != CUERPO_SANGRA_A_KAIN) {
                o->velocidad_paseo = o->velocidad_caza = 0;
                if (o->vida <= 0) {
                    g_ocupacion[o->x][o->y] = 0;
                }
            }
            g_sistemas[o->sistema].tipo = a;
            g_sistemas[o->sistema].ritmo = c;
            Particula_PreparaDeSprite(g_kain->dir, f, o, s);
            g_sistemas[o->sistema].pasos = 100;
            g_sistemas[o->sistema].cuenta = 0;
            if (a == CUERPO_SE_DESPELLEJA) {
                o->anim = ANIM_CAE;
            }
            switch (a) {
            case CUERPO_REVIENTA:
            case CUERPO_IMPLOTA:
            case CUERPO_DESPELLEJADO:
            case CUERPO_TROZOS:
            case CUERPO_SE_DESPELLEJA:
                Sonido_TocaEn(SONIDO_EXPLODE, 0x400, o->x, o->y);
                Luz_Ilumina(3, 3, o->x - 1, o->y - 1, 0x1F, 0xF, 0xF, ALUMBRA_CUADRO, 0);
                break;
            case CUERPO_PARPADEA:
                Sonido_TocaEn(SONIDO_FLAY, 0x450, o->x, o->y);
                Luz_Ilumina(3, 3, o->x - 1, o->y - 1, 0x1F, 0x1F, 0x1F, ALUMBRA_CUADRO, 0);
                break;
            case CUERPO_SE_DESHACE:
                Sonido_TocaEn(SONIDO_FLAY, 0x450, o->x, o->y);
                Luz_Ilumina(3, 3, o->x - 1, o->y - 1, 10, 0x1F, 10, ALUMBRA_CUADRO, 0);
                break;
            }
        } else {
            o->paso = 1;
            o->dir_anim = DIR_ABAJO;
            o->dir = DIR_ABAJO;
            o->espera_cuenta = 0;
            o->estado = OBJETO_CAE;
            o->anim = ANIM_CAE;
        }
    }
}

/* 0x80033C90: mueve y dibuja las particulas del sistema s del objeto o (desde s->ini; n = s->max, o
 * cuenta * ritmo con los dos CUERPO_SANGRA) como TILE de g_tiles_sangre en la lista ot de
 * g_lista_particulas, alrededor de la posicion en pantalla del objeto (Particula_DaOrigen; con esos
 * dos, corrida segun la tabla g_sangre_sitio de su direccion tipo). Mientras tienen altura caen (vz
 * resta 0x15F); al llegar al suelo algunos tipos las paran, y CUERPO_REVIENTA, CUERPO_IMPLOTA,
 * CUERPO_TROZOS y CUERPO_SE_DESPELLEJA dejan de dibujar las paradas. */
void Particula_MueveSangre(Objeto *o, int ot, SistemaParticulas *s)
{
    int x;
    int y;
    TILE *q;
    Particula *p;
    FichaCuadro *f;
    int t;
    int n;
    int i;
    int a;
    int sx;
    int sy;
    int k;
    int c0;
    int c1;

    q = g_tiles_sangre;
    p = &s->part[s->ini];
    f = g_personajes_sprite[o->plantilla].fichas + o->cuadro;
    Particula_DaOrigen(&x, &y, o, f);
    if (s->tipo == CUERPO_SANGRA || s->tipo == CUERPO_SANGRA_A_KAIN) {
        k = o->tipo;
        c0 = g_sangre_sitio[k][0];
        c1 = g_sangre_sitio[k][1] - 10;
        x -= ((f->x - c0) * g_escala) >> 12;
        y -= ((f->y + c1) * g_escala) >> 12;
    }
    t = s->tipo;
    if (t == CUERPO_SANGRA || t == CUERPO_SANGRA_A_KAIN) {
        s->cuenta++;
        n = s->cuenta * s->ritmo;
        if (s->max < n) {
            n = s->max;
        }
    } else {
        n = s->max;
    }
    if (t == CUERPO_IMPLOTA) {
        s->cuenta++;
    }
    for (i = 0; i < n; q++, p++, i++) {
        a = p->z >> 8;
        if (a > 0) {
            p->vz -= 0x15F;
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
        }
        sx = (p->x >> 8) + x;
        sy = ((p->y - (p->z >> 3)) >> 8) + y;
        if (a <= 0 && (t == CUERPO_IMPLOTA || t == CUERPO_REVIENTA || t == CUERPO_SE_DESPELLEJA || t == CUERPO_ESTALLA
                       || t == CUERPO_SANGRA || o->efecto == CUERPO_SANGRA_A_KAIN || t == CUERPO_TROZOS)) {
            if (t == CUERPO_SANGRA) {
                p->x = sx;
                p->y = sy;
            }
            p->vz = 0;
            p->vy = 0;
            p->vx = 0;
        }
        if ((t == CUERPO_TROZOS || t == CUERPO_IMPLOTA || t == CUERPO_REVIENTA || t == CUERPO_SE_DESPELLEJA)
            && p->vz == 0) {
            continue;
        }
        q->x0 = sx;
        q->y0 = sy;
        *(long *)&q->r0 = s->color2[i];
        AddPrim(&g_lista_particulas[ot], q);
    }
}

/* 0x80033FD8: mueve y dibuja el primer grupo de particulas de s, como TILE de g_tiles_cuerpo en la
 * lista ot, alrededor del objeto o (o de Kain, si o es 0). Con CUERPO_IMPLOTA se separan del
 * centro, se paran y vuelven a el; con los demas caen (si cae no es 0) y al llegar al suelo
 * desaparecen o, con CUERPO_SE_DESHACE, se van apagando; con CUERPO_ARDE se apagan siempre. Cuando
 * ya no queda ninguna, CUERPO_REVIENTA, CUERPO_SE_DESPELLEJA y CUERPO_ARDE acaban y CUERPO_ESTALLA
 * pasa a CUERPO_VUELVE. Con Kain dibuja ademas la lista y, al acabar, deja libre el sistema y su
 * casilla. */
void Particula_MueveCuerpo(int ot, int cae, SistemaParticulas *s, Objeto *o)
{
    int x0;
    int y0;
    int x;
    int y;
    TILE *q;
    Particula *p;
    FichaCuadro *f;
    int tipo;
    int cx;
    int cy;
    int hay;
    int i;
    int d;
    int sx;
    int sy;
    int dx;
    int dy;
    int v;

    q = g_tiles_cuerpo;
    hay = 0;
    tipo = s->tipo;
    p = s->part;
    if (o != 0) {
        f = &g_personajes_sprite[o->plantilla].fichas[o->cuadro];
        if (tipo == CUERPO_SE_DESHACE) {
            Particula_DaOrigen(&x0, &y0, o, f);
            y0 += f->alto;
        }
        Particula_DaOrigen(&x, &y, o, f);
    } else {
        f = &g_kain->fichas[g_kain->cuadro];
        x = g_kain->pantalla_x;
        y = g_kain->pantalla_y;
        ClearOTag(&g_lista_particulas[ot], 1);
    }
    cx = -((((f->ancho >> 1) * g_escala) >> 12) + x);
    cy = -((((f->alto >> 1) * g_escala) >> 12) + y);
    for (i = 0; i < s->ini; q++, p++, i++) {
        if (s->tipo == CUERPO_IMPLOTA && (p->vx != 0 || p->vy != 0 || s->cuenta < 12)) {
            sx = ((p->x * g_escala) >> 20) + x;
            sy = ((p->y * g_escala) >> 20) + y;
            dx = sx + cx;
            dy = sy + cy;
            p->x += p->vx;
            p->y += p->vy;
            d = dx * dx + dy * dy;
            if (d > 16 && (p->vx != 0 || p->vy != 0 || s->cuenta < 12)) {
                if (s->cuenta > 10) {
                    if (dx != 0) {
                        p->vx -= ((dx << 15) / d) >> 5;
                    }
                    if (dy != 0) {
                        p->vy -= ((dy << 15) / d) >> 5;
                    }
                } else if (s->cuenta > 8) {
                    p->vy = 0;
                    p->vx = 0;
                } else {
                    if (dx != 0) {
                        p->vx += ((dx << 15) / d) >> 6;
                    }
                    if (dy != 0) {
                        p->vy += ((dy << 15) / d) >> 6;
                    }
                }
                q->x0 = sx;
                q->y0 = sy;
                *(long *)&q->r0 = s->color[i];
                AddPrim(&g_lista_particulas[ot], q);
                hay = 1;
            } else {
                p->vy = 0;
                p->vx = 0;
            }
        }
        if (s->pasos > 0 && s->tipo != CUERPO_IMPLOTA) {
            d = p->z >> 8;
            if (d > 0) {
                if (cae != 0) {
                    p->vz -= 0x15F;
                }
                if (s->tipo == CUERPO_SE_DESHACE && Azar_DeTabla() == 1 && i < 100) {
                    p->vy <<= 2;
                }
                p->x += p->vx;
                p->y += p->vy;
                p->z += p->vz;
            }
            sx = ((p->x * g_escala) >> 20) + x;
            sy = ((p->y * g_escala) >> 20) + y;
            if ((d <= 0 && (tipo == CUERPO_REVIENTA || tipo == CUERPO_SE_DESPELLEJA || tipo == CUERPO_ESTALLA
                            || tipo == CUERPO_SANGRA))
                || (tipo == CUERPO_SE_DESHACE && y0 - i % 5 < sy)) {
                p->vx = 0;
                p->vy = 0;
                p->vz = 0;
                if (tipo == CUERPO_SE_DESHACE) {
                    *(long *)&q->r0 = s->color[i];
                    if (q->b0 > 4) {
                        q->b0 -= 4;
                    } else {
                        q->b0 = 0;
                    }
                    if (q->g0 > 4) {
                        q->g0 -= 4;
                    } else {
                        q->g0 = 0;
                    }
                    if (q->r0 > 4) {
                        q->r0 -= 4;
                    } else {
                        q->r0 = 0;
                    }
                    s->color[i] = *(long *)&q->r0;
                    v = (*(long *)&q->r0 & 0xFFFFFF) != 0;
                } else {
                    v = 0;
                }
            } else if (tipo == CUERPO_ARDE) {
                *(long *)&q->r0 = s->color[i];
                if (q->r0 > 2) {
                    q->r0 -= 2;
                } else {
                    q->r0 = 0;
                }
                if (q->g0 > 2) {
                    q->g0 -= 2;
                } else {
                    q->g0 = 0;
                }
                if (q->b0 > 2) {
                    q->b0 -= 2;
                } else {
                    q->b0 = 0;
                }
                s->color[i] = *(long *)&q->r0;
                v = (*(long *)&q->r0 & 0xFFFFFF) != 0;
            } else {
                v = 1;
            }
            if (v != 0) {
                q->x0 = sx;
                q->y0 = sy;
                *(long *)&q->r0 = s->color[i];
                AddPrim(&g_lista_particulas[ot], q);
                hay = 1;
            }
        }
    }
    if (hay == 0) {
        if (s->tipo == CUERPO_REVIENTA || tipo == CUERPO_SE_DESPELLEJA || s->tipo == CUERPO_ARDE) {
            s->cuenta = s->tope + 1;
        } else if (s->tipo == CUERPO_ESTALLA) {
            o->efecto = CUERPO_VUELVE;
            s->tipo = CUERPO_VUELVE;
            g_particulas_llegadas = 0;
        }
    }
    if (o == 0) {
        DrawSync(0);
        DrawOTag(&g_lista_particulas[ot]);
        if (s->cuenta >= s->tope) {
            g_sistemas_libres[g_sistema_kain] = 1;
            g_sistema_kain = -1;
            g_ocupacion[g_kain->x][g_kain->y] = 0;
        }
    }
}

/* 0x80034824: mueve, gira y dibuja los 6 trozos en que se ha roto el objeto o
 * (g_trozos; la imagen es el ultimo cuadro de su sprite,
 * g_plantillas_cuadros). Caen como las particulas de Particula_MueveSangre; en
 * el suelo se aclaran hasta 0xFF y despues se apagan, un nivel cada 3 cuadros.
 * Al acabar quita el objeto (Objeto_Desaparece). El original recibe el sistema
 * s y no lo usa. */
void Particula_MueveTrozos(int ot, Objeto *o, SistemaParticulas *s)
{
    FichaCuadro f;
    int x;
    int y;
    POLY_FT4 *q;
    Particula *p;
    int i;
    int k;
    int c;
    int u;
    int v;
    int fin;

    fin = 0;
    q = &g_trozos[o->sistema].prim;
    p = g_trozos[o->sistema].part;
    f.pos = g_personajes_sprite[o->plantilla].fichas[g_plantillas_cuadros[o->plantilla]].pos;
    f.ancho = 0x60;
    f.alto = 0x8F;
    Sprite_SubeCuadro(g_personajes_sprite[o->plantilla].pixeles, &f, 0, 0);
    f.ancho = 0x30;
    f.alto = 0x30;
    f.x = 0;
    f.y = -0x18;
    Particula_DaOrigen(&x, &y, o, &f);
    for (i = 0; i < 6; p++, i++) {
        k = p->z >> 8;
        if (k > 0) {
            p->vz -= 0x15F;
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
        } else {
            p->vx = 0;
            p->vy = 0;
            p->vz = 0;
        }
        q->x0 = x + (((p->x >> 8) * g_escala) >> 12);
        q->y0 = y + ((((p->y - (p->z >> 3)) >> 8) * g_escala) >> 12);
        Poligono_DaTamanoFT4(q, 0x2F, 0x2F);
        u = (i % 2) * 0x30;
        v = (i >> 1) * 0x30;
        q->u0 = u + 2;
        q->v0 = v + 2;
        q->u1 = u + 0x2D;
        q->v1 = v + 2;
        q->u2 = u + 2;
        q->v2 = v + 0x2D;
        q->u3 = u + 0x2D;
        q->v3 = v + 0x2D;
        if (k > 0) {
            q->clut = (o->plantilla + 0xF0) << 6;
            if (i >= 3) {
                g_trozos[o->sistema].angulo[i] += g_trozos[o->sistema].giro[i];
            } else {
                g_trozos[o->sistema].angulo[i] -= g_trozos[o->sistema].giro[i];
            }
            g_trozos[o->sistema].angulo[i] %= 360;
            fin = 1;
        } else {
            c = q->r0;
            if (g_trozos_turno == 0) {
                if (p->vx != 0) {
                    c++;
                    q->tpage = g_paginas_4bits[2];
                } else if (c > 0) {
                    c--;
                    q->tpage = g_paginas_4bits[1];
                } else {
                    fin = -1;
                }
            }
            if (c == 0xFF) {
                p->vx = 0;
            }
            q->r0 = c;
            q->g0 = c;
            q->b0 = c;
            q->clut = getClut(0x100, o->plantilla + 0xF0);
        }
        Poligono_GiraFT4(q, g_trozos[o->sistema].angulo[i]);
        DrawPrim(q);
    }
    if (fin == -1) {
        Objeto_Desaparece(o, 12);
        Objeto_ApuntaQuitado(o->bit, 1);
        g_sistemas_libres[o->sistema] = 1;
        o->sistema = -1;
    }
    g_trozos_turno = (g_trozos_turno + 1) % 3;
}

/* 0x80034D08: como Particula_MueveSangre, pero las particulas van hacia Kain: con CUERPO_BEBIDO y
 * CUERPO_SANGRE_VA calcula la distancia a su posicion (pantalla_x, pantalla_y mas la correccion de
 * las tablas tx y ty segun su direccion; la segunda fila con FORMA_LOBO). Cerca (distancia al
 * cuadrado menor que 36) la particula se apaga (color 0xFF) y cuenta en g_particulas_llegadas; si
 * no, frena hacia Kain y se dibuja (s->dibujadas cuenta las dibujadas). Devuelve 0 si alguna sigue
 * lejos, cuenta no ha llegado a tope y se dibujo alguna; si no, 1. */
int Particula_LlevaAKain(Objeto *o, int ot, SistemaParticulas *s)
{
    int sx;
    int sy;
    int done = 1;
    long tx[2][8] = { { 10, 10, 10, 15, 25, -8, -10, 4 }, { 10, 10, 42, 15, 14, -8, 6, 36 } };
    long ty[2][8] = { { 27, 21, 8, 5, 5, 2, 6, 22 }, { 27, 21, 10, 5, 37, 2, 10, 42 } };
    int x;
    int y;
    Particula *p;
    FichaCuadro *f;
    int k;
    int c0;
    int c1;
    TILE *q;
    int n;
    int i;
    int dx;
    int dy;
    int d;
    int a;
    int b;
    long *t;
    long *u;
    int kx;
    int ky;

    f = g_personajes_sprite[o->plantilla].fichas + o->cuadro;
    p = &s->part[s->ini];
    s->dibujadas = 0;
    k = o->tipo;
    c0 = g_sangre_sitio[k][0];
    c1 = g_sangre_sitio[k][1] - 10;
    Particula_DaOrigen(&x, &y, o, f);
    x -= ((f->x - c0) * g_escala) >> 12;
    y -= ((f->y + c1) * g_escala) >> 12;
    q = g_tiles_sangre;
    if (s->cuenta == 0) {
        Sonido_TocaSuck();
    }
    s->cuenta++;
    n = s->cuenta * s->ritmo;
    if (s->max < n) {
        n = s->max;
    }
    for (i = 0; i < n; p++, i++) {
        p->x += p->vx;
        p->y += p->vy;
        if (s->tipo == CUERPO_BEBIDO || s->tipo == CUERPO_SANGRE_VA) {
            sx = (p->x >> 8) + x;
            sy = ((p->y - (p->z >> 3)) >> 8) + y;
            t = tx[0];
            kx = g_kain->pantalla_x;
            if (g_kain->forma == FORMA_LOBO) {
                t = tx[1];
            }
            ky = g_kain->pantalla_y;
            dx = sx - (kx + ((t[g_kain->dir] * g_escala) >> 12));
            u = ty[0];
            if (g_kain->forma == FORMA_LOBO) {
                u = ty[1];
            }
            dy = sy - (ky + ((u[g_kain->dir] * g_escala) >> 12));
        }
        d = dx * dx + dy * dy;
        if (d >= 0x24) {
            a = ((dx << 15) / d) >> 3;
            b = ((dy << 15) / d) >> 3;
            done = 0;
            if (dx != 0) {
                p->vx -= a;
            }
            if (dy != 0) {
                p->vy -= b;
            }
            q->x0 = sx;
            q->y0 = sy;
            *(long *)&q->r0 = s->color2[i];
            if (q->r0 != 0xFF) {
                AddPrim(&g_lista_particulas[ot], q);
                s->dibujadas++;
            }
            q++;
        } else {
            q->r0 = 0xFF;
            s->color2[i] = *(long *)&q->r0;
            p->vy = 0;
            p->vx = 0;
            g_particulas_llegadas++;
        }
    }
    if (s->cuenta >= s->tope || s->dibujadas == 0) {
        done = 1;
    }
    return done;
}

/* 0x800351C0: mira un cuadrado de n x n pixeles desde (x, y) y devuelve 1 si
 * alguno no es 0. El ancho de la fila es el del primer cuadro del sprite de o.
 * El original lee de un puntero que no se inicia (un fallo suyo: usa lo que haya
 * en el registro); nadie la llama. */
int Particula_HayPixelEnCuadrado(int x, int y, int n, Objeto *o)
{
    unsigned char *p;
    int w;
    int i;
    int j;

    w = g_personajes_sprite[o->plantilla].fichas->ancho;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if ((p + x + i)[(y + j) * w] != 0) {
                return 1;
            }
        }
    }
    return 0;
}

/* 0x8003525C: mira en el mapa g_bufer_trabajo (filas de ancho w) el bloque de 2x2
 * bytes en (x, y); si la direccion dir del objeto es 5 o mas, x se cuenta
 * desde el borde derecho (w - x). Devuelve 1 si alguno de los cuatro no es 0. */
int Particula_HayPixel(int x, int y, int w, Objeto *o)
{
    unsigned char *p;
    unsigned char *q;

    q = g_bufer_trabajo;
    if (o->dir >= DIR_ABAJO_IZQUIERDA) {
        x = w - x;
    }
    p = q + x;
    q = p + y * w;
    if (q[0] != 0 || q[1] != 0) {
        return 1;
    }
    p += (y + 1) * w;
    if (p[0] != 0 || p[1] != 0) {
        return 1;
    }
    return 0;
}

/* 0x800352E0: busca en la imagen de 4 bits g_bufer_trabajo (ancho w pixeles) el
 * primer pixel no vacio de los cuatro alrededor de (x, y) (espejado si flip) y
 * pone su color de la paleta g_paleta_trabajo en p[4..6] (r, g, b). Si todo es 0 y el
 * color tiene el bit 0x8000, no lo usa. Devuelve 1 si puso un color. */
int Particula_TomaColor(unsigned char *p, int x, int y, int w, int flip, int todo)
{
    unsigned char i;
    unsigned char c;
    unsigned short col;
    unsigned char *q;

    q = g_bufer_trabajo;
    for (i = 0; i < 4; i++) {
        if (flip == 0) {
            c = *(q + (x >> 1) + (i / 2) + (y + (i % 2)) * (w >> 1));
        } else {
            c = *(q + (w - ((x >> 1) + (i / 2))) + (y + (i % 2)) * (w >> 1));
        }
        if ((i + x) & 1) {
            c &= 0xF;
        } else {
            c >>= 4;
        }
        if (c != 0) {
            break;
        }
    }
    if (c == 0) {
        return 0;
    }
    col = g_paleta_trabajo[c];
    if (todo == 0 && (col & 0x8000)) {
        return 0;
    }
    p[4] = (col & 0x1F) << 3;
    p[5] = (col & 0x3E0) >> 2;
    p[6] = (col & 0x7C00) >> 7;
    return 1;
}

/* 0x800353E0: escala por g_escala (punto fijo, 12 bits) la posicion
 * del objeto o menos el origen (g_vista_px, g_vista_py), mas el desplazamiento
 * de la ficha f (su x y su y), y la guarda en *x y *y. */
void Particula_DaOrigen(int *x, int *y, Objeto *o, FichaCuadro *f)
{
    int px, ox, py, oy;

    px = ((o->px >> 16) * g_escala) >> 12;
    ox = (g_vista_px * g_escala) >> 12;
    py = ((o->py >> 16) * g_escala) >> 12;
    oy = (g_vista_py * g_escala) >> 12;
    *x = px - ox + ((f->x * g_escala) >> 12);
    *y = py - oy + ((f->y * g_escala) >> 12);
}

/* 0x8003548C: un paso del sistema de particulas s del objeto o segun su tipo: con CUERPO_BEBIDO,
 * CUERPO_SANGRE_VA y CUERPO_VUELVE las particulas van hacia Kain (Particula_LlevaAKain) y, cuando
 * llegan, Kain las bebe: segun la sangre del objeto le sube la energia (SANGRE_AZUL), le quita vida
 * (SANGRE_NEGRA) o se la da (las demas), en proporcion a las particulas que ya han llegado; con
 * SANGRE_VERDE deja ademas g_veneno en 100. Con los demas tipos las mueve Particula_MueveCuerpo o
 * Particula_MueveSangre. Al pasar de tope cuadros se acaba, salvo con CUERPO_SANGRA_A_KAIN:
 * entonces pasa a CUERPO_SANGRE_VA. Devuelve 1 si ha terminado. */
int Particula_Avanza(int ot, SistemaParticulas *s, Objeto *o)
{
    int r = 0;
    int chupa = 0;
    int t;

    s->pasos--;
    if (s->tipo == CUERPO_BEBIDO || s->tipo == CUERPO_SANGRE_VA) {
        chupa = 1;
        if (Particula_LlevaAKain(o, ot, s) != 0) {
            if (o->vida != 0) {
                o->velocidad_caza = g_mapa.plantillas[o->plantilla].velocidad_caza;
                o->velocidad_paseo = g_mapa.plantillas[o->plantilla].velocidad_paseo;
            }
            if (o->sangre == SANGRE_AZUL) {
                g_kain->energia += 10;
            } else if (o->sangre == SANGRE_NEGRA) {
                g_kain->vida -= (s->max - s->dibujadas) * 30 / s->max;
                g_sangre_negra = 1;
                g_veneno_baja = 0;
                Kain_CompruebaVida();
            } else if (o->sangre == SANGRE_VERDE) {
                g_kain->vida += (s->max - s->dibujadas) * 30 / s->max;
                g_barra_veneno = 0;
                g_veneno = 100;
                g_veneno_baja = 0;
            } else {
                g_kain->vida += (s->max - s->dibujadas) * 30 / s->max;
                g_sangre_negra = 0;
                Kain_BajaVeneno(g_veneno >> 1);
            }
            s->pasos = 1;
            r = 1;
        }
    } else if (s->tipo == CUERPO_VUELVE) {
        chupa = 1;
        if (Particula_LlevaAKain(o, ot, s) != 0) {
            if (o->sangre == SANGRE_AZUL) {
                g_kain->energia += 10;
            } else if (o->sangre == SANGRE_NEGRA) {
                g_kain->vida -= (s->max - s->dibujadas) * 30 / s->max;
                g_sangre_negra = 1;
                g_veneno_baja = 0;
                Kain_CompruebaVida();
            } else if (o->sangre == SANGRE_VERDE) {
                g_kain->vida += (s->max - s->dibujadas) * 30 / s->max;
                g_barra_veneno = 0;
                g_veneno = 100;
                g_veneno_baja = 0;
            } else {
                g_kain->vida += (s->max - s->dibujadas) * 30 / s->max;
                g_sangre_negra = 0;
                Kain_BajaVeneno(g_veneno >> 1);
            }
            r = 1;
            o->efecto = CUERPO_ENTERO;
            s->pasos = 1;
        }
    } else if (s->tipo != CUERPO_SANGRA && s->tipo != CUERPO_SANGRA_A_KAIN) {
        if (s->tipo == CUERPO_SE_DESHACE || s->tipo == CUERPO_ARDE) {
            t = 0;
        } else {
            t = 1;
        }
        Particula_MueveCuerpo(ot, t, s, o);
    }
    if ((s->pasos > 0 && ((s->tipo == CUERPO_IMPLOTA && s->cuenta > 30) || s->tipo == CUERPO_REVIENTA
                          || s->tipo == CUERPO_SE_DESPELLEJA || s->tipo == CUERPO_ESTALLA
                          || s->tipo == CUERPO_SANGRA || s->tipo == CUERPO_SANGRA_A_KAIN))
        || (s->tipo == CUERPO_VUELVE && chupa == 0) || s->tipo == CUERPO_TROZOS) {
        Particula_MueveSangre(o, ot, s);
    } else if (s->tipo != CUERPO_BEBIDO && s->tipo != CUERPO_SANGRE_VA && s->tipo != CUERPO_VUELVE) {
        s->cuenta++;
    }
    if (s->cuenta > s->tope) {
        if (o->efecto == CUERPO_SANGRA_A_KAIN) {
            s->tipo = CUERPO_SANGRE_VA;
            o->efecto = CUERPO_SANGRE_VA;
            s->cuenta = 1;
            s->tope = 120;
            s->pasos = 100;
        } else {
            r = 1;
            s->pasos = 1;
        }
    }
    return r;
}

/* 0x80035A90: un paso del sistema de particulas del objeto o
 * (Particula_Avanza), en la lista ot. Cuando acaba lo deja libre y, segun
 * efecto: el 13 pasa al 11; el 3 (Kain ha bebido) mata al objeto si no le queda
 * vida; los demas, menos el 4 y el 16, lo quitan. La fuente da un premio
 * segun la seccion y una voz: 0 a 2 suben nivel, 3 a 5 suben regeneracion, 6 y
 * 7 ponen resiste_nieve y resiste_lluvia, y 8 g_beguile_hay. El original recibe
 * tambien el sprite b y no lo usa. */
void Particula_AtiendeObjeto(int ot, Objeto *o, SpriteObjeto *b)
{
    SistemaParticulas *s;
    int t;

    s = &g_sistemas[o->sistema];
    ClearOTag(&g_lista_particulas[ot], 1);
    if (Particula_Avanza(ot, s, o) != 0) {
        t = o->efecto;
        if (t == CUERPO_SE_DESPELLEJA) {
            o->efecto = CUERPO_DESPELLEJADO;
        } else {
            if (t == CUERPO_BEBIDO) {
                if (o->tipo != PERSONAJE_FUENTE || o->sangre == SANGRE_NEGRA
                    || (g_kain->vida + 1 >= g_kain->vida_max && o->sangre == SANGRE_ROJA)) {
                    if (o->efecto != CUERPO_BEBIDO || o->vida <= 0) {
                        o->estado = OBJETO_CAE;
                        o->anim = ANIM_CAE;
                        o->quitado = QUITADO_CUERPO;
                        o->cuadro = 0;
                        o->dir_anim = DIR_ABAJO;
                        o->dir = DIR_ABAJO;
                        o->espera_cuenta = 0;
                        Sonido_TocaMuerteObjeto(o);
                        if (o->tipo == PERSONAJE_FUENTE) {
                            long voces[10] = { 0x14, 0x14, 0x14, 0x15, 0x15, 0x15, 0x17, 0x18, 0x22F, 0x1C };

                            if (Objeto_SigueEnMapa(o->bit) != 0) {
                                switch (g_seccion) {
                                case 0:
                                case 1:
                                case 2:
                                    g_kain->nivel++;
                                    break;
                                case 3:
                                case 4:
                                case 5:
                                    g_kain->regeneracion++;
                                    break;
                                case 6:
                                    g_kain->resiste_nieve = 1;
                                    break;
                                case 7:
                                    g_kain->resiste_lluvia = 1;
                                    break;
                                case 8:
                                    g_beguile_hay = 1;
                                    break;
                                }
                                Voz_Encola(voces[g_seccion]);
                                g_fuente_secando = 60;
                            } else {
                                Voz_Encola(voces[9]);
                            }
                            o->paso = 0;
                        } else {
                            g_resultados[RESULTADO_COMIDAS]++;
                            o->paso = 1;
                        }
                    }
                }
            } else if (t != CUERPO_SANGRA && t != CUERPO_SANGRE_VA) {
                Objeto_Desaparece(o, t);
            }
            o->efecto = CUERPO_ENTERO;
        }
        g_sistemas_libres[o->sistema] = 1;
        o->sistema = -1;
    }
    DrawSync(0);
    DrawOTag(&g_lista_particulas[ot]);
}
