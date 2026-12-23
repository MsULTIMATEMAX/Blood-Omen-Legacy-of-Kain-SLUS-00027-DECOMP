#include "funciones.h"

/* 0x8004C434: dibuja el POLY_GT4 p del objeto con la pagina g_paginas_8bits[1]. Si sistema es 0, lo
 * dibuja con Poligono_DibujaGrisGT4 (paleta 0x3FB0) bajando desvanece de 2 en 2 (al llegar abajo,
 * desvanece = 0 y quitado = QUITADO_NADA) y deja la paleta 0x3FF0; si no, descuenta sistema y lo
 * dibuja tal cual. Al final deja la pagina g_paginas_4bits[0]. */
void Objeto_DesvaneceDespellejado(Objeto *o, POLY_GT4 *p, ElementoEscena *e)
{
    if (o->sistema == 0) {
        p->tpage = g_paginas_8bits[1];
        p->clut = 0x3FB0;
        if (o->desvanece >= 3) {
            o->desvanece -= 2;
        } else {
            o->desvanece = 0;
            o->quitado = QUITADO_NADA;
        }
        Poligono_DibujaGrisGT4(p, o->desvanece);
        p->tpage = g_paginas_4bits[0];
        p->clut = 0x3FF0;
    } else {
        o->sistema--;
        p->tpage = g_paginas_8bits[1];
        DrawPrim(p);
        p->tpage = g_paginas_4bits[0];
    }
}
