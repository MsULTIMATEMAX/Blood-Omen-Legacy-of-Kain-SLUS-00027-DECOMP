/* 0x8008957C-0x8008968F: las reglas de los hechizos y de los objetos que se usan, que son solo datos:
 * que hace cada uno, como es el proyectil de los que se lanzan y lo que cuestan. No se sabe en que
 * archivo del original estaban. */
#include "funciones.h"

/* Una lista por RAPIDA_ y un sitio por HUECO_. En la de las formas ya esta la normal, 0x15
 * (Inventario_DaForma(0)). Juego_PoneValoresIniciales las vuelve a dejar asi */
unsigned char g_rapidas[3][5] = {
    { HUECO_VACIO, HUECO_VACIO, HUECO_VACIO, HUECO_VACIO, HUECO_VACIO },
    { HUECO_VACIO, HUECO_VACIO, HUECO_VACIO, HUECO_VACIO, HUECO_VACIO },
    { 0x15, HUECO_VACIO, HUECO_VACIO, HUECO_VACIO, HUECO_VACIO }
};

/* Uno por HECHIZO_ */
unsigned char g_hechizo_propio[21] = {
    CONJURO_PROPIO, /* HATE */
    CONJURO_LANZA,  /* STUN */
    CONJURO_LANZA,  /* SPWRACK */
    CONJURO_LANZA,  /* BLDGOUT */
    CONJURO_PROPIO, /* BLSHOWER */
    CONJURO_LANZA,  /* SPDEATH */
    CONJURO_PROPIO, /* LIGHT */
    CONJURO_PROPIO, /* LITENING */
    CONJURO_PROPIO, /* REPEL */
    CONJURO_LANZA,  /* ENERBOLT */
    CONJURO_LANZA,  /* SLOWCHAR */
    CONJURO_LANZA,  /* CONTROL */
    CONJURO_PROPIO, /* TELEPORT */
    CONJURO_LANZA,  /* FLAY */
    CONJURO_PROPIO, /* DEATHMIX */
    CONJURO_LANZA,  /* IMPLODE */
    CONJURO_LANZA,  /* PUTRESCE */
    CONJURO_PROPIO, /* ENERBANK */
    CONJURO_PROPIO, /* RESTORE */
    CONJURO_PROPIO, /* ANTITOXN */
    CONJURO_PROPIO  /* STOPTIME */
};

/* Una fila por PROYECTIL_. La ultima la rellena Kain_EntraEnObjeto con el ataque del que posee */
Hechizo g_hechizo_datos[11] = {
    /* velocidad, acel_x, acel_y, duracion, dano, persigue, busca, banderas */
    { 2000, 100, 100, 700, 0, 1, 15, 0 },  /* STUN */
    { 2080, 0, 0, 30, 0, 0, 0, 0 },        /* SPWRACK */
    { 1080, 0, 0, 1000, 10, 1, 0, 0 },     /* BLDGOUT */
    { 1500, 50, 50, 700, 1500, 0, 15, 0 }, /* SPDEATH */
    { 1080, 0, 0, 800, 5, 0, 0, 0 },       /* ENERBOLT */
    { 500, 10, 10, 500, 0, 1, 15, 0 },     /* SLOWCHAR */
    { 1080, 0, 0, 60, 0, 0, 0, 0 },        /* CONTROL */
    { 350, 25, 25, 2000, 10, 1, 15, 0 },   /* FLAY */
    { 1080, 0, 0, 600, 30, 0, 0, 0 },      /* IMPLODE */
    { 500, 50, 50, 600, 50, 1, 15, 0 },    /* PUTRESCE */
    { 0, 0, 0, 0, 0, 0, 0, 0 }             /* el del poseido */
};

/* Uno por HECHIZO_. Los objetos no gastan energia, sino cargas (g_hechizo_cargas) */
unsigned char g_hechizo_coste[21] = {
    80, /* HATE */
    20, /* STUN */
    60, /* SPWRACK */
    30, /* BLDGOUT */
    50, /* BLSHOWER */
    40, /* SPDEATH */
    10, /* LIGHT */
    70, /* LITENING */
    50, /* REPEL */
    5,  /* ENERBOLT */
    30, /* SLOWCHAR */
    50, /* CONTROL */
    0,  /* TELEPORT */
    0, 0, 0, 0, 0, 0, 0, 0 /* de FLAY a STOPTIME */
};

/* Al empezar, ninguna. Juego_PoneValoresIniciales las vuelve a poner a 0 */
unsigned char g_hechizo_cargas[35] = { 0 }; /* cargas que quedan de cada objeto que se usa */
