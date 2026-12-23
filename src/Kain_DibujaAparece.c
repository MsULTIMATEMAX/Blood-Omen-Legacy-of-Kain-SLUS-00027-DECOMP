#include "funciones.h"

/* 0x8004AA48: mientras g_aparece no llegue a 128, lo sube y dibuja el poligono
 * de g_kain sumado (semitransparencia 1) con esa intensidad; despues lo
 * vuelve a 0. */
void Kain_DibujaAparece(void)
{
    if (g_aparece < 128) {
        g_aparece++;
        g_kain->prim.tpage = GetTPage(COLORES_4BITS, MEZCLA_SUMA, 0x340, 0);
        Poligono_DibujaGrisGT4(&g_kain->prim, g_aparece);
        g_kain->prim.tpage = GetTPage(COLORES_4BITS, MEZCLA_MITAD, 0x340, 0);
    } else {
        g_aparece = 0;
    }
}
