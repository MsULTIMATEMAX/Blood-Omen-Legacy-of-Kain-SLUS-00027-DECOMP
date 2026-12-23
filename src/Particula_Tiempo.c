/* 0x8003D190-0x8003DB7C: el tiempo que hace: la lluvia, la nieve y el fuego. */
#include "funciones.h"

long g_tiempo_empezadas = 0; /* pasos desde que empieza el tiempo que hace, y cada cuatro se pone en marcha una
                              * particula mas */

/* 0x8003D190: prepara n * 5 / 2 particulas de lo que dice modo (TIEMPO_; con TIEMPO_NIEVE, a = 1)
 * con Particula_EmpiezaTiempo(a) y pone g_tiempo_empezadas = 1. */
void Particula_PreparaTiempo(int modo, int a, unsigned int n)
{
    g_tiempo = modo;
    if (modo == TIEMPO_NIEVE) {
        a = 1;
    }
    g_tiempo_cuantas = n * 5 / 2;
    Particula_EmpiezaTiempo(a);
    g_tiempo_empezadas = 1;
}

/* 0x8003D1E0: elige al azar cuantas particulas hay (g_tiempo_cuantas: 100 a 150 con TIEMPO_FUEGO,
 * 200 a 640 con los demas) y las prepara: primitiva TILE (TIEMPO_NIEVE y TIEMPO_FUEGO) o LINE_F2,
 * color de la tabla t (o rojizo al azar con TIEMPO_FUEGO), velocidad (vx a partir de a << 8 y vy) y
 * posicion al azar en pantalla (mas g_camara_antes_px y g_camara_antes_py). Con TIEMPO_LLUVIA y
 * TIEMPO_FUEGO g_tiempo_lado guarda el signo de a. */
void Particula_EmpiezaTiempo(int a)
{
    long t[4] = {0xCD, 0xF5, 0xB9, 0xE1};
    int dx;
    int dy;
    int i;
    int c;
    TILE *p;
    ParticulaTiempo *q;

    if (g_tiempo == TIEMPO_FUEGO) {
        g_tiempo_cuantas = Azar_Entre(100, 150);
    } else {
        g_tiempo_cuantas = Azar_Entre(200, 640);
    }
    q = g_tiempo_particulas;
    p = g_tiempo_primitivas;
    if (g_tiempo == TIEMPO_LLUVIA || g_tiempo == TIEMPO_FUEGO) {
        if (a < 0) {
            g_tiempo_lado = -1;
        } else {
            g_tiempo_lado = 1;
        }
    }
    dx = Azar_Entre(-0x180, 0x180) + (a << 8);
    if (g_tiempo == TIEMPO_NIEVE) {
        dy = Azar_Entre(0, 0x180);
    } else {
        dy = Azar_Entre(0x200, 0x400);
    }
    for (i = 0; i < g_tiempo_cuantas; p++, q++, i++) {
        if (g_tiempo == TIEMPO_NIEVE || g_tiempo == TIEMPO_FUEGO) {
            SetTile(p);
        } else {
            SetLineF2(p);
        }
        g_tiempo_x[i] = Azar_Entre(-480, 480);
        c = t[i % 4];
        if (g_tiempo == TIEMPO_LLUVIA) {
            c -= 100;
            p->r0 = c;
            p->g0 = c;
            p->b0 = c;
        } else if (g_tiempo == TIEMPO_FUEGO) {
            p->r0 = Azar_Entre(0x50, 0x82);
            p->g0 = 0x28;
            p->b0 = 0x28;
        } else if (g_tiempo == TIEMPO_NIEVE) {
            p->r0 = c;
            p->g0 = c;
            p->b0 = c;
        }
        if (g_tiempo == TIEMPO_NIEVE) {
            q->vx = dx + Azar_Entre(-0x100, 0x200);
            q->vy = dy + Azar_Entre(0x80, 0x200);
        } else {
            q->vy = dy * 4;
            q->vx = dx;
        }
        q->unk4 = 0;
        q->x = (g_tiempo_x[i] + g_camara_antes_px) << 8;
        q->y = (Azar_Entre(0, 0x1E0) + g_camara_antes_py) << 8;
        q->suelo = Azar_Entre(0x14, 0x1E0);
        q->vy += q->suelo;
        if (g_tiempo == TIEMPO_NIEVE) {
            p->x0 = q->x >> 8;
            p->y0 = q->y >> 8;
            p->w = 1;
            p->h = 1;
        } else if (g_tiempo == TIEMPO_FUEGO) {
            p->x0 = q->x >> 8;
            p->y0 = q->y >> 8;
            p->w = 2;
            p->h = 2;
        } else {
            p->x0 = q->x >> 8;
            p->y0 = q->y >> 8;
            p->w = (q->x >> 8) + 2;
            p->h = (q->y >> 8) + 2;
            SetSemiTrans(p, 1);
        }
    }
}

/* 0x8003D59C: un paso de la lluvia, la nieve o el fuego (g_tiempo) en la lista n de
 * g_lista_particulas. Sin g_mapa.interior las mueve y las dibuja; cada 4 pasos sale una mas. Con
 * g_tiempo_turno = 0 y sin zoom no se mueven. Al llegar abajo (suelo) vuelven arriba; las de
 * TIEMPO_NIEVE antes se apagan poco a poco. Una de cada 1000 veces pone g_lluvia_hiere o, con
 * TIEMPO_NIEVE, g_nieve_hiere; con TIEMPO_FUEGO solo si Kain tiene armadura, y entonces suena
 * Sonido_TocaFlay y la primera animacion de Particula_AnimaLlama va sobre el. Con TIEMPO_LLUVIA y
 * TIEMPO_FUEGO, una de cada 600 veces hay un destello con su sonido (Sonido_TocaTrueno): durante
 * g_relampago pasos (16 a 32), en uno de cada 8, el color de todo el mapa (rojo, verde y azul:
 * g_luz_roja, g_luz_verde y g_luz_azul; Luz_PoneEnPoligono) o de g_luz_fuera_r, g_luz_fuera_g y
 * g_luz_fuera_b pasa a 31. */
void Particula_MueveTiempo(int n)
{
    long t[4] = {0xCD, 0xF5, 0xB9, 0xE1};
    ParticulaTiempo *q;
    TILE *p;
    int x;
    int y;
    int vx;
    int d;
    int vy;
    int c;
    int total;
    int i;
    int j;
    int k;
    int kain;

    if (g_mapa.interior == 0) {
        q = g_tiempo_particulas;
        p = g_tiempo_primitivas;
        ClearOTag(&g_lista_particulas[n], 1);
        AddPrim(&g_lista_particulas[n], &g_modo_tiempo);
        if ((g_tiempo_empezadas >> 2) < g_tiempo_cuantas) {
            total = g_tiempo_empezadas >> 2;
            g_tiempo_empezadas++;
        } else {
            total = g_tiempo_cuantas;
        }
        for (i = 0; i < total; p++, q++, i++) {
            x = (q->x >> 8) - g_camara_antes_px;
            y = (q->y >> 8) - g_camara_antes_py;
            vx = q->vx;
            vy = q->vy;
            if (q->suelo < y) {
                if (g_tiempo == TIEMPO_LLUVIA || g_tiempo == TIEMPO_FUEGO) {
                    q->x = (g_tiempo_x[i] + g_camara_antes_px) << 8;
                    q->y = (g_camara_antes_py - 0x50) << 8;
                } else {
                    c = p->r0;
                    c -= 4;
                    if (c < 4) {
                        q->x = (Azar_Entre(-0x140, 0x1E0) + g_camara_antes_px) << 8;
                        q->y = (g_camara_antes_py - 0x50) << 8;
                        SetSemiTrans(p, 0);
                        c = t[i % 4];
                        p->r0 = c;
                        p->g0 = c;
                        p->b0 = c;
                        x = (q->x >> 8) - g_camara_antes_px;
                        y = (q->y >> 8) - g_camara_antes_py;
                    } else {
                        p->r0 = c;
                        p->g0 = c;
                        p->b0 = c;
                        SetSemiTrans(p, 1);
                    }
                }
            } else if (g_tiempo_turno != 0 || g_escala != 0x1000) {
                q->x += vx;
                q->y += vy;
            }
            d = (0x78 - x) * (0x1000 - g_escala) >> 12;
            x += d;
            d = (0x78 - y) * (0x1000 - g_escala) >> 12;
            y += d;
            if (x > 0 && x < 0x100 && y > 0 && y < 0xF0) {
                if (g_tiempo == TIEMPO_NIEVE) {
                    p->w = 1;
                    p->x0 = x;
                    p->y0 = y;
                    p->h = 1;
                } else if (g_tiempo == TIEMPO_FUEGO) {
                    p->x0 = x;
                    p->y0 = y;
                    p->w = 2;
                    p->h = 2;
                } else {
                    p->x0 = x;
                    p->y0 = y;
                    p->w = x + g_tiempo_lado;
                    p->h = y + 1;
                }
                AddPrim(&g_lista_particulas[n], p);
            }
        }
        DrawSync(0);
        DrawOTag(&g_lista_particulas[n]);
        kain = 0;
        if (g_tiempo == TIEMPO_LLUVIA || g_tiempo == TIEMPO_FUEGO) {
            if (Azar_Entre(0, 1000) == 1) {
                if (g_tiempo != TIEMPO_FUEGO || g_kain->armadura != ARMADURA_HIERRO) {
                    g_lluvia_hiere = 1;
                    if (g_tiempo == TIEMPO_FUEGO) {
                        Sonido_TocaFlay(g_kain->x, g_kain->y);
                        kain = 1;
                    }
                }
            }
            if (g_tiempo == TIEMPO_FUEGO) {
                for (i = 0; i < 8; i++) {
                    Particula_AnimaLlama(i, kain);
                    kain = 0;
                }
            }
        } else if (g_tiempo == TIEMPO_NIEVE) {
            if (Azar_Entre(0, 1000) == 1) {
                g_nieve_hiere = 1;
            }
        }
    }
    if (g_tiempo != TIEMPO_NIEVE && Azar_Entre(0, 600) == 1 && g_relampago == 0) {
        g_relampago = Azar_Entre(0x10, 0x20);
        Sonido_TocaTrueno();
    }
    if (g_relampago != 0) {
        if ((g_relampago & 7) == 0) {
            if (g_mapa.interior != 0) {
                g_luz_fuera_r = g_luz_fuera_g = g_luz_fuera_b = 0x1F;
            } else {
                for (k = 0; k < 81; k++) {
                    for (j = 0; j < 81; j++) {
                        g_luz_azul[k][j] = 0x1F;
                        g_luz_verde[k][j] = 0x1F;
                        g_luz_roja[k][j] = 0x1F;
                    }
                }
            }
        }
        g_relampago--;
    }
}
