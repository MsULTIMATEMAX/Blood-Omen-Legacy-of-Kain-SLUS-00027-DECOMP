#include "funciones.h"

/* 0x8004E5B0: efecto e que Kain esta lanzando (EFECTO_SALE). Lo lleva encima mientras dura la
 * animacion de lanzar; al acabar golpea la casilla de delante y, si sigue vivo, la de al lado (y +
 * 1). Si no ha dado a nada, echa a volar: EFECTO_VUELA con los cuadros de GLOBMISS.SDR y la paleta
 * 0x3FF0. */
void Efecto_SigueLanzamiento(Efecto *e)
{
    int n;
    short c;
    int x;
    int y;
    int v;
    Objeto *o;

    if (e->espera_cuenta != 0) {
        return;
    }
    n = g_lanza_pasos[e->tipo];
    e->px = g_kain->px;
    e->py = g_kain->py;
    e->paso++;
    e->paso %= n;
    c = g_lanza_cuadros[e->tipo][e->paso] - 1;
    if (c >= 0 && e->paso != 0) {
        e->cuadro = g_lanza_primero[e->tipo][e->dir_anim] + c;
    } else {
        e->cuadro = -1;
    }
    if (e->paso != 0 || e->estado == EFECTO_VUELA) {
        return;
    }
    y = (e->py >> 21) + g_paso_y[e->dir];
    x = (e->px >> 21) + g_paso_x[e->dir];
    v = g_ocupacion[x][y];
    Sonido_TocaMissile(g_kain->x, g_kain->y);
    if (v != 0 && v != NUMERO_KAIN) {
        o = &g_mapa.objetos[v - 1];
        if (o->estado != OBJETO_CAE && o->estado != OBJETO_FUERA && o->desvanece == 0
            && !(o->banderas & BANDERA_INVULNERABLE)) {
            if (Efecto_ChocaConObjeto(o, e) != 0) {
                Luz_Ilumina(3, 3, e->px >> 21, e->py >> 21, 0x1F, 0x1F, 0x1F, ALUMBRA_CUADRO, 0);
                Efecto_PreparaChispas(e);
                Sonido_TocaExplosion(e);
                if (e->tipo == PROYECTIL_IMPLODE) {
                    Efecto_GolpeaZona(x, y, e);
                }
                if (e->tipo != PROYECTIL_MANCHA) {
                    e->estado = EFECTO_LIBRE;
                    e->paso = 0;
                }
            } else if (o->clase == CLASE_JEFE) {
                e->estado = EFECTO_LIBRE;
                e->paso = 0;
            }
        }
    }
    if (e->estado != EFECTO_LIBRE && e->estado != EFECTO_MANCHA && y + 1 < 80) {
        y++;
        v = g_ocupacion[x][y];
        if (v != 0 && v != NUMERO_KAIN) {
            o = &g_mapa.objetos[v - 1];
            if (o->estado != OBJETO_CAE && o->estado != OBJETO_FUERA && o->desvanece == 0
                && !(o->banderas & BANDERA_INVULNERABLE)) {
                if (Efecto_ChocaConObjeto(o, e) != 0) {
                    Luz_Ilumina(3, 3, e->px >> 21, e->py >> 21, 0x1F, 0x1F, 0x1F, ALUMBRA_CUADRO, 0);
                    Efecto_PreparaChispas(e);
                    Sonido_TocaExplosion(e);
                    if (e->tipo == PROYECTIL_IMPLODE) {
                        Efecto_GolpeaZona(x, y, e);
                    }
                    if (e->tipo != PROYECTIL_MANCHA) {
                        e->estado = EFECTO_LIBRE;
                        e->paso = 0;
                    }
                } else if (o->clase == CLASE_JEFE) {
                    e->estado = EFECTO_LIBRE;
                    e->paso = 0;
                }
            }
        }
    }
    if (e->estado != EFECTO_LIBRE && e->estado != EFECTO_MANCHA) {
        e->fichas = g_globmiss_fichas;
        e->pixeles = g_globmiss_pixeles;
        e->estado = EFECTO_VUELA;
        e->prim.clut = 0x3FF0;
        if (e->dir >= DIR_ABAJO_IZQUIERDA) {
            e->px += g_proyectil_desde[e->tipo][e->dir_anim][0] << 16;
        } else {
            e->px -= g_proyectil_desde[e->tipo][e->dir_anim][0] << 16;
        }
        e->py -= g_proyectil_desde[e->tipo][e->dir_anim][1] << 16;
    }
}
