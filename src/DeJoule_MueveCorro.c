#include "funciones.h"

/* 0x8006C50C: mueve la entrada e en circulo alrededor de DeJoule, el objeto 1 de g_mapa.objetos (el
 * punto 32 pixeles por encima): con CORRO_DEJOULE_DENTRO, a 45 pixeles y sumando a su ANGULO (0 a
 * 360); con CORRO_DEJOULE_FUERA, a 90 y restando. Si toca a Kain lo golpea (DeJoule_GolpeaConCorro,
 * con la direccion en 16 partes), salvo que acabe de recibir otro golpe (empuje); si no, y da con
 * un efecto lanzado por Kain (DeJoule_GastaProyectil), empieza a desaparecer. Con BRILLO distinto
 * de 0 no hace ninguna de las dos cosas. Al final la dibuja (DeJoule_DibujaCorro). */
void DeJoule_MueveCorro(Efecto *e)
{
    Objeto *k = &g_mapa.objetos[1];
    POLY_FT4 *p = &e->prim;
    int d = 0;
    int ang;
    int a;
    int r;
    int alreves;
    int paso;

    if (ANGULO(e) > 360) {
        ANGULO(e) = 0;
    } else if (ANGULO(e) < 0) {
        ANGULO(e) = 360;
    }
    ang = (ANGULO(e) << 12) / 360;
    a = ANGULO(e) + 11;
    if (a > 360) {
        a = 1;
    }
    if (a >= 338) {
        d = 15;
    } else if (a >= 316) {
        d = 14;
    } else if (a >= 293) {
        d = 13;
    } else if (a >= 271) {
        d = 12;
    } else if (a >= 248) {
        d = 11;
    } else if (a >= 226) {
        d = 10;
    } else if (a >= 203) {
        d = 9;
    } else if (a >= 181) {
        d = 8;
    } else if (a >= 158) {
        d = 7;
    } else if (a >= 136) {
        d = 6;
    } else if (a >= 113) {
        d = 5;
    } else if (a >= 91) {
        d = 4;
    } else if (a >= 68) {
        d = 3;
    } else if (a >= 46) {
        d = 2;
    } else if (a >= 23) {
        d = 1;
    }
    alreves = e->estado & CORRO_DEJOULE_FUERA;
    paso = 3;
    paso += alreves != 0;
    if (e->estado & CORRO_DEJOULE_DENTRO) {
        r = 45;
        ANGULO(e) += paso;
    } else if (alreves) {
        r = 90;
        ANGULO(e) -= paso;
    }
    e->px = ((r * rsin(ang) >> 12) << 16) + k->px;
    e->py = (((r * rcos(ang) >> 12) - 32) << 16) + k->py;
    if (DeJoule_CorroTocaAKain(e->px >> 16, e->py >> 16) != 0) {
        if (BRILLO(e) == 0 && g_kain->empuje <= 0) {
            DeJoule_GolpeaConCorro(d);
        }
    } else if (BRILLO(e) == 0) {
        if (DeJoule_GastaProyectil(e->px >> 21, e->py >> 21) != 0) {
            BRILLO(e) = 0x30;
        }
    }
    DeJoule_DibujaCorro(e, p);
}
