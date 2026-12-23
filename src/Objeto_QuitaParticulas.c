#include "funciones.h"

/* 0x800264C0: busca en la tabla de objetos g_mapa.objetos (hasta el primero con
 * bit == 0xFFFF) el primero con efecto y sistema == v; le llama
 * Objeto_Desaparece y lo marca libre (sistema = -1). */
void Objeto_QuitaParticulas(int v)
{
    Objeto *o;
    int i;
    int found;

    i = 0;
    found = 0;
    for (o = g_mapa.objetos; i < 32 && o->bit != 0xFFFF && !found; i++, o++) {
        if (o->efecto != CUERPO_ENTERO && o->sistema == v) {
            Objeto_Desaparece(o, o->efecto);
            o->sistema = -1;
            found = 1;
        }
    }
}
