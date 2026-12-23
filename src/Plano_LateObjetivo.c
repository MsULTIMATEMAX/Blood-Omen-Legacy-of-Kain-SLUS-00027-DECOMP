#include "funciones.h"

/* Dibuja la ficha f en (x, y) con el POLY_FT4 g_poli_plano y el brillo *p. */
#define DIBUJA_FICHA() \
    g_poli_plano.x0 = x; \
    g_poli_plano.y0 = y; \
    g_poli_plano.x1 = x + f->ancho; \
    g_poli_plano.y1 = y; \
    g_poli_plano.x2 = x; \
    g_poli_plano.y2 = y + f->alto; \
    g_poli_plano.x3 = x + f->ancho; \
    g_poli_plano.y3 = y + f->alto; \
    g_poli_plano.u0 = 0; \
    g_poli_plano.v0 = 0; \
    g_poli_plano.u1 = f->ancho; \
    g_poli_plano.v1 = 0; \
    g_poli_plano.u2 = 0; \
    g_poli_plano.v2 = f->alto; \
    g_poli_plano.u3 = f->ancho; \
    g_poli_plano.v3 = f->alto; \
    g_poli_plano.r0 = *p; \
    g_poli_plano.g0 = *p; \
    g_poli_plano.b0 = *p; \
    DrawPrim(&g_poli_plano)

/* 0x80042910: hace subir y bajar el brillo n (g_marca_brillo) entre dos topes: 8 y 0xF8, o 0x40 y
 * 0xC0 (a la mitad de velocidad) si n no es 0 y g_destino es DESTINO_NINGUNO; al llegar a uno
 * cambia de sentido. Con ese brillo dibuja la imagen g_objetivo de g_plano_fichas en su sitio y, si
 * n no es 0 y g_elige_destino esta puesto, tambien la g_destino. No hace nada con FORMA_PROLOGO. */
void Plano_LateObjetivo(unsigned char n)
{
    int max;
    int min;
    short *p;
    signed char *q;
    p = &g_marca_brillo[n];
    q = &g_marca_paso[n];
    if (g_kain->forma == FORMA_PROLOGO) {
        return;
    }
    if (n != 0 && g_destino == DESTINO_NINGUNO) {
        max = 0xC0;
        min = 0x40;
        *p += *q >> 1;
    } else {
        max = 0xF8;
        min = 8;
        *p += *q;
    }
    if (g_marca_brillo[n] > max) {
        *p = max;
        *q = -*q;
    } else if (*p < min) {
        *p = min;
        *q = -*q;
    }
    if (n == 0) {
        FichaCuadro *f;
        int x;
        int y;

        f = &g_plano_fichas[g_objetivo];
        x = g_destinos_plano_x[g_objetivo] - g_plano_x;
        y = g_destinos_plano_y[g_objetivo] - g_plano_y;
        Sprite_SubeCuadroCeros(g_plano_pixeles, f, 0, 1);
        Plano_SubePaleta(0);
        DIBUJA_FICHA();
    } else {
        FichaCuadro *f;
        int x;
        int y;

        f = &g_plano_fichas[g_objetivo];
        x = g_destinos_plano_x[g_objetivo] - g_plano_viaje_x;
        y = g_destinos_plano_y[g_objetivo] - g_plano_viaje_y;
        Sprite_SubeCuadroCeros(g_plano_pixeles, f, 0, 1);
        Plano_SubePaleta(0);
        DIBUJA_FICHA();
        if (g_elige_destino != 0) {
            f = &g_plano_fichas[g_destino];
            x = g_destinos_plano_x[g_destino] - g_plano_viaje_x;
            y = g_destinos_plano_y[g_destino] - g_plano_viaje_y;
            Sprite_SubeCuadroCeros(g_plano_pixeles, f, 0, 1);
            Plano_SubePaleta(1);
            DIBUJA_FICHA();
        }
    }
}
