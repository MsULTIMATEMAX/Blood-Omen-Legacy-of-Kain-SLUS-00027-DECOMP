/* 0x80089780-0x80089EFF: los dibujos de los hechizos y de los proyectiles, que son solo datos. No
 * se sabe en que archivo del original estaban. */
#define SOLO_DATOS
#include "funciones.h"

/* Una fila por PROYECTIL_ de Kain y una columna por DIR_ */
unsigned char g_lanza_primero[10][5] = {
    { 0, 7, 14, 21, 28 }, /* PROYECTIL_STUN */
    { 0, 5, 10, 15, 20 }, /* PROYECTIL_SPWRACK */
    { 0, 8, 16, 24, 32 }, /* PROYECTIL_BLDGOUT */
    { 0, 5, 10, 15, 20 }, /* PROYECTIL_SPDEATH */
    { 0, 8, 16, 24, 32 }, /* PROYECTIL_ENERBOLT */
    { 0, 4, 8, 12, 16 }, /* PROYECTIL_SLOWCHAR */
    { 0, 8, 16, 24, 32 }, /* PROYECTIL_CONTROL */
    { 0, 2, 4, 6, 8 }, /* PROYECTIL_FLAY */
    { 0, 5, 10, 15, 20 }, /* PROYECTIL_IMPLODE */
    { 0, 5, 10, 15, 20 } /* PROYECTIL_PUTRESCE */
};

/* Cuadros contando desde 1; con 0 no se ve nada. Lo que falta de cada fila son ceros */
unsigned char g_propio_cuadros[10][50] = {
    { /* PROPIO_HATE */
        0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 13, 13, 14, 14, 14, 15,
        15, 15, 16, 16, 16, 17, 17, 17, 17, 17, 17, 18, 19, 20, 20, 21, 22, 23, 24
    },
    { /* PROPIO_LITENING */
        0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19,
        20, 21, 22
    },
    { /* PROPIO_RESTORE */
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        17, 18, 19, 20, 21
    },
    { /* PROPIO_BLSHOWER */
        0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 6, 7, 7, 7, 8, 8, 8, 9, 9, 10, 10, 11, 12, 12, 12, 12, 13,
        13, 13, 14, 14, 15, 16
    },
    { 0 }, /* PROPIO_REPEL */
    { /* PROPIO_DEATHMIX */
        0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 6, 7, 7, 7, 8, 8, 8, 9, 9, 10, 10, 11, 12, 12, 12, 12, 13,
        13, 13, 14, 14, 15, 16, 16, 17, 17, 18, 18, 19, 19, 20, 20, 21, 21, 22, 22, 23, 23, 24, 24
    },
    { /* PROPIO_LIGHT */
        0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 5, 6, 6, 6, 7, 7, 7, 8, 8, 9, 9, 10, 11, 11, 11, 11, 12, 12,
        12, 12, 13, 14
    },
    { /* PROPIO_TELEPORT */
        0, 1, 2, 3, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13, 14, 14, 15,
        15, 16, 16, 17, 17, 18, 18, 19, 19
    },
    { /* PROPIO_STOPTIME */
        0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 6, 7, 7, 7, 8, 8, 8, 9, 9, 10, 10, 11, 12, 12, 12, 12, 13,
        13, 13, 14, 14, 15, 16, 17, 17
    },
    { /* PROPIO_ENERBANK */
        0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 5, 6, 6, 6, 7, 7, 7, 8, 8, 9, 9, 10, 11, 11, 11, 11, 12, 12,
        12, 12, 13, 14, 15
    }
};

unsigned char g_propio_ultimo[10] = {
    45, /* PROPIO_HATE */
    29, /* PROPIO_LITENING */
    30, /* PROPIO_RESTORE */
    33, /* PROPIO_BLSHOWER */
    19, /* PROPIO_REPEL */
    50, /* PROPIO_DEATHMIX */
    30, /* PROPIO_LIGHT */
    33, /* PROPIO_TELEPORT */
    33, /* PROPIO_STOPTIME */
    31  /* PROPIO_ENERBANK */
};

/* Por Efecto.tipo, desde PROYECTIL_AZIMUTH. Los de Kain no lo necesitan: tienen tres cuadros
 * seguidos cada uno (Efecto_Anima) */
unsigned short g_vuelo_primero[28] = {
    276, /* 0xA */
    171, /* 0xB */
    205, /* 0xC */
    337, /* 0xD */
    340, /* 0xE */
    174, /* 0xF */
    175, /* 0x10 */
    114, /* 0x11 */
    114, /* 0x12 */
    167, /* 0x13 */
    157, /* 0x14 */
    3,   /* 0x15 */
    3,   /* 0x16 */
    3,   /* 0x17 */
    17,  /* 0x18 */
    14,  /* 0x19 */
    126, /* 0x1A */
    242, /* 0x1B */
    4,   /* 0x1C */
    4,   /* 0x1D */
    4,   /* 0x1E */
    25,  /* 0x1F */
    177, /* 0x20 */
    189, /* 0x21 */
    124, /* 0x22 */
    165, /* 0x23 */
    176, /* 0x24 */
    167  /* 0x25 */
};

long g_botones_elegidos[4] = {
    PADRleft,  /* BOTON_ATAQUE */
    PADRdown,  /* BOTON_HECHIZO */
    PADRright, /* BOTON_ACCION */
    PADRup     /* BOTON_FORMAS */
};

long g_botones_dibujo[4] = {
    0, 1, 2, 3
};

unsigned char g_lanza_pasos[10] = {
    8,  /* PROYECTIL_STUN */
    8,  /* PROYECTIL_SPWRACK */
    9,  /* PROYECTIL_BLDGOUT */
    8,  /* PROYECTIL_SPDEATH */
    9,  /* PROYECTIL_ENERBOLT */
    11, /* PROYECTIL_SLOWCHAR */
    9,  /* PROYECTIL_CONTROL */
    9,  /* PROYECTIL_FLAY */
    8,  /* PROYECTIL_IMPLODE */
    8   /* PROYECTIL_PUTRESCE */
};

/* Cuadros contando desde 1; lo que falta de cada fila son ceros */
unsigned char g_lanza_cuadros[10][27] = {
    { 0, 1, 2, 3, 4, 5, 6, 7 }, /* PROYECTIL_STUN */
    { 0, 0, 0, 1, 2, 3, 4, 5 }, /* PROYECTIL_SPWRACK */
    { 0, 1, 2, 3, 4, 5, 6, 7, 8 }, /* PROYECTIL_BLDGOUT */
    { 0, 0, 0, 1, 2, 3, 4, 5 }, /* PROYECTIL_SPDEATH */
    { 0, 1, 2, 3, 4, 5, 6, 7, 8 }, /* PROYECTIL_ENERBOLT */
    { 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4 }, /* PROYECTIL_SLOWCHAR */
    { 0, 1, 2, 3, 4, 5, 6, 7, 8 }, /* PROYECTIL_CONTROL */
    { 0, 0, 0, 0, 0, 0, 0, 1, 2 }, /* PROYECTIL_FLAY */
    { 0, 0, 0, 1, 2, 3, 4, 5 }, /* PROYECTIL_IMPLODE */
    { 0, 0, 0, 1, 2, 3, 4, 5 } /* PROYECTIL_PUTRESCE */
};

/* Una fila por Efecto.tipo y una columna por DIR_, con x e y. La x negativa es hacia el lado al que
 * se mira y la y positiva, hacia arriba. El 0x22 tiene su propia tabla */
short g_proyectil_desde[38][5][2] = {
    { { 8, 75 }, { -35, 66 }, { -59, 37 }, { -48, 2 }, { -8, -17 } }, /* PROYECTIL_STUN */
    { { 8, 81 }, { -40, 66 }, { -62, 36 }, { -54, -6 }, { -8, -27 } }, /* PROYECTIL_SPWRACK */
    { { 5, 74 }, { -37, 63 }, { -63, 33 }, { -49, -2 }, { -8, -20 } }, /* PROYECTIL_BLDGOUT */
    { { 8, 81 }, { -40, 66 }, { -62, 36 }, { -54, -6 }, { -8, -27 } }, /* PROYECTIL_SPDEATH */
    { { 3, 82 }, { -43, 69 }, { -69, 32 }, { -52, -5 }, { -9, -27 } }, /* PROYECTIL_ENERBOLT */
    { { 5, 77 }, { -43, 68 }, { -65, 33 }, { -54, -8 }, { -8, -23 } }, /* PROYECTIL_SLOWCHAR */
    { { 5, 74 }, { -37, 63 }, { -63, 33 }, { -49, -2 }, { -8, -20 } }, /* PROYECTIL_CONTROL */
    { { 6, 74 }, { -37, 64 }, { -56, 36 }, { -49, 4 }, { -10, -15 } }, /* PROYECTIL_FLAY */
    { { 8, 81 }, { -40, 66 }, { -62, 36 }, { -54, -6 }, { -8, -27 } }, /* PROYECTIL_IMPLODE */
    { { 7, 65 }, { -28, 54 }, { -49, 36 }, { -40, 9 }, { -8, -8 } }, /* PROYECTIL_PUTRESCE */
    { { 2, 89 }, { -59, 64 }, { -72, 30 }, { -47, -17 }, { -4, -31 } }, /* 0xA */
    { { -7, 52 }, { -34, 39 }, { -48, 13 }, { -29, -11 }, { 4, -25 } }, /* 0xB */
    { { 3, 67 }, { -40, 52 }, { -65, 15 }, { -50, -26 }, { -3, -46 } }, /* 0xC */
    { { 7, 29 }, { -24, 26 }, { -40, 5 }, { -33, -17 }, { -7, -29 } }, /* 0xD */
    { { 7, 29 }, { -24, 26 }, { -40, 5 }, { -33, -17 }, { -7, -29 } }, /* 0xE */
    { { -6, 46 }, { -39, 37 }, { -49, 13 }, { -37, -17 }, { 3, -27 } }, /* 0xF */
    { { -4, 66 }, { -45, 53 }, { -65, 9 }, { -33, -17 }, { 7, -9 } }, /* 0x10 */
    { { 34, 33 }, { 21, 49 }, { 2, 57 }, { -24, 49 }, { -34, 34 } }, /* 0x11 */
    { { -36, 34 }, { -23, 21 }, { -3, 18 }, { 12, 27 }, { 33, 34 } }, /* 0x12 */
    { { 2, 71 }, { -53, 55 }, { -76, 15 }, { -51, -24 }, { -4, -45 } }, /* 0x13 */
    { { -3, 58 }, { -32, 50 }, { -44, 30 }, { -32, 7 }, { 2, -4 } }, /* 0x14 */
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 3, -9 } }, /* 0x15 */
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { -24, 33 } }, /* 0x16 */
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 24, 32 } }, /* 0x17 */
    { { -27, 29 }, { 32, 31 }, { -4, -8 }, { 2, 55 }, { 0, 0 } }, /* 0x18 */
    { { 5, 38 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, /* 0x19 */
    { { -2, 65 }, { -39, 52 }, { -67, 23 }, { -35, -9 }, { 4, -16 } }, /* 0x1A */
    { { -3, 47 }, { -34, 38 }, { -49, 16 }, { -35, -14 }, { 1, -13 } }, /* 0x1B */
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { -19, -6 } }, /* 0x1C */
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 20, -6 } }, /* 0x1D */
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } }, /* 0x1E */
    { { -5, 85 }, { -25, 76 }, { -32, 52 }, { -43, 33 }, { 5, 24 } }, /* 0x1F */
    { { 1, 60 }, { -40, 50 }, { -53, 27 }, { -42, 2 }, { -2, -16 } }, /* 0x20 */
    { { 0, 69 }, { -42, 53 }, { -55, 20 }, { -30, -7 }, { 10, -28 } }, /* 0x21 */
    { { -2, 53 }, { -28, 44 }, { -50, 17 }, { -40, -11 }, { -2, -37 } }, /* 0x22 */
    { { -4, 66 }, { -45, 53 }, { -65, 9 }, { -33, -17 }, { 7, -9 } }, /* 0x23 */
    { { -4, 66 }, { -45, 53 }, { -65, 9 }, { -33, -17 }, { 7, -9 } }, /* 0x24 */
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } } /* 0x25 */
};

/* Una fila por Efecto.dir_anim y una columna por direccion en la que sale */
short g_proyectil22_desde[5][8][2] = {
    { /* 0 */
        { 0, 34 }, { -9, 29 }, { -18, 24 }, { -8, 17 }, { 2, 13 }, { 10, 18 }, { 19, 25 }, { 9, 29 }
    },
    { /* 1 */
        { -4, 32 }, { -14, 30 }, { -17, 21 }, { -17, 13 }, { 3, 13 }, { 11, 15 }, { 15, 23 }, { 11, 33 }
    },
    { /* 2 */
        { -5, 35 }, { -13, 27 }, { -21, 21 }, { -17, 11 }, { -4, 11 }, { 11, 16 }, { 14, 22 }, { 10, 29 }
    },
    { /* 3 */
        { 0, 33 }, { -16, 29 }, { -18, 14 }, { -17, 9 }, { -5, 8 }, { 12, 10 }, { 13, 23 }, { 10, 27 }
    },
    { /* 4 */
        { 0, 33 }, { -9, 28 }, { -18, 19 }, { -11, 8 }, { 0, 4 }, { 12, 8 }, { 19, 18 }, { 10, 28 }
    }
};

unsigned char g_luces_paso[64] = { 0 }; /* paso de la animacion de cada luz (Luz_Dibuja) */
