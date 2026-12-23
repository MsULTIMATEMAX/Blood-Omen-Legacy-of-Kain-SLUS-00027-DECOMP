#include "funciones.h"

/* 0x80025848: prepara y dibuja el objeto g_mapa.objetos[e->id] con el POLY_GT4 de su bloque
 * g_personajes_sprite[plantilla]: paleta (fila 0xF0 + plantilla, o 0x3FF0 si esta despellejado
 * (CUERPO_DESPELLEJADO, CUERPO_SE_DESPELLEJA o QUITADO_DESPELLEJADO), que usan las fichas de
 * g_globmiss_fichas segun g_despelleja_cuadros[paso]), recorte de Bane sobre CASILLA_CHARCO, donde
 * se hunde (Bane_DibujaOndas), color (luz de su casilla con Luz_PoneEnPoligono, o 0x80 fijo con
 * BANDERA_FANTASMA; 0xF4 para el altar en OBJETO_ATACA, colocado sobre Kain), posicion con
 * Poligono_ColocaCuadroGT4 y dibujo con Objeto_DibujaConParticulas (efecto >= 2) o
 * Objeto_DibujaSegunTipo. El original escribe g3 dos veces y no toca b3. */
void Objeto_Dibuja(ElementoEscena *e, int ot)
{
    Objeto *o;
    POLY_GT4 *p;
    SpriteObjeto *b;
    FichaCuadro *f;
    int k;
    int h;
    int c;
    int d;

    o = &g_mapa.objetos[e->id];
    p = &g_personajes_sprite[o->plantilla].prim;
    b = (SpriteObjeto *)p;
    if (o->banderas & BANDERA_FANTASMA) {
        p->clut = getClut(0x100, o->plantilla + 0xF0);
    } else {
        p->clut = (o->plantilla + 0xF0) << 6;
    }
    if (o->efecto == CUERPO_SE_DESPELLEJA || o->efecto == CUERPO_DESPELLEJADO || o->quitado == QUITADO_DESPELLEJADO) {
        k = g_despelleja_cuadros[o->paso];
        f = &g_globmiss_fichas[k];
        o->cuadro = k;
        p->clut = 0x3FF0;
    } else {
        f = &b->fichas[o->cuadro];
    }
    if (o->tipo == PERSONAJE_BANE && g_mapa.tipos[o->x][o->y] == CASILLA_CHARCO) {
        h = f->alto + f->y;
        p->v2 -= h + 2;
        p->v3 -= h + 2;
        c = (g_escala * 2) >> 12;
        p->y0 += c;
        p->y1 += c;
        d = (h * g_escala) >> 12;
        p->y2 -= d;
        p->y3 -= d;
    }
    if (!(o->banderas & BANDERA_FANTASMA)) {
        Luz_PoneEnPoligono(p, o->x, o->y);
    } else {
        p->r3 = 0x80;
        p->r2 = 0x80;
        p->r1 = 0x80;
        p->r0 = 0x80;
        p->g3 = 0x80;
        p->g2 = 0x80;
        p->g1 = 0x80;
        p->g0 = 0x80;
        p->g3 = 0x80;
        p->b2 = 0x80;
        p->b1 = 0x80;
        p->b0 = 0x80;
    }
    if (o->tipo == PERSONAJE_ALTAR && o->estado == OBJETO_ATACA) {
        p->r3 = 0xF4;
        p->r2 = 0xF4;
        p->r1 = 0xF4;
        p->r0 = 0xF4;
        p->g3 = 0xF4;
        p->g2 = 0xF4;
        p->g1 = 0xF4;
        p->g0 = 0xF4;
        p->g3 = 0xF4;
        p->b2 = 0xF4;
        p->b1 = 0xF4;
        p->b0 = 0xF4;
        g_sprite_dy = -30;
        Poligono_ColocaCuadroGT4(p, g_kain->px, g_kain->py, f);
    } else {
        Poligono_ColocaCuadroGT4(p, o->px, o->py, f);
    }
    g_sprite_dy = 0;
    if (o->dir >= DIR_ABAJO_IZQUIERDA) {
        Poligono_VolteaGT4(p, f->x, f->ancho);
    }
    if (o->efecto < CUERPO_REVIENTA || o->efecto == CUERPO_SANGRA_A_KAIN || o->efecto == CUERPO_SANGRE_VA) {
        if (o->quitado != QUITADO_DESPELLEJADO) {
            Sprite_SubeCuadro(b->pixeles, f, 0, 0);
        } else {
            Sprite_SubeCuadroCeros(g_globmiss_pixeles, f, 0, 1);
        }
    }
    if (o->efecto >= 2) {
        Objeto_DibujaConParticulas(o, b, f, p, ot);
    } else {
        Objeto_DibujaSegunTipo(o, b, f, p, e);
    }
    if (o->tipo == PERSONAJE_BANE && g_mapa.tipos[o->x][o->y] == CASILLA_CHARCO) {
        Bane_DibujaOndas(o, 2);
    }
}
