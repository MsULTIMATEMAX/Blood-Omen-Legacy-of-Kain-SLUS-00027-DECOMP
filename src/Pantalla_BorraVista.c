#include "variables.h"

/* 0x80041C9C: dibuja un rectangulo negro opaco de 240 x 240 en (0, 0). */
void Pantalla_BorraVista(void)
{
    TILE tile;

    SetTile(&tile);
    tile.r0 = 0;
    tile.g0 = 0;
    tile.b0 = 0;
    tile.x0 = 0;
    tile.y0 = 0;
    tile.w = 0xF0;
    tile.h = 0xF0;
    setSemiTrans(&tile, 0);
    DrawPrim(&tile);
}
