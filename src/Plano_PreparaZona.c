#include "funciones.h"

/* 0x80041CF0: dibuja un rectangulo negro opaco de 240x240 en (0, 0), llama a
 * Luz_Rellena(1) y Luz_IluminaTodas, mantiene g_plano_zona entre 0 y 2 (dando la
 * vuelta) y aplica un entorno de dibujo de 240x240 en la esquina del bufer
 * activo. */
void Plano_PreparaZona(void)
{
    DRAWENV env;
    TILE t;

    SetTile(&t);
    t.r0 = 0;
    t.g0 = 0;
    t.b0 = 0;
    t.x0 = 0;
    t.y0 = 0;
    t.w = 0xF0;
    t.h = 0xF0;
    setSemiTrans(&t, 0);
    Luz_Rellena(1);
    Luz_IluminaTodas();
    if (g_plano_zona >= 3) {
        g_plano_zona = 0;
    } else if (g_plano_zona < 0) {
        g_plano_zona = 2;
    }
    DrawPrim(&t);
    SetDefDrawEnv(&env, g_bufer->draw.clip.x, g_bufer->draw.clip.y, 0xF0, 0xF0);
    PutDrawEnv(&env);
}
