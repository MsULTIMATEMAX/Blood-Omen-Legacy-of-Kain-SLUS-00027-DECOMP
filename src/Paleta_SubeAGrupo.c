#include "funciones.h"

/* 0x8004B80C: sube la paleta del sprite cargado a la fila de CLUT de su grupo (filas de 256
 * colores; ver docs/SPRITES.md). GRUPO_KAIN: (768, 208), con una copia sin sombra en (768, 209)
 * GRUPO_PERSONAJES: (0, 240 + n), con n la plantilla GRUPO_CARTAS, GRUPO_HECHIZOS y GRUPO_LUCES:
 * (768, 0xD3 + n), (768, 0xDA + n) y (768, 0xE9 + n) */
void Paleta_SubeAGrupo(int n, int a1, int modo, int grupo)
{
    RECT rect;

    rect.w = 256;
    rect.h = 1;
    if (grupo == GRUPO_PERSONAJES) {
        rect.x = 0;
        rect.y = n + 0xF0;
    } else if (grupo == GRUPO_CARTAS) {
        rect.x = 768;
        rect.y = n + 0xD3;
    } else if (grupo == GRUPO_KAIN) {
        rect.x = 768;
        rect.y = 0xD1;
        Paleta_SubeConSombra(&rect, a1, PALETA_SIN_SOMBRA);
        rect.y = 0xD0;
    } else if (grupo == GRUPO_HECHIZOS) {
        rect.x = 768;
        rect.y = n + 0xDA;
    } else if (grupo == GRUPO_LUCES) {
        rect.x = 768;
        rect.y = n + 0xE9;
    }
    Paleta_SubeConSombra(&rect, a1, modo);
}
