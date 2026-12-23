#include "variables.h"

/* 0x8003A068: hace semitransparentes los colores 250 a 255 de la paleta
 * g_paleta_tramo y la sube a la fila de CLUT (768, 225). */
void Marcador_SubePaletaTramo(void)
{
    int i;

    for (i = 250; i < 256; i++) {
        g_paleta_tramo[i] |= 0x8000;
    }
    LoadClut((unsigned long *)g_paleta_tramo, 768, 225);
}
