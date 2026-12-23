#include "funciones.h"

/* Una columna de casillas de 32 x 32 desde y0 hacia arriba, cada una 8 pixeles
 * mas alta y mas oscura que la anterior, con una de las tres imagenes al azar. */
#define COLUMNA() \
    r = rand() % 3 * 32; \
    e->prim.u0 = u; \
    e->prim.v0 = r; \
    e->prim.u1 = u + 0x1F; \
    e->prim.v1 = r; \
    e->prim.u2 = u; \
    e->prim.v2 = r + 0x20; \
    e->prim.u3 = u + 0x1F; \
    e->prim.v3 = r + 0x20; \
    x = ((i + k) * 32 + 0x21F - g_malek_repite * 16) << 16; \
    for (m = 0; m < g_malek_repite >> 1; m++) { \
        c = 0x80 - m * 16; \
        Poligono_ColocaFT4(&e->prim, x, y0 - (m << 19), w, w, 1); \
        e->prim.r0 = c; \
        e->prim.g0 = c; \
        e->prim.b0 = c; \
        DrawPrim(e); \
    }

/* 0x80069984: el barrido de Malek (g_malek_numero), que empieza cuando llega al cuadro 0x11
 * (g_malek_repite = 1). Son dos filas, separadas 32 pixeles, de g_malek_repite columnas entre los
 * dos bordes, centradas en x = 0x21F; g_malek_repite crece hasta 12, uno cada dos cuadros, y las
 * filas bajan un pixel por cuadro (g_malek_y). En el cuadro 0x13 Malek pasa a OBJETO_ATACA. */
void Malek_AnimaBarrido(Efecto *e)
{
    int j;
    long y0;
    int w;
    Objeto *o;
    int i;
    int k;
    int m;
    int u;
    int r;
    int c;
    long x;

    o = &g_mapa.objetos[g_malek_numero];
    if (g_malek_repite != 0) {
        w = (g_escala * 32) >> 12;
        for (j = 0; j < 2; j++) {
            k = 0;
            y0 = (j << 21) + g_malek_y;
            for (i = 0; i < 3; i++) {
                if (i != 1) {
                    u = (i + (1 - j) * 3) * 32;
                    COLUMNA();
                } else {
                    u = (i - j) * 96 + 32;
                    for (k = 0; k < g_malek_repite; k++) {
                        COLUMNA();
                    }
                    k--;
                }
            }
        }
        if (g_malek_repite < 12) {
            g_malek_caidas++;
            if (g_malek_caidas % 2 == 0) {
                g_malek_repite++;
            }
        }
        Malek_GolpeaBarrido(y0, e);
        g_malek_y += 0x10000;
        if (o->paso == 0x13) {
            o->estado = OBJETO_ATACA;
            o->anim = ANIM_ATACA;
            o->paso = 0;
        }
    } else if (o->paso == 0x11) {
        g_malek_repite = 1;
    }
}
