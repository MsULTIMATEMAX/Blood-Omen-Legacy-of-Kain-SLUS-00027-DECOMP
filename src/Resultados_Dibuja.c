#include "variables.h"

/* Copia r a (X, Y) de los dos buferes: el de dibujo y el que se ve. */
#define COPIA(X, Y) \
    COPIA_AL_BUFER(&r, X, Y); \
    COPIA_A_LA_PANTALLA(&r, X, Y)
/* Cifra N (o el dibujo 10, que va detras de las cifras) de la imagen de
 * Resultados_Carga: 10x12 en (134 + N x 10, 256). */
#define DIGITO(N, X, Y) \
    r.x = (N) * 10 + 134; \
    r.y = 256; \
    r.w = 10; \
    r.h = 12; \
    COPIA(X, Y)

/* 0x8006E5E8: dibuja la pantalla de resultados con MoveImage, en los dos buferes:
 * el fondo (la imagen de g_imagen_pantalla) y, cifra a cifra, los siete valores de
 * g_resultados: [0] con 5 cifras, [1] y [2] con 4, [3] y [4] con 3, [5] con 2, y [6]
 * (de 0 a 10) como una de las bandas de 134x16 que hay desde (0, 256). Detras de
 * [3] dibuja siempre los trozos 10, 1, 0 y 0. */
void Resultados_Dibuja(void)
{
    RECT r;
    int i;

    MoveImage(&g_imagen_pantalla.rect, g_bufer->draw.clip.x, g_bufer->draw.clip.y);
    MoveImage(&g_imagen_pantalla.rect, g_bufer->disp.disp.x, g_bufer->disp.disp.y);

    DIGITO(g_resultados[RESULTADO_MUERTES] / 10000, 140, 59);
    DIGITO(g_resultados[RESULTADO_MUERTES] % 10000 / 1000, 150, 59);
    DIGITO(g_resultados[RESULTADO_MUERTES] % 1000 / 100, 160, 59);
    DIGITO(g_resultados[RESULTADO_MUERTES] % 100 / 10, 170, 59);
    DIGITO(g_resultados[RESULTADO_MUERTES] % 10, 180, 59);

    for (i = 1; i < 3; i++) {
        DIGITO(g_resultados[i] / 1000, 140, 59 + i * 22);
        DIGITO(g_resultados[i] % 1000 / 100, 150, 59 + i * 22);
        DIGITO(g_resultados[i] % 100 / 10, 160, 59 + i * 22);
        DIGITO(g_resultados[i] % 10, 170, 59 + i * 22);
    }

    DIGITO(g_resultados[RESULTADO_SECRETOS] / 100, 140, 125);
    DIGITO(g_resultados[RESULTADO_SECRETOS] % 100 / 10, 150, 125);
    DIGITO(g_resultados[RESULTADO_SECRETOS] % 10, 160, 125);
    DIGITO(10, 170, 125); /* parece "/100": los secretos son 100 (de Kain) */
    DIGITO(1, 180, 125);
    DIGITO(0, 190, 125);
    DIGITO(0, 200, 125);

    DIGITO(g_resultados[RESULTADO_DIAS] / 100, 140, 147);
    DIGITO(g_resultados[RESULTADO_DIAS] % 100 / 10, 150, 147);
    DIGITO(g_resultados[RESULTADO_DIAS] % 10, 160, 147);

    DIGITO(g_resultados[RESULTADO_HORA] / 10, 202, 147);
    DIGITO(g_resultados[RESULTADO_HORA] % 10, 212, 147);

    r.x = 0;
    r.y = g_resultados[RESULTADO_RANGO] * 16 + 256;
    r.w = 134;
    r.h = 16;
    COPIA(140, 167);
}
