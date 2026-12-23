/* 0x8008F8A8-0x800913C5: las animaciones de Kain, que son solo datos. No se sabe en que archivo del
 * original estaban. */
#define SOLO_DATOS
#include "funciones.h"

/* Las listas: que cuadro toca en cada paso, contando desde 1. Una fila por animacion, y su numero lo
 * da g_formas_animaciones. Lo que falta de cada fila son ceros. Cuantos pasos se dan lo dicen
 * g_kain_anim_pasos, g_golpes_pasos y g_conjuro_pasos */

/* Al andar */
unsigned char g_kain_lista_anda[10][32] = {
    { 1, 1, 2, 2, 3, 3, 4, 5, 6, 6, 7, 7, 8, 8, 9, 10, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0 },
    { 0 },
    { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 },
    { 0 }
};

/* Los golpes (g_golpes_cuadros) y los hechizos (g_conjuro_cuadros) */
unsigned char g_kain_lista_golpes[30][80] = {
    {
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
    },
    { 1, 2, 4, 5, 7, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21 },
    { 1, 2, 3, 4, 5, 6, 7, 8, 8, 9, 10, 11, 12 }, /* hechizo que se lanza */
    { 1, 1, 2, 2, 3, 3, 4, 4, 5, 6, 7, 7, 8, 8, 9, 10, 10, 11, 11, 12, 12, 13, 14, 15, 16 },
    { 0 },
    { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21 },
    {
        22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 31, 32, 32, 33, 33, 34, 34, 35, 35, 36, 36, 5, 4,
        3, 2, 1
    },
    { 5, 6, 7, 8, 9, 9, 10, 11, 12, 13, 13, 14, 14, 15, 16, 17, 18, 19, 20, 21 },
    { /* hechizo sobre Kain */
        1, 1, 2, 2, 3, 3, 4, 4, 5, 6, 7, 7, 7, 8, 8, 8, 9, 9, 10, 10, 11, 12, 12, 12, 12, 13, 13,
        13, 14, 14, 15, 16, 17, 17
    },
    { 0 },
    { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 19, 20, 21 },
    { 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 19, 20, 21 },
    { 27, 28, 29, 30, 31, 31, 32, 33, 34, 35, 36, 37, 38, 39, 39, 40, 40, 41, 42 },
    {
        6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29,
        30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42
    },
    {
        1, 1, 2, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 17, 18, 18, 19, 20, 21,
        22, 23, 24, 25, 26, 27, 27, 1, 1
    },
    {
        1, 1, 2, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 17, 18, 19, 20, 21, 22,
        23, 24, 25, 26, 27, 28, 28, 1, 1
    },
    { 0 },
    {
        1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 19, 20, 20, 21, 21,
        22, 23, 24, 25, 25
    },
    {
        26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 40, 41, 41, 42, 42, 43, 44, 45,
        45
    },
    { 0 },
    { 1, 2, 3, 4, 5, 6, 7, 8 },
    { 15, 16, 17, 18, 19, 19, 20, 20, 21, 21, 22, 23, 24, 25, 25 },
    {
        14, 15, 16, 17, 18, 19, 20, 34, 35, 36, 37, 38, 39, 40, 41, 42, 14, 15, 16, 17, 18, 19, 20,
        34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 14, 15, 16, 17, 18, 19, 20, 34, 35, 36, 37, 38, 39,
        40, 41, 42, 43, 14, 15, 16, 17, 18, 19, 20, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43
    },
    { 1, 1, 2, 2, 3, 3, 4, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 14, 15, 15 },
    {
        1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21,
        22, 22, 23, 23, 24, 24
    },
    { 8, 8, 9, 9, 10, 10, 11, 11 },
    {
        1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 11, 12, 12, 13, 13, 14, 14, 15, 15, 16, 16, 17, 17, 18,
        18, 19, 19, 20, 20
    },
    { 0 },
    { 0 },
    { 0 }
};

/* El giro de las hachas, que es su golpe 5 (Kain_AnimaHachas). Una fila por direccion (Kain.anim). Aqui
 * los cuadros son los del sprite entero, contando desde 2 */
unsigned short g_hachas_cuadros[5][104] = {
    { /* DIR_ARRIBA */
        36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 392, 393, 394, 387, 388, 389, 390, 391,
        392, 393, 394, 387, 388, 389, 390, 391, 392, 393, 394, 387, 388, 389, 390, 391, 392, 393,
        394, 387, 388, 389, 390, 391, 392, 393, 394, 387, 388, 389, 390, 391, 392, 393, 394, 387,
        388, 389, 390, 391, 392, 393, 394, 387, 388, 389, 390, 391, 392, 393, 394, 387, 388, 389,
        390, 391, 392, 393, 394, 387, 388, 389, 390, 391, 392, 393, 394, 387, 388, 389, 390, 391,
        392, 393, 394, 387, 388, 389, 390, 391, 54, 55, 56, 56
    },
    { /* DIR_ARRIBA_DERECHA */
        105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 391, 392, 393, 394, 387, 388,
        389, 390, 391, 392, 393, 394, 387, 388, 389, 390, 391, 392, 393, 394, 387, 388, 389, 390,
        391, 392, 393, 394, 387, 388, 389, 390, 391, 392, 393, 394, 387, 388, 389, 390, 391, 392,
        393, 394, 387, 388, 389, 390, 391, 392, 393, 394, 387, 388, 389, 390, 391, 392, 393, 394,
        387, 388, 389, 390, 391, 392, 393, 394, 387, 388, 389, 390, 391, 392, 393, 394, 387, 388,
        389, 390, 391, 392, 393, 394, 387, 388, 389, 390, 123, 124, 125, 126
    },
    { /* DIR_DERECHA */
        172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183, 390, 391, 392, 393, 394, 387,
        388, 389, 390, 391, 392, 393, 394, 387, 388, 389, 390, 391, 392, 393, 394, 387, 388, 389,
        390, 391, 392, 393, 394, 387, 388, 389, 390, 391, 392, 393, 394, 387, 388, 389, 390, 391,
        392, 393, 394, 387, 388, 389, 390, 391, 392, 393, 394, 387, 388, 389, 390, 391, 392, 393,
        394, 387, 388, 389, 390, 391, 392, 393, 394, 387, 388, 389, 390, 391, 392, 393, 394, 387,
        388, 389, 390, 391, 392, 393, 394, 387, 388, 389, 192, 193, 194, 195
    },
    { /* DIR_ABAJO_DERECHA */
        243, 244, 245, 246, 247, 248, 249, 250, 251, 252, 253, 254, 389, 390, 391, 392, 393, 394,
        387, 388, 389, 390, 391, 392, 393, 394, 387, 388, 389, 390, 391, 392, 393, 394, 387, 388,
        389, 390, 391, 392, 393, 394, 387, 388, 389, 390, 391, 392, 393, 394, 387, 388, 389, 390,
        391, 392, 393, 394, 387, 388, 389, 390, 391, 392, 393, 394, 387, 388, 389, 390, 391, 392,
        393, 394, 387, 388, 389, 390, 391, 392, 393, 394, 387, 388, 389, 390, 391, 392, 393, 394,
        387, 388, 389, 390, 391, 392, 393, 394, 387, 388, 263, 264, 265, 266
    },
    { /* DIR_ABAJO */
        312, 313, 314, 315, 316, 317, 318, 319, 320, 321, 322, 323, 388, 389, 390, 391, 392, 393,
        394, 387, 388, 389, 390, 391, 392, 393, 394, 387, 388, 389, 390, 391, 392, 393, 394, 387,
        388, 389, 390, 391, 392, 393, 394, 387, 388, 389, 390, 391, 392, 393, 394, 387, 388, 389,
        390, 391, 392, 393, 394, 387, 388, 389, 390, 391, 392, 393, 394, 387, 388, 389, 390, 391,
        392, 393, 394, 387, 388, 389, 390, 391, 392, 393, 394, 387, 388, 389, 390, 391, 392, 393,
        394, 387, 388, 389, 390, 391, 392, 393, 394, 387, 335, 336, 337, 338
    }
};

/* No la usa nadie */
unsigned char D_80090758[2][100] = {
    {
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
    },
    { 0 }
};

/* Al agarrar a otro */
unsigned char g_kain_lista_agarra[2][72] = {
    { 0 },
    { 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 7, 7, 6, 6, 5, 5, 4, 4, 3, 3, 2, 2, 1, 1 }
};

/* Al empujar */
unsigned char g_kain_lista_empuja[2][24] = {
    { 0 },
    { 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12 }
};

/* Al morir */
unsigned char g_kain_lista_muere[2][48] = {
    { 0 },
    {
        1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13, 14,
        14, 15, 15, 16, 16, 17, 17, 18, 18, 19, 19, 20, 20, 21, 21, 22, 22, 23, 23, 24, 24
    }
};

/* Cuantos cuadros tiene cada animacion en el sprite, por accion (ACCION_) y numero de animacion. Sirve
 * para saber donde empieza cada una (Kain_CalculaCuadros) */
unsigned char g_kain_anim_cuadros[10][100] = {
    { /* ACCION_ANDA */
        10, 0, 0, 21
    },
    { /* ACCION_GOLPEA */
        0, 8, 12, 39, 36, 0, 0, 0, 0, 42, 42, 0, 0, 0, 0, 0, 55, 28, 45, 45, 0, 0, 53, 15, 24, 20,
        20, 24, 20, 20
    },
    { /* ACCION_HECHIZO */
        0, 8, 12, 39, 36, 0, 0, 0, 0, 42, 42, 0, 0, 0, 0, 0, 55, 28, 45, 45, 0, 0, 53, 15, 24, 20,
        20, 24, 20, 20
    },
    { /* ACCION_EMPUJA */
        0, 12
    },
    { /* ACCION_QUIETO */
        0, 1
    },
    { /* ACCION_EMPUJADO */
        0, 1
    },
    { /* ACCION_AGARRA */
        0, 8
    },
    { /* 7 */
        0, 8
    },
    { /* ACCION_MUERE */
        0, 24
    },
    { /* 9 */
        0
    }
};

/* Cuantos pasos dura cada una */
unsigned char g_kain_anim_pasos[10][100] = {
    { /* ACCION_ANDA */
        16, 0, 0, 20
    },
    { /* ACCION_GOLPEA */
        0, 24, 13, 30, 47, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 32, 32, 0, 0, 0, 0, 0, 0, 0, 0, 32, 32,
        0, 0, 40
    },
    { /* ACCION_HECHIZO */
        0, 24, 13, 30, 47, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 32, 32, 0, 0, 0, 0, 0, 0, 0, 0, 32, 32,
        0, 0, 40
    },
    { /* ACCION_EMPUJA */
        0, 24
    },
    { /* ACCION_QUIETO */
        1, 1
    },
    { /* ACCION_EMPUJADO */
        1, 1
    },
    { /* ACCION_AGARRA */
        0, 28
    },
    { /* 7 */
        0, 33
    },
    { /* ACCION_MUERE */
        0, 48
    },
    { /* 9 */
        0
    }
};

/* Pasos de cada golpe de la serie, por FORMA_. En la del lobo, el segundo es el salto */
unsigned char g_golpes_pasos[11][5] = {
    { 21, 26, 20, 26, 0 }, /* ESPADA */
    { 22, 19, 19, 37, 0 }, /* MAZA */
    { 30, 24, 15, 68, 105 }, /* HACHA */
    { 21, 26, 20, 26, 0 }, /* ESPADA_FUEGO */
    { 32, 32, 0, 0, 0 }, /* ESPADA_ALMAS */
    { 21, 32, 34, 22, 0 }, /* LOBO */
    { 23, 32, 34, 22, 0 }, /* NIEBLA */
    { 23, 32, 34, 22, 0 }, /* MURCIELAGO */
    { 23, 32, 34, 22, 0 }, /* DISFRAZ */
    { 30, 32, 34, 22, 0 }, /* PROLOGO */
    { 0, 0, 0, 0, 0 } /* POSEIDO */
};

/* Por Kain.tipo_hechizo: CONJURO_LANZA y CONJURO_PROPIO */
unsigned char g_conjuro_pasos[2] = { 12, 33 }; /* pasos de la animacion de lanzar un hechizo, por Kain->tipo_hechizo
                                                * (Kain_Anima) */

/* Primer cuadro de cada direccion */
long g_conjuro_primero[2][5] = {
    { 0, 12, 24, 36, 48 }, /* CONJURO_LANZA */
    { 0 } /* CONJURO_PROPIO */
};

/* Lo que ocupa una fila de cada lista, por ACCION_ */
unsigned char g_kain_listas_bytes[9] = { 32, 80, 80, 24, 2, 2, 72, 80, 48 }; /* como g_listas_bytes, de las listas de
                                                                              * Kain (Kain_CalculaCuadros) */

/* Kain_CalculaCuadros lee una mas, que es ya de g_golpes_cuadros; no se nota, porque nadie la usa */
unsigned char *g_kain_listas[9] = {
    g_kain_lista_anda[0],
    g_kain_lista_golpes[0],
    g_kain_lista_golpes[0],
    g_kain_lista_empuja[0],
    g_kain_lista_quieto[0],
    g_kain_lista_empujado[0],
    g_kain_lista_agarra[0],
    g_kain_lista_golpes[0],
    g_kain_lista_muere[0]
};

/* La lista de cada golpe, por FORMA_ */
unsigned char *g_golpes_cuadros[11][5] = {
    { /* ESPADA */
        g_kain_lista_golpes[5], g_kain_lista_golpes[6], g_kain_lista_golpes[7],
        g_kain_lista_golpes[6], 0
    },
    { /* MAZA */
        g_kain_lista_golpes[10], g_kain_lista_golpes[12], g_kain_lista_golpes[0],
        g_kain_lista_golpes[0], 0
    },
    { /* HACHA */
        g_kain_lista_golpes[17], g_kain_lista_golpes[18], g_kain_lista_golpes[21],
        g_kain_lista_golpes[22], 0
    },
    { /* ESPADA_FUEGO */
        g_kain_lista_golpes[5], g_kain_lista_golpes[6], g_kain_lista_golpes[7],
        g_kain_lista_golpes[6], 0
    },
    { /* ESPADA_ALMAS */
        g_kain_lista_golpes[14], g_kain_lista_golpes[15], g_kain_lista_golpes[0],
        g_kain_lista_golpes[0], 0
    },
    { /* LOBO */
        g_kain_lista_golpes[23], g_kain_lista_golpes[24], g_kain_lista_golpes[25],
        g_kain_lista_golpes[0], 0
    },
    { /* NIEBLA */
        g_kain_lista_golpes[23], g_kain_lista_golpes[24], g_kain_lista_golpes[25],
        g_kain_lista_golpes[0], 0
    },
    { /* MURCIELAGO */
        g_kain_lista_golpes[23], g_kain_lista_golpes[24], g_kain_lista_golpes[25],
        g_kain_lista_golpes[0], 0
    },
    { /* DISFRAZ */
        g_kain_lista_golpes[23], g_kain_lista_golpes[24], g_kain_lista_golpes[25],
        g_kain_lista_golpes[0], 0
    },
    { /* PROLOGO */
        g_kain_lista_golpes[26], g_kain_lista_golpes[24], g_kain_lista_golpes[25],
        g_kain_lista_golpes[0], 0
    },
    { /* POSEIDO */
        0, 0, 0, 0, 0
    }
};

unsigned char *g_conjuro_cuadros[2] = { g_kain_lista_golpes[2], g_kain_lista_golpes[8] }; /* cuadros de la animacion de lanzar un
                                                                                           * hechizo, uno por paso, por
                                                                                           * Kain->tipo_hechizo */

/* Que animacion hace cada forma en cada accion: una fila por FORMA_ y una columna por ACCION_ */
unsigned char g_formas_animaciones[11][10] = {
    { 0, 4, 0, 1, 1, 1, 1, 0, 0, 0 }, /* ESPADA */
    { 0, 9, 0, 1, 1, 1, 1, 0, 0, 0 }, /* MAZA */
    { 0, 19, 0, 1, 1, 1, 1, 20, 0, 0 }, /* HACHA */
    { 0, 4, 0, 1, 1, 1, 1, 0, 0, 0 }, /* ESPADA_FUEGO */
    { 0, 16, 0, 1, 1, 1, 1, 0, 0, 0 }, /* ESPADA_ALMAS */
    { 3, 23, 24, 0, 1, 1, 0, 0, 0, 0 }, /* LOBO */
    { 0, 0, 0, 0, 1, 0, 0, 0, 0, 0 }, /* NIEBLA */
    { 0, 0, 0, 0, 1, 1, 0, 0, 0, 0 }, /* MURCIELAGO */
    { 0, 0, 0, 0, 1, 1, 0, 0, 0, 0 }, /* DISFRAZ */
    { 0, 26, 0, 0, 1, 1, 0, 0, 1, 0 }, /* PROLOGO */
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } /* POSEIDO */
};

/* El cambio de forma: el numero es el de la forma menos 4, y el 0 no se usa. Al volver a la normal, las
 * mismas al reves (Kain_AnimaCambio) */
unsigned char g_cambio_cuadros[5][40] = {
    { 0 },
    { /* lobo */
        1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13, 14,
        14, 15, 15, 16, 16, 17, 17, 18, 18, 19, 19, 20, 20
    },
    { /* niebla */
        1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13
    },
    { 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 6, 6, 6, 6 }, /* murcielago */
    { /* disfraz */
        1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25,
        26, 27, 28, 29, 30
    }
};

unsigned char g_cambio_pasos[5] = { 0, 40, 24, 24, 29 }; /* pasos de cada cambio de forma */
