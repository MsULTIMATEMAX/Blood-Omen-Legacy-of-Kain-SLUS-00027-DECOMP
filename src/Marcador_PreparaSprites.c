#include "funciones.h"

/* 0x80039BA0: prepara ocho primitivas con Poligono_IniciaSprt y llama a
 * Marcador_CargaImagenes(MARCADOR_TODO). */
void Marcador_PreparaSprites(void)
{
    Poligono_IniciaSprt(&g_sprite_barra, 0, 1, 0, 0, 0, 0, 0, 0);
    Poligono_IniciaSprt(&g_sprite_golpes, 0, 1, 0, 0, 0xF5, 0x14, 0, 0);
    Poligono_IniciaSprt(&g_sprite_sangre, 0, 1, 0, 0, 0, 0, 0, 0);
    Poligono_IniciaSprt(&g_sprite_salpicadura, 0, 1, 0, 0, 0, 0, 0, 0);
    Poligono_IniciaSprt(&g_sprite_tramo, 1, 1, 0, 0, 0, 0, 0, 0);
    Poligono_IniciaSprt(&g_sprite_pie_energia, 0, 1, 0x26, 0x93, 0x126, 0xBB, 0x18, 0x18);
    Poligono_IniciaSprt(&g_sprite_fondo, 0, 1, 0, 0, 0, 0, 0, 0);
    Poligono_IniciaSprt(&D_801E2260, 0, 1, 0, 0, 0, 0, 0, 0);
    Marcador_CargaImagenes(MARCADOR_TODO);
}
