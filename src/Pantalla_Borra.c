#include "funciones.h"

/* 0x80014748: dibuja un rectangulo negro opaco de 320 x 240 en (0, 0),
 * reactiva el entorno de dibujo, cambia de bufer (Pantalla_CambiaBufer) y copia la
 * pantalla nueva a la zona de dibujo (Pantalla_CopiaVisible). */
void Pantalla_Borra(void)
{
    TILE tile;

    SetTile(&tile);
    tile.w = 0x140;
    tile.r0 = 0;
    tile.g0 = 0;
    tile.b0 = 0;
    tile.x0 = 0;
    tile.y0 = 0;
    tile.h = 0xF0;
    setSemiTrans(&tile, 0);
    DrawPrim(&tile);
    PutDrawEnv(&g_bufer->draw);
    Pantalla_CambiaBufer();
    Pantalla_CopiaVisible();
}
