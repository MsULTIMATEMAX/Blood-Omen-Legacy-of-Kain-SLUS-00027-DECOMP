#include "funciones.h"

/* 0x80036C10: recorre la tabla de objetos g_mapa.objetos hasta el primero con
 * bit == 0xFFFF; a los que tienen efecto les llama Objeto_Desaparece y los marca
 * libres (sistema = 0xFF). Despues pone a 1 los cuatro bytes de g_sistemas_libres. */
void Particula_QuitaTodas(void)
{
    Objeto *o;
    int i;

    for (i = 0, o = g_mapa.objetos; i < 32; i++, o++) {
        if (o->bit == 0xFFFF) {
            break;
        }
        if (o->efecto != CUERPO_ENTERO) {
            Objeto_Desaparece(o, o->efecto);
            o->sistema = -1;
        }
    }
    for (i = 0; i < 4; i++) {
        g_sistemas_libres[i] = 1;
    }
}
