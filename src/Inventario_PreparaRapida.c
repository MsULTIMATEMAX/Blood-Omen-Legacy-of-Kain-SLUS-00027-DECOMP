#include "funciones.h"

/* 0x8003E590: prepara tres primitivas con Poligono_IniciaSprt y pone
 * g_sprite_rapida_letras.clut a 0x37F0.
 *  */
void Inventario_PreparaRapida(void)
{
    Poligono_IniciaSprt(&g_sprite_rapida_cifras, 0, 1, 0, 0, 0x10A, 0xB0, 0x1E, 0x1E);
    Poligono_IniciaSprt(&g_sprite_rapida_letras, 0, 1, 0, 0, 0x38, 0x1F, 0x80, 0x99);
    Poligono_IniciaSprt(&g_sprite_rapida_objeto, 0, 1, 0, 0, 0, 0, 0x24, 0x24);
    g_sprite_rapida_letras.clut = 0x37F0;
}
