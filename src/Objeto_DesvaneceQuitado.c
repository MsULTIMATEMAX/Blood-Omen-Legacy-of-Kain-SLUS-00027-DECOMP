#include "funciones.h"

/* 0x8004C290: dibuja el POLY_GT4 p del objeto o mientras se desvanece: si sistema no es 0 lo
 * descuenta y dibuja p tal cual; si no, baja desvanece de 2 en 2 (con la pagina de textura (0x340,
 * 0) y la paleta 0xF0 + plantilla, x 0x100) y, al acabar, pasa a QUITADO_NADA y, con g_batalla,
 * suena las voces 0xD2 y 0x97 si es PERSONAJE_OTTMAR y gasta una de g_refuerzos1 (bando) o de
 * g_refuerzos0 si Objeto_CreaEnBorde lo permite. Al final deja la pagina g_pagina_personajes (info
 * no se usa). */
void Objeto_DesvaneceQuitado(Objeto *o, POLY_GT4 *p, ElementoEscena *e)
{
    if (o->sistema == 0) {
        p->tpage = GetTPage(COLORES_4BITS, MEZCLA_SUMA, 0x340, 0);
        p->clut = getClut(0x100, o->plantilla + 0xF0);
        if (o->desvanece >= 3) {
            o->desvanece -= 2;
        } else {
            o->desvanece = 0;
            o->quitado = QUITADO_NADA;
            if (g_batalla != 0) {
                if (o->tipo == PERSONAJE_OTTMAR) {
                    Voz_Encola(0xD2);
                    Voz_Encola(0x97);
                }
                if (o->bando != 0) {
                    if (g_refuerzos1 != 0 && Objeto_CreaEnBorde(1) != 0) {
                        g_refuerzos1--;
                    }
                } else if (g_refuerzos0 != 0 && Objeto_CreaEnBorde(0) != 0) {
                    g_refuerzos0--;
                }
            }
        }
        Poligono_DibujaGrisGT4(p, o->desvanece);
        p->tpage = g_pagina_personajes;
        p->clut = (o->plantilla + 0xF0) << 6;
    } else {
        o->sistema--;
        DrawPrim(p);
    }
}
