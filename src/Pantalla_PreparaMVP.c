#include "funciones.h"

/* 0x80075434: prepara una primitiva con Poligono_IniciaSprt. */
void Pantalla_PreparaMVP(void)
{
    Poligono_IniciaSprt(&g_sprite_mvp, 0, 1, 0, 0, 0x1A, 0x24, 0xBB, 0xA7);
}
