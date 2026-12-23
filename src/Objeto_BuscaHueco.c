#include "variables.h"

/* 0x8006B91C: busca en g_mapa.objetos el primer objeto en OBJETO_FUERA con desvanece == 0, o el
 * primer hueco libre, y guarda su numero + 1 en g_hueco_numero. Si no lo encuentra, deja g_hueco a
 * 0. */
void Objeto_BuscaHueco(void)
{
    int i;

    g_hueco = g_mapa.objetos;
    for (i = 0; i < 32; i++, g_hueco++) {
        if ((g_hueco->estado == OBJETO_FUERA && g_hueco->desvanece == 0) || g_hueco->estado == OBJETO_LIBRE) {
            g_hueco_numero = i + 1;
            return;
        }
    }
    g_hueco = 0;
}
