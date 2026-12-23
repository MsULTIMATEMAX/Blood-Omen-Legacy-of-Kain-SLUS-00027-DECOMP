#include "variables.h"

/* 0x8004250C: cambia de bufer de dibujo (doble bufer), espera al dibujo y al
 * barrido, y activa sus entornos de dibujo y de pantalla. */
void Pantalla_CambiaBufer(void)
{
    g_bufer = (g_bufer == &g_buferes[0]) ? &g_buferes[1] : &g_buferes[0];
    DrawSync(0);
    VSync(0);
    PutDrawEnv(&g_bufer->draw);
    PutDispEnv(&g_bufer->disp);
}
