#include "funciones.h"

/* 0x80044440: dibuja el efecto n de g_efectos segun su estado: EFECTO_SALE y EFECTO_VUELA, carga su
 * cuadro y dibuja su POLY_FT4 (Efecto_GiraHaciaObjetivo le da luz en algunos tipos); EFECTO_MANCHA,
 * Efecto_AnimaMancha; EFECTO_BARRIDO, Malek_AnimaBarrido; si no, los que ha lanzado Nupraptor
 * (Nupraptor_MueveFila o Nupraptor_MueveCorro) y los de DeJoule (DeJoule_MueveCorro). */
void Efecto_Dibuja(int n)
{
    Efecto *e;
    unsigned char c;

    e = &g_efectos[n];
    c = e->estado;
    if (c < EFECTO_MANCHA) {
        if (e->cuadro < 0) {
            return;
        }
        if (e->lanzador == NUMERO_KAIN && g_kain->forma != FORMA_POSEIDO) {
            e->prim.tpage = g_pagina_efectos;
        } else {
            e->prim.tpage = g_pagina_personajes;
        }
        if (e->tipo != PROYECTIL_GAS) {
            Sprite_SubeCuadroCeros(e->pixeles, e->fichas + e->cuadro, 0,
                          e->lanzador == NUMERO_KAIN ? g_kain->forma != FORMA_POSEIDO : 0);
        } else {
            Sprite_SubeCuadro(e->pixeles, e->fichas + e->cuadro, 0, 0);
        }
        e->prim.u0 = 0;
        e->prim.v0 = 0;
        e->prim.u1 = e->fichas[e->cuadro].ancho - 1;
        e->prim.v1 = 0;
        e->prim.u2 = 0;
        e->prim.v2 = e->fichas[e->cuadro].alto - 1;
        e->prim.u3 = e->fichas[e->cuadro].ancho - 1;
        e->prim.v3 = e->fichas[e->cuadro].alto - 1;
        if ((e->estado == EFECTO_VUELA && (e->tipo < PROYECTIL_FLECHA_ABAJO || e->tipo > PROYECTIL_GAS)
               && (e->tipo < PROYECTIL_FUEGO_DERECHA || e->tipo > PROYECTIL_FUEGO_ABAJO)) ||
            e->tipo == PROYECTIL_PINCHO) {
            Efecto_GiraHaciaObjetivo(&e->prim, e);
        }
        DrawPrim(&e->prim);
    } else if (e->estado == EFECTO_MANCHA) {
        Efecto_AnimaMancha(e);
    } else if (e->estado == EFECTO_BARRIDO) {
        Malek_AnimaBarrido(e);
    } else if (e->tipo_lanzador == PERSONAJE_NUPRAPTOR && e->estado != EFECTO_LIBRE) {
        if (g_nupraptor_fase < 4) {
            Nupraptor_MueveFila(e);
        } else {
            Nupraptor_MueveCorro(e);
        }
    } else if (e->tipo_lanzador == PERSONAJE_DEJOULE && e->estado != EFECTO_LIBRE) {
        DeJoule_MueveCorro(e);
    }
}
