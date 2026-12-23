#include "funciones.h"

/* En los 22 pasos del efecto (al acabar, el objeto muere y se queda en el
 * ultimo) dibuja la ficha f de GLOBMISS.SDR con la pagina de 8 bits. */
#define DIBUJA_EFECTO() \
    if (o->paso >= 22) { \
        Objeto_Desaparece(o, 11); \
        o->sistema = 60; \
        o->paso = 21; \
    } \
    p->clut = 0x3FF0; \
    Sprite_SubeCuadroCeros(g_globmiss_pixeles, f, 0, 1); \
    p->tpage = g_pagina_efectos; \
    DrawPrim(p); \
    p->tpage = g_pagina_personajes

/* 0x80025C4C: dibuja el objeto o (sprite b, poligono p, ficha f) con su
 * efecto y marca en g_sistemas_usados su sistema de particulas sistema (menos con el 11):
 * - 3, 4, 14 y 16: su dibujo normal;
 * - 12: roto en 6 trozos (Particula_MueveTrozos);
 * - 13 y 11: la animacion de la ficha f (paso; el 11 avanza uno cada vez
 *   que espera_cuenta es 0). El 13 sube otra vez el cuadro del objeto para las
 *   particulas;
 * - todos menos el 0 y el 11 mueven sus particulas (Particula_AtiendeObjeto) y el 15
 *   dibuja encima las de Objeto_DibujaLlamas.
 * El dibujo del 13 y el 11 va escrito en cada rama: escrito una sola vez no
 * coincide. */
void Objeto_DibujaConParticulas(Objeto *o, SpriteObjeto *b, FichaCuadro *f, POLY_GT4 *p, int ot)
{
    if (o->efecto != CUERPO_DESPELLEJADO) {
        g_sistemas_usados[o->sistema] = 1;
    }
    if (o->efecto == CUERPO_SANGRA || o->efecto == CUERPO_SANGRA_A_KAIN || o->efecto == CUERPO_BEBIDO
        || o->efecto == CUERPO_SANGRE_VA) {
        DrawPrim(b);
    }
    if (o->efecto == CUERPO_TROZOS) {
        Particula_MueveTrozos(ot, o, &g_sistemas[o->sistema]);
    }
    if (o->efecto == CUERPO_SE_DESPELLEJA || o->efecto == CUERPO_DESPELLEJADO) {
        if (o->efecto == CUERPO_DESPELLEJADO) {
            if (o->espera_cuenta == 0) {
                o->paso++;
                DIBUJA_EFECTO();
            } else {
                DIBUJA_EFECTO();
            }
        } else {
            DIBUJA_EFECTO();
        }
        if (o->efecto == CUERPO_SE_DESPELLEJA) {
            Sprite_SubeCuadro(b->pixeles, &b->fichas[o->cuadro], 0, g_kain_bits == 8);
        }
    }
    if (o->efecto != CUERPO_ENTERO && o->efecto != CUERPO_DESPELLEJADO) {
        Particula_AtiendeObjeto(ot, o, b);
        if (o->efecto == CUERPO_ARDE) {
            Objeto_DibujaLlamas(o);
        }
    }
}
