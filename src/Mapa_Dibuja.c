#include "funciones.h"

/* 0x80017760: prepara el bufer de dibujo que no esta activo: vacia sus tablas
 * de ordenacion y llama a Mapa_DibujaBajas y Mapa_DibujaAltas con ellas. */
void Mapa_Dibuja(void)
{
    BuferDibujo *b;
    int i;

    b = &g_buferes[0];
    if (g_bufer != &g_buferes[0]) {
        b = &g_buferes[1];
    }
    ClearOTagR(b->ot0, 0x204);
    ClearOTagR(b->ot1, 0x204);
    ClearOTagR(b->ot2, 0x204);
    for (i = 0; i < 30; i++) {
        ClearOTag(&b->ot_uno[i], 1);
    }
    Mapa_DibujaBajas(&b->mapa, b->ot0, b->ot1, b->ot2);
    Mapa_DibujaAltas(&b->mapa, b);
}
