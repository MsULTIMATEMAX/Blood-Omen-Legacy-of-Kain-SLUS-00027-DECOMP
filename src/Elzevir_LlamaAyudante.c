#include "funciones.h"

/* 0x8006BDDC: busca el primer ayudante de Elzevir PERSONAJE_OSITO en OBJETO_FUERA; si su desvanece es
 * 0, lo coloca en la primera casilla libre de cuatro de g_ocupacion (x de 0x21 a 0x22, y de 0x11 a
 * 0x12), lo reinicia, lo manda hacia Elzevir (el objeto 0), copia vida de la plantilla
 * g_mapa.plantillas[0], llama a Senal_Cambia(0x26D, SENAL_ENCIENDE) y pone g_elzevir_cuenta = 30.
 */
void Elzevir_LlamaAyudante(void)
{
    Objeto *o;
    int i;
    int j;

    for (i = 0, o = g_mapa.objetos; i < 32; i++, o++) {
        if (o->tipo != PERSONAJE_OSITO || o->estado != OBJETO_FUERA) {
            continue;
        }
        if (o->desvanece != 0) {
            continue;
        }
        for (j = 0; j < 4; j++) {
            if (g_ocupacion[(j & 1) + 0x21][(j >> 1) + 0x11] == 0) {
                o->px = ((j & 1) + 0x21) << 21;
                o->py = ((j >> 1) + 0x11) << 21;
                break;
            }
        }
        o->modo = MODO_ANDA;
        o->efecto = CUERPO_ENTERO;
        o->quitado = QUITADO_NO;
        o->estado = OBJETO_ANDA;
        o->anim = ANIM_ANDA;
        o->dir_anim = DIR_ABAJO;
        o->dir = DIR_ABAJO;
        o->espera_cuenta = 0;
        o->paso = 0;
        o->velocidad = o->velocidad_caza << 2;
        o->destino_x = (g_mapa.objetos[0].px + (g_mapa.objetos[0].vida <= 0)) >> 16;
        o->destino_y = g_mapa.objetos[0].py >> 16;
        o->vida = g_mapa.plantillas[0].vida;
        Senal_Cambia(0x26D, SENAL_ENCIENDE);
        g_elzevir_cuenta = 30;
        return;
    }
}
