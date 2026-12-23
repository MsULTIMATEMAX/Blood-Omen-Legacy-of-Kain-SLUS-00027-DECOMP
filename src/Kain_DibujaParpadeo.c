#include "funciones.h"

/* 0x8004AAD8: hace parpadear el poligono de g_kain segun g_parpadeo (rapido
 * por debajo de 120, mas lento despues) y le pone la pagina de textura (0, 832). */
void Kain_DibujaParpadeo(void)
{
    if ((g_parpadeo >= 120 && (g_parpadeo & 2)) || (g_parpadeo < 120 && !(g_parpadeo & 1))) {
        Poligono_DibujaGrisGT4(&g_kain->prim, 0xFF);
    }
    g_kain->prim.tpage = GetTPage(COLORES_4BITS, MEZCLA_MITAD, 0x340, 0);
}
