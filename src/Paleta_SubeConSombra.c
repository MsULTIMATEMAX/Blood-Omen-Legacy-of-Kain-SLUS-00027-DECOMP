#include "variables.h"

/* 0x8004B670: convierte la paleta del sprite cargado (g_paleta_rgb) a 15 bits y la sube a rect. El
 * negro (salvo el color 0) pasa a 0x421 para que no sea transparente. Pone el bit de
 * semitransparencia segun a1 y modo: a1 == 10, PALETA_TRANSPARENTE, PALETA_SIN_SOMBRA o
 * PALETA_ESPECTRAL: todos los colores menos el 0; PALETA_NIEBLA: los colores 1 a 11. Despues, con
 * PALETA_SIN_SOMBRA el color 15 es transparente (sombra); si no, los colores 15 y 255 son
 * semitransparentes. Si rect esta en x = 0 y por encima de y = 250, sube tambien una copia toda
 * semitransparente (salvo el 0) 256 colores mas a la derecha. */
void Paleta_SubeConSombra(RECT *rect, int a1, int modo)
{
    short clut[256];
    short col;
    int i;

    for (i = 0; i < 256; i++) {
        col = ((g_paleta_rgb[i].b >> 3) << 10) + ((g_paleta_rgb[i].g >> 3) << 5) + (g_paleta_rgb[i].r >> 3);
        if (col == 0 && i != 0) {
            col = 0x421;
        }
        clut[i] = col;
        if (a1 == 10 && i != 0) {
            clut[i] |= 0x8000;
        } else if ((modo == PALETA_TRANSPARENTE || modo == PALETA_SIN_SOMBRA) && i != 0) {
            clut[i] |= 0x8000;
        } else if (modo == PALETA_NIEBLA && i != 0 && i < 12) {
            clut[i] |= 0x8000;
        } else if (modo == PALETA_ESPECTRAL && i != 0) {
            clut[i] |= 0x8000;
        }
    }
    if (modo == PALETA_SIN_SOMBRA) {
        clut[15] = 0;
    } else {
        clut[15] |= 0x8000;
        clut[255] |= 0x8000;
    }
    LoadClut((unsigned long *)clut, rect->x, rect->y);
    if (rect->x == 0 && rect->y < 250) {
        int j;

        for (j = 1; j < 256; j++) {
            clut[j] |= 0x8000;
        }
        LoadClut((unsigned long *)clut, rect->x + 256, rect->y);
    }
}
