#include "funciones.h"

/* 0x8001E144: dibuja g_inv_modos y encima un sprite de 52 x 123 tomado de la
 * columna g_inventario_icono (u = 54 * n) de la textura, en la x de la tabla local
 * (0x85, 0xC3, 0x101; en .rodata) menos 1 e y = 8. */
void Inventario_DibujaElegido(void)
{
    long x[3] = { 0x85, 0xC3, 0x101 };
    SPRT s;

    Poligono_IniciaSprt(&s, 0, 1, g_inventario_icono * 54, 0, x[g_inventario_icono] - 1, 8, 0x34, 0x7B);
    DrawPrim(&g_inv_modos[0]);
    DrawPrim(&s);
}
