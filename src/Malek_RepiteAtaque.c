#include "funciones.h"

/* 0x800694E8: Malek (o) repite OBJETO_ATACA3. Tras la espera g_malek_espera, si g_malek_repite es 1
 * lo pone en ese estado mirando a Kain (Objeto_DaDireccion), y otra vez cada vez que llega al
 * ultimo cuadro de la animacion; despues de g_malek_caidas + 2 veces vuelve a OBJETO_ATACA. */
void Malek_RepiteAtaque(Objeto *o)
{
    if (g_malek_espera == 0) {
        if (g_malek_repite == 1
            || (g_malek_repite != 0 && o->estado == OBJETO_ATACA3
                && o->paso == g_animaciones[12][g_tipos_animaciones[PERSONAJE_MALEK][ANIM_ATACA3]] - 1)) {
            o->estado = OBJETO_ATACA3;
            o->anim = ANIM_ATACA3;
            o->banderas |= BANDERA_INVULNERABLE;
            o->paso = 0;
            o->modo = MODO_ACECHA;
            o->banderas &= ~BANDERA_YA_DISPARO;
            o->dir = Objeto_DaDireccion(g_kain->px >> 16, g_kain->py >> 16, o);
            g_malek_repite++;
            if (g_malek_repite > g_malek_caidas + 2) {
                g_malek_repite = 0;
                o->estado = OBJETO_ATACA;
                o->anim = ANIM_ATACA;
                o->ataque = ATAQUE_CERCA;
                o->paso = 0;
                o->banderas &= ~BANDERA_INVULNERABLE;
            }
        }
    } else {
        g_malek_espera--;
    }
}
