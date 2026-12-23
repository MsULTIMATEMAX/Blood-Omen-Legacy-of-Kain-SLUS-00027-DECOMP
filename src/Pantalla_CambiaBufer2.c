#include "variables.h"

/* 0x80042574: como Pantalla_CambiaBufer, pero con el segundo entorno de dibujo del
 * bufer (draw2). */
void Pantalla_CambiaBufer2(void)
{
    g_bufer = (g_bufer == &g_buferes[0]) ? &g_buferes[1] : &g_buferes[0];
    DrawSync(0);
    VSync(0);
    PutDrawEnv(&g_bufer->mapa.draw2);
    PutDispEnv(&g_bufer->disp);
}
