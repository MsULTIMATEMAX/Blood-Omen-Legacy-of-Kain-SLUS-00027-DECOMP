#include "funciones.h"

/* 0x800479D8: mira la casilla de g_ocupacion delante del efecto e (segun su
 * direccion) y, si e sigue activo, la de al lado (y + 1). Entre medias llama a
 * Sonido_TocaMissile con la casilla de Kain. */
void Efecto_GolpeaDelante(Efecto *e)
{
    int x;
    int y;
    int v;
    Objeto *o;

    y = (e->py >> 21) + g_paso_y[e->dir];
    x = (e->px >> 21) + g_paso_x[e->dir];
    v = g_ocupacion[x][y];
    Sonido_TocaMissile(g_kain->x, g_kain->y);
    if (v != 0 && v != NUMERO_KAIN) {
        o = &g_mapa.objetos[v - 1];
        if (o->estado != OBJETO_CAE && o->estado != OBJETO_FUERA && o->desvanece == 0
            && !(o->banderas & BANDERA_INVULNERABLE)) {
            if (Efecto_ChocaConObjeto(o, e) != 0) {
                if ((e->banderas & PEGA_NIEBLA) || (e->banderas & PEGA_ENERGIA)) {
                    Luz_Ilumina(3, 3, e->px >> 21, e->py >> 21, 0x1F, 0x1F, 0x1F, ALUMBRA_CUADRO, 0);
                    Efecto_PreparaChispas(e);
                    Sonido_TocaExplosion(e);
                }
            } else if (o->clase == CLASE_JEFE) {
                e->estado = EFECTO_LIBRE;
                e->paso = 0;
            }
        }
    }
    if (e->estado != EFECTO_LIBRE) {
        y++;
        v = g_ocupacion[x][y];
        if (v != 0 && v != NUMERO_KAIN) {
            o = &g_mapa.objetos[v - 1];
            if (o->estado != OBJETO_CAE && o->estado != OBJETO_FUERA && o->desvanece == 0
                && !(o->banderas & BANDERA_INVULNERABLE)) {
                if (Efecto_ChocaConObjeto(o, e) != 0) {
                    if ((e->banderas & PEGA_NIEBLA) || (e->banderas & PEGA_ENERGIA)) {
                        Luz_Ilumina(3, 3, e->px >> 21, e->py >> 21, 0x1F, 0x1F, 0x1F, ALUMBRA_CUADRO, 0);
                        Efecto_PreparaChispas(e);
                        Sonido_TocaExplosion(e);
                    }
                } else if (o->clase == CLASE_JEFE) {
                    e->estado = EFECTO_LIBRE;
                    e->paso = 0;
                }
            }
        }
    }
}
