#include "funciones.h"

/* 0x80025E5C: dibuja el objeto o con su POLY_GT4 p segun su tipo: primero el realce de
 * Objeto_DibujaRealce (si lo hubo, nada mas); los ayudantes de Azimuth (0x8F), Azimuth cuando salta
 * (ANIM_ATACA2), Nupraptor cuando salta (desvanece) y Malek tienen su propio dibujo; los demas usan
 * Objeto_DibujaSaltoKain/Objeto_DibujaSaltoAzar segun fase o Objeto_DibujaNormal y, si parpadean
 * (CUERPO_PARPADEA), Objeto_DibujaParpadeo. Si se ve lo dice ESCENA_SE_VE. */
void Objeto_DibujaSegunTipo(Objeto *o, SpriteObjeto *b, FichaCuadro *f, POLY_GT4 *p, ElementoEscena *e)
{
    g_realce_dibujado = 0;
    Objeto_DibujaRealce(o, p, e);
    if (g_realce_dibujado != 0) {
        return;
    }
    if (o->tipo == PERSONAJE_DEMONIO_MORADO) {
        Objeto_SaltaJuntoAKain(o);
        if (o->fase != FASE_NINGUNA) {
            Objeto_DibujaSaltoKain(o);
        } else if (o->estado == OBJETO_CAE) {
            Azimuth_DibujaCaidaAyudante(o, p);
        } else {
            DrawPrim(p);
        }
        Objeto_Dispara(o);
        return;
    }
    if (o->tipo == PERSONAJE_AZIMUTH && o->anim == ANIM_ATACA2) {
        Azimuth_DibujaSalto(o, p);
        return;
    }
    if (o->tipo == PERSONAJE_NUPRAPTOR && o->desvanece != 0 && g_jefe == JEFE_NUPRAPTOR) {
        Nupraptor_DibujaSalto(o, p);
        return;
    }
    if (o->tipo == PERSONAJE_MALEK) {
        if (g_malek_fase != 0 && g_malek_fase < 5) {
            Malek_SigueFase(o);
        }
        if (e->banderas & ESCENA_SE_VE) {
            DrawPrim(p);
        }
        Objeto_Dispara(o);
        return;
    }
    if (o->fase != FASE_NINGUNA) {
        if (o->fase < FASE_VA_AL_AZAR) {
            Objeto_DibujaSaltoKain(o);
        } else {
            Objeto_DibujaSaltoAzar(o);
        }
        return;
    }
    Objeto_DibujaNormal(o, p, e);
    if (e->banderas & ESCENA_SE_VE) {
        Objeto_Dispara(o);
    }
    if (o->efecto == CUERPO_PARPADEA && (e->banderas & ESCENA_SE_VE)) {
        Objeto_DibujaParpadeo(o, b, p, e);
    }
}
