/* 0x8008A3D0-0x8008A55B: los avisos con opciones, que son solo datos. Un valor o una fila por
 * AVISO_, y una columna por opcion. No se sabe en que archivo del original estaban. */
#define SOLO_DATOS
#include "funciones.h"

unsigned char g_aviso_opciones[14] = {
    2, /* AVISO_SIN_TARJETA */
    2, /* AVISO_SIN_FORMATO */
    2, /* AVISO_FORMATO */
    3, /* AVISO_RANURA */
    3, /* AVISO_LLENA */
    2, /* 5 */
    2, /* AVISO_GUARDAR */
    2, /* AVISO_FALLO */
    2, /* AVISO_SIN_PARTIDAS */
    2, /* AVISO_ALTAR */
    2, /* AVISO_TELEPORT */
    2, /* AVISO_REEMPLAZAR */
    1, /* AVISO_FORMA */
    1  /* AVISO_PARTIDA_DANADA */
};

unsigned char g_aviso_ancho[14] = {
    200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 0, 200
};

unsigned char g_aviso_alto[14] = {
    180, 140, 140, 140, 180, 180, 150, 180, 180, 140, 140, 140, 0, 140
};

unsigned short g_aviso_opcion_u[14][3] = {
    { 0, 0, 0 }, /* AVISO_SIN_TARJETA */
    { 0, 45, 0 }, /* AVISO_SIN_FORMATO */
    { 0, 45, 0 }, /* AVISO_FORMATO */
    { 0, 0, 0 }, /* AVISO_RANURA */
    { 0, 0, 0 }, /* AVISO_LLENA */
    { 0, 45, 0 }, /* 5 */
    { 0, 0, 0 }, /* AVISO_GUARDAR */
    { 0, 0, 0 }, /* AVISO_FALLO */
    { 0, 0, 0 }, /* AVISO_SIN_PARTIDAS */
    { 0, 45, 0 }, /* AVISO_ALTAR */
    { 0, 45, 0 }, /* AVISO_TELEPORT */
    { 0, 45, 0 }, /* AVISO_REEMPLAZAR */
    { 0, 0, 0 }, /* AVISO_FORMA */
    { 0, 0, 0 } /* AVISO_PARTIDA_DANADA */
};

unsigned short g_aviso_opcion_v[14][3] = {
    { 180, 205, 0 }, /* AVISO_SIN_TARJETA */
    { 140, 140, 0 }, /* AVISO_SIN_FORMATO */
    { 140, 140, 0 }, /* AVISO_FORMATO */
    { 140, 163, 186 }, /* AVISO_RANURA */
    { 180, 205, 230 }, /* AVISO_LLENA */
    { 180, 180, 0 }, /* 5 */
    { 151, 174, 0 }, /* AVISO_GUARDAR */
    { 180, 205, 0 }, /* AVISO_FALLO */
    { 180, 205, 0 }, /* AVISO_SIN_PARTIDAS */
    { 140, 140, 0 }, /* AVISO_ALTAR */
    { 140, 140, 0 }, /* AVISO_TELEPORT */
    { 140, 140, 0 }, /* AVISO_REEMPLAZAR */
    { 0, 0, 0 }, /* AVISO_FORMA */
    { 140, 0, 0 } /* AVISO_PARTIDA_DANADA */
};

unsigned char g_aviso_opcion_x[14][3] = {
    { 44, 56, 0 }, /* AVISO_SIN_TARJETA */
    { 22, 133, 0 }, /* AVISO_SIN_FORMATO */
    { 22, 133, 0 }, /* AVISO_FORMATO */
    { 23, 101, 56 }, /* AVISO_RANURA */
    { 40, 44, 56 }, /* AVISO_LLENA */
    { 22, 133, 0 }, /* 5 */
    { 106, 51, 0 }, /* AVISO_GUARDAR */
    { 44, 56, 0 }, /* AVISO_FALLO */
    { 44, 56, 0 }, /* AVISO_SIN_PARTIDAS */
    { 22, 133, 0 }, /* AVISO_ALTAR */
    { 22, 133, 0 }, /* AVISO_TELEPORT */
    { 22, 133, 0 }, /* AVISO_REEMPLAZAR */
    { 0, 0, 0 }, /* AVISO_FORMA */
    { 72, 0, 0 } /* AVISO_PARTIDA_DANADA */
};

unsigned char g_aviso_opcion_y[14][3] = {
    { 120, 145, 0 }, /* AVISO_SIN_TARJETA */
    { 104, 104, 0 }, /* AVISO_SIN_FORMATO */
    { 104, 104, 0 }, /* AVISO_FORMATO */
    { 79, 79, 105 }, /* AVISO_RANURA */
    { 95, 120, 145 }, /* AVISO_LLENA */
    { 144, 144, 0 }, /* 5 */
    { 75, 75, 0 }, /* AVISO_GUARDAR */
    { 120, 145, 0 }, /* AVISO_FALLO */
    { 120, 145, 0 }, /* AVISO_SIN_PARTIDAS */
    { 104, 104, 0 }, /* AVISO_ALTAR */
    { 104, 104, 0 }, /* AVISO_TELEPORT */
    { 104, 104, 0 }, /* AVISO_REEMPLAZAR */
    { 0, 0, 0 }, /* AVISO_FORMA */
    { 104, 0, 0 } /* AVISO_PARTIDA_DANADA */
};

unsigned char g_aviso_x[14] = {
    60, 60, 60, 60, 60, 60, 20, 60, 60, 20, 20, 60, 0, 60
};

unsigned char g_aviso_y[14] = {
    30, 50, 50, 50, 30, 30, 30, 30, 30, 50, 50, 50, 0, 50
};

unsigned char g_aviso_respuesta[14][3] = {
    { RESPUESTA_REPETIR, RESPUESTA_CANCELAR, 0 }, /* AVISO_SIN_TARJETA */
    { RESPUESTA_SI, RESPUESTA_NO, 0 }, /* AVISO_SIN_FORMATO */
    { RESPUESTA_SI, RESPUESTA_NO, 0 }, /* AVISO_FORMATO */
    { RESPUESTA_RANURA1, RESPUESTA_RANURA2, RESPUESTA_CANCELAR }, /* AVISO_RANURA */
    { RESPUESTA_BORRAR, RESPUESTA_REPETIR, RESPUESTA_CANCELAR }, /* AVISO_LLENA */
    { RESPUESTA_SI, RESPUESTA_NO, 0 }, /* 5 */
    { RESPUESTA_NO, RESPUESTA_SI, 0 }, /* AVISO_GUARDAR */
    { RESPUESTA_REPETIR, RESPUESTA_CANCELAR, 0 }, /* AVISO_FALLO */
    { RESPUESTA_REPETIR, RESPUESTA_CANCELAR, 0 }, /* AVISO_SIN_PARTIDAS */
    { RESPUESTA_SI, RESPUESTA_NO, 0 }, /* AVISO_ALTAR */
    { RESPUESTA_SI, RESPUESTA_NO, 0 }, /* AVISO_TELEPORT */
    { RESPUESTA_SI, RESPUESTA_NO, 0 }, /* AVISO_REEMPLAZAR */
    { RESPUESTA_CANCELAR, 0, 0 }, /* AVISO_FORMA */
    { 7, 0, 0 } /* AVISO_PARTIDA_DANADA */
};

signed char g_aviso_primera[14] = {
    0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 1, 1, 0, 0
};
