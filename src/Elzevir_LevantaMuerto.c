#include "variables.h"

/* 0x8006BCCC: busca el primer ayudante de Elzevir (PERSONAJE_MUNECO o PERSONAJE_MUNECO_MARRON) en
 * OBJETO_FUERA con desvanece a 0 y lo levanta (levanta = 1) en el pixel (0x380, 0x240) en
 * OBJETO_CAE, con paso y vida de sus tablas (g_personajes_pasos y la plantilla g_mapa.plantillas).
 * Suma 1 a g_elzevir_ayudantes. Si no lo encuentra, el original escribe en la entrada que sigue a
 * la tabla. */
void Elzevir_LevantaMuerto(void)
{
    Objeto *o;
    int i;

    for (o = g_mapa.objetos, i = 0; i < 32; i++, o++) {
        if ((o->tipo == PERSONAJE_MUNECO || o->tipo == PERSONAJE_MUNECO_MARRON)
            && o->estado == OBJETO_FUERA && o->desvanece == 0) {
            break;
        }
    }
    o->px = 0x3800000;
    o->py = 0x2400000;
    o->estado = OBJETO_CAE;
    o->anim = ANIM_CAE;
    o->dir_anim = DIR_ABAJO;
    o->dir = DIR_ABAJO;
    o->efecto = CUERPO_ENTERO;
    o->espera_cuenta = 0;
    o->levanta = 1;
    o->paso = g_personajes_pasos[o->plantilla][o->anim] - 1;
    o->vida = g_mapa.plantillas[o->plantilla].vida;
    g_elzevir_ayudantes++;
}
