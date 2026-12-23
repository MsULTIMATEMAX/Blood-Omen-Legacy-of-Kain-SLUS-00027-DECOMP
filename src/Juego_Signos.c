/* 0x80089470-0x8008947B: de que lado queda un punto a que direccion, que son solo datos. No se sabe
 * en que archivo del original estaba. */
#include "funciones.h"

/* Se entra con la suma de los LADO_ (Objeto_DaDireccion). Las que no tienen sentido, arriba y abajo a
 * la vez, dan DIR_NINGUNA */
unsigned char g_direccion_signos[11] = {
    DIR_NINGUNA,
    DIR_ARRIBA,           /* LADO_ARRIBA */
    DIR_ABAJO,            /* LADO_ABAJO */
    DIR_NINGUNA,
    DIR_DERECHA,          /* LADO_DERECHA */
    DIR_ARRIBA_DERECHA,   /* LADO_DERECHA | LADO_ARRIBA */
    DIR_ABAJO_DERECHA,    /* LADO_DERECHA | LADO_ABAJO */
    DIR_NINGUNA,
    DIR_IZQUIERDA,        /* LADO_IZQUIERDA */
    DIR_ARRIBA_IZQUIERDA, /* LADO_IZQUIERDA | LADO_ARRIBA */
    DIR_ABAJO_IZQUIERDA   /* LADO_IZQUIERDA | LADO_ABAJO */
};
