#include "funciones.h"

/* 0x8003E658: carga el sprite STATOBJS.SDP (Sprite_LeeConPaletas), llama a
 * Paleta_Sube con la fila de paleta (768, 224) y pone
 * g_sprite_rapida_objeto.clut = 0x3830. */
void Inventario_CargaRapida(int n)
{
    RECT rect;

    Sprite_LeeConPaletas("STATOBJS.SDP", &g_rapida_fichas, &g_rapida_pixeles);
    rect.x = 0x300;
    rect.y = 0xE0;
    rect.w = 0x100;
    rect.h = 1;
    Paleta_Sube(&rect);
    g_sprite_rapida_objeto.clut = 0x3830;
}
