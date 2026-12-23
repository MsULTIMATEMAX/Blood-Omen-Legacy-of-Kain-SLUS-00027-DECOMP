#include "funciones.h"

/* 0x80030ACC: Kain se queda sin vida (y g_muriendo a 0): con FORMA_POSEIDO llama a
 * Kain_VuelveASuCuerpo; con FORMA_PROLOGO lo pone en KAIN_MUERE (ACCION_MUERE), lo quita del mapa
 * g_ocupacion y le da 10 de vida (g_muriendo = -1). Si no (y sin salto): si g_sistema_kain es -1 y
 * g_hechizo_cargas[18] es 0, Kain_SueltaParticulas; si no, reinicia los objetos de g_mapa.objetos
 * (hasta el primero libre; salvo Bane) y llama a Sonido_TocaFlay con la casilla de Kain. g_muriendo
 * queda en 0xAA. */
void Kain_CompruebaVida(void)
{
    Objeto *o;
    int i;

    if (g_kain->vida > 0 || g_muriendo != 0) {
        return;
    }
    g_kain->vida = 0;
    if (g_kain->forma == FORMA_POSEIDO) {
        Kain_VuelveASuCuerpo();
        return;
    }
    if (g_kain->forma == FORMA_PROLOGO) {
        g_kain->estado = KAIN_MUERE;
        g_kain->accion = ACCION_MUERE;
            g_kain->dir = DIR_ABAJO;
        g_kain->anim = DIR_ABAJO;
        g_kain->paso = 0;
        g_ocupacion[g_kain->x][g_kain->y] = 0;
        g_muriendo = -1;
        g_kain->vida = 10;
        return;
    }
    if (g_kain->salto != 0) {
        return;
    }
    if (g_sistema_kain == -1 && g_hechizo_cargas[HECHIZO_RESTORE] == 0) {
        Kain_SueltaParticulas();
    } else {
        o = g_mapa.objetos;
        for (i = 0; i < 32; i++, o++) {
            if (o->estado == OBJETO_LIBRE) {
                break;
            }
            if (o->tipo != PERSONAJE_BANE) {
                o->destino_x = 0;
                o->destino_y = 0;
                o->con_destino = 0;
            }
        }
        Sonido_TocaFlay(g_kain->x, g_kain->y);
    }
    g_muriendo = 0xAA;
}
