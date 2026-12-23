/* 0x8008A27C-0x8008A3CF: los destinos del vuelo en el plano, los resultados, adonde lleva cada
 * video de la historia y los trucos, que son solo datos. No se sabe en que archivo del original
 * estaban. */
#define SOLO_DATOS
#include "funciones.h"

short g_destinos_plano_x[9] = {
    36,  /* DESTINO_NUPRAPTOR */
    133, /* DESTINO_MALEK */
    208, /* DESTINO_ORACULO */
    225, /* DESTINO_EDEN */
    327, /* DESTINO_AVERNUS */
    340, /* DESTINO_WILLENDORF */
    254, /* DESTINO_VORADOR */
    96,  /* DESTINO_PILARES */
    132  /* DESTINO_NINGUNO */
};

short g_destinos_plano_y[9] = {
    146, /* DESTINO_NUPRAPTOR */
    141, /* DESTINO_MALEK */
    127, /* DESTINO_ORACULO */
    10,  /* DESTINO_EDEN */
    225, /* DESTINO_AVERNUS */
    324, /* DESTINO_WILLENDORF */
    215, /* DESTINO_VORADOR */
    307, /* DESTINO_PILARES */
    308  /* DESTINO_NINGUNO */
};

long g_resultados[7] = { 0 }; /* los siete valores de la pantalla de resultados (RESULTADO_) */

/* Tras VIDEO_ACT17 y VIDEO_ACT18 vienen los creditos, y no hay sitio al que ir
 * (Juego_HaceTransicion) */
signed char g_transicion_mapa[18] = {
    70, /* VIDEO_ACT1 */
    6,  /* VIDEO_ACT2 */
    63, /* VIDEO_ACT4 */
    23, /* VIDEO_ACT7 */
    29, /* VIDEO_ACT8 */
    5,  /* VIDEO_ACT10 */
    41, /* VIDEO_ACT11 */
    44, /* VIDEO_ACT12 */
    47, /* VIDEO_ACT13 */
    5,  /* VIDEO_ACT14 */
    5,  /* VIDEO_ACT14B */
    5,  /* VIDEO_ACT15 */
    5,  /* VIDEO_ACT15B */
    5,  /* VIDEO_ACT16 */
    -1, /* VIDEO_ACT17 */
    -1, /* VIDEO_ACT18 */
    47, /* VIDEO_TIMEA */
    50  /* VIDEO_TIMEB */
};

signed char g_transicion_seccion[18] = {
    1,  /* VIDEO_ACT1 */
    11, /* VIDEO_ACT2 */
    0,  /* VIDEO_ACT4 */
    45, /* VIDEO_ACT7 */
    22, /* VIDEO_ACT8 */
    20, /* VIDEO_ACT10 */
    12, /* VIDEO_ACT11 */
    41, /* VIDEO_ACT12 */
    48, /* VIDEO_ACT13 */
    3,  /* VIDEO_ACT14 */
    15, /* VIDEO_ACT14B */
    10, /* VIDEO_ACT15 */
    12, /* VIDEO_ACT15B */
    14, /* VIDEO_ACT16 */
    -1, /* VIDEO_ACT17 */
    -1, /* VIDEO_ACT18 */
    47, /* VIDEO_TIMEA */
    12  /* VIDEO_TIMEB */
};

signed char g_transicion_x[18] = {
    23, /* VIDEO_ACT1 */
    54, /* VIDEO_ACT2 */
    36, /* VIDEO_ACT4 */
    34, /* VIDEO_ACT7 */
    55, /* VIDEO_ACT8 */
    28, /* VIDEO_ACT10 */
    31, /* VIDEO_ACT11 */
    26, /* VIDEO_ACT12 */
    -1, /* VIDEO_ACT13 */
    28, /* VIDEO_ACT14 */
    -1, /* VIDEO_ACT14B */
    36, /* VIDEO_ACT15 */
    36, /* VIDEO_ACT15B */
    36, /* VIDEO_ACT16 */
    -1, /* VIDEO_ACT17 */
    -1, /* VIDEO_ACT18 */
    25, /* VIDEO_TIMEA */
    39  /* VIDEO_TIMEB */
};

signed char g_transicion_y[18] = {
    31, /* VIDEO_ACT1 */
    71, /* VIDEO_ACT2 */
    41, /* VIDEO_ACT4 */
    34, /* VIDEO_ACT7 */
    33, /* VIDEO_ACT8 */
    46, /* VIDEO_ACT10 */
    22, /* VIDEO_ACT11 */
    76, /* VIDEO_ACT12 */
    -1, /* VIDEO_ACT13 */
    53, /* VIDEO_ACT14 */
    -1, /* VIDEO_ACT14B */
    50, /* VIDEO_ACT15 */
    42, /* VIDEO_ACT15B */
    40, /* VIDEO_ACT16 */
    -1, /* VIDEO_ACT17 */
    -1, /* VIDEO_ACT18 */
    41, /* VIDEO_TIMEA */
    33  /* VIDEO_TIMEB */
};

/* Una fila por TRUCO_. Los ceros son el momento de soltar el boton (Mando_Lee) */
long g_trucos_botones[3][16] = {
    { /* TRUCO_VIDEOS */
        PADLleft, 0, PADLright, 0, PADRleft, 0, PADRright, 0, PADLup, 0, PADLdown, 0, PADLright,
        0, PADLleft, -1
    },
    { /* TRUCO_VIDA */
        PADLup, 0, PADLright, 0, PADRleft, 0, PADRright, 0, PADLup, 0, PADLdown, 0, PADLright, 0,
        PADLleft, -1
    },
    { /* TRUCO_ENERGIA */
        PADLright, 0, PADLright, 0, PADRleft, 0, PADRright, 0, PADLup, 0, PADLdown, 0, PADLright,
        0, PADLleft, -1
    }
};
