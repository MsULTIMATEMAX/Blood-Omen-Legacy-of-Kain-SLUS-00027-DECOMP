#include "funciones.h"

/* 0x80047408: calcula dos paginas de textura de 16 bits en (640, 0) y llama a
 * Pantalla_DibujaFondos. */
void Pantalla_PreparaFondos(void)
{
    g_buferes[0].draw.tpage = GetTPage(COLORES_16BITS, MEZCLA_MITAD, 640, 0);
    g_buferes[1].draw.tpage = GetTPage(COLORES_16BITS, MEZCLA_MITAD, 640, 0);
    Pantalla_DibujaFondos();
}
