#include "funciones.h"

/* 0x8004D9B4: el efecto e golpea a Kain. Con FORMA_NIEBLA solo si e tiene PEGA_NIEBLA, y nunca
 * mientras parpadea (g_parpadeo). Si el dano (e->fuerza - Kain->defensa) es positivo: con g_repel
 * llama a Efecto_Rebota; si no, suena Sonido_TocaHeridaKain, le resta el dano a energia
 * (PEGA_ENERGIA) o a vida, llama a Kain_CompruebaVida y, si sigue con la misma forma y no estaba en
 * KAIN_HECHIZO, lo empuja en la direccion de e (KAIN_EMPUJADO, empuje = dano, mirando al reves,
 * animacion de la tabla) y borra golpe. Con PEGA_FRENA pone g_kain_frenado = 0x140 y, si velocidad
 * == velocidad_normal, dobla espera y divide velocidad entre 2. Devuelve 0 si no le afecta, 1 si
 * si. */
int Kain_RecibeEfecto(Efecto *e)
{
    int d;
    short d2;
    int h;

    d = (unsigned short)e->fuerza - (unsigned short)g_kain->defensa;
    h = g_kain->forma;
    d2 = d;
    if (h == FORMA_NIEBLA && !(e->banderas & PEGA_NIEBLA)) {
        return 0;
    }
    if (g_parpadeo != 0) {
        return 0;
    }
    if ((short)d > 0) {
        if (g_repel == 0) {
            Sonido_TocaHeridaKain();
            if (e->banderas & PEGA_ENERGIA) {
                g_kain->energia -= d;
            } else {
                g_kain->vida -= d;
            }
            Kain_CompruebaVida();
            if (g_kain->estado != KAIN_HECHIZO && g_kain->forma == h) {
                if (g_kain->estado < KAIN_MUERE && g_kain->forma != FORMA_NIEBLA) {
                    unsigned char anim[9] = { 0, 1, 2, 3, 4, 3, 2, 1, 0 };

                    g_kain->paso = 0;
                    g_kain->accion = ACCION_EMPUJADO;
                    g_kain->estado = KAIN_EMPUJADO;
                    g_kain->empuje = d2;
                    g_kain->dir_empuje = e->dir;
                    g_kain->dir = (e->dir + 4) & 7;
                    g_kain->anim = anim[(e->dir + 4) & 7];
                }
                g_kain->golpe = 0;
            }
        } else {
            Efecto_Rebota(e);
            return 0;
        }
    }
    if (e->banderas & PEGA_FRENA) {
        g_kain_frenado = 0x140;
        if (g_kain->velocidad == g_kain->velocidad_normal) {
            g_kain->espera <<= 1;
            g_kain->velocidad >>= 1;
        }
    }
    return 1;
}
