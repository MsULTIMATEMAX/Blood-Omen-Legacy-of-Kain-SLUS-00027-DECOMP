/* 0x8006D240-0x8006D468: la lucha contra William y su escena con Moebius. */
#include "funciones.h"

unsigned char g_william_fase; /* fase de la escena de William y Moebius, 0 hasta que acaba la voz */

/* 0x8006D240: prepara a los dos que hablan, los dos primeros objetos (la llama Jefe_Prepara): borra
 * su estado y pone el primero 16 pixeles por debajo del segundo. */
void William_Empieza(void)
{
    g_mapa.objetos[1].modo = MODO_ACECHA;
    g_mapa.objetos[0].modo = MODO_NADA;
    g_william_fase = 0;
    g_mapa.objetos[1].vision = 0;
    g_mapa.objetos[1].alcance = 0;
    g_mapa.objetos[1].estado = OBJETO_ANDA;
    g_mapa.objetos[0].estado = OBJETO_ANDA;
    g_mapa.objetos[0].py = g_mapa.objetos[1].py + 0x100000;
}

/* 0x8006D29C: cuando William (obj) esta en OBJETO_CAE con paso == 0x16, llama a Senal_Cambia(0x5FE,
 * SENAL_ENCIENDE). */
void William_AvisaCaida(Objeto *obj)
{
    if (obj->estado == OBJETO_CAE && obj->paso == 0x16) {
        Senal_Cambia(0x5FE, SENAL_ENCIENDE);
    }
}

/* 0x8006D2DC: si el primer objeto de g_mapa.objetos no esta en MODO_ANDA lo coloca junto al
 * segundo. Con g_william_fase activo y sin voz pendiente: si o es Moebius
 * (PERSONAJE_MOEBIUS_ESCENA) desaparece (OBJETO_FUERA, sale del mapa g_ocupacion); si no, en la
 * fase 1 lo manda 300 pixeles a la derecha (Objeto_MandaA), pasa a la fase 2 y activa el bit 0x5F1.
 * Si no, g_william_fase pasa a 1 cuando suena una voz (g_audio_tipo) o el volumen g_volumen_voz es
 * 0. */
void William_Avanza(Objeto *o)
{
    if (g_mapa.objetos[0].modo != MODO_ANDA) {
        g_mapa.objetos[0].px = g_mapa.objetos[1].px - 0x200000;
        g_mapa.objetos[0].py = g_mapa.objetos[1].py + 0x100000;
    }
    if (g_william_fase != 0) {
        if ((g_audio_tipo == AUDIO_MUSICA && g_voces_primera == g_voces_ultima) || g_volumen_voz == 0) {
            if (o->tipo == PERSONAJE_MOEBIUS_ESCENA) {
                o->desvanece = 0xFF;
                o->estado = OBJETO_FUERA;
                o->sistema = 0;
                o->modo = MODO_SITIO;
                o->quitado = QUITADO_CUERPO;
                g_ocupacion[o->x][o->y] = 0;
            } else if (g_william_fase == 1) {
                Objeto_MandaA(o, (o->px >> 16) + 300, (o->py >> 16), DIR_DERECHA);
                o->velocidad = 200;
                g_william_fase++;
                Senal_Cambia(0x5F1, SENAL_ENCIENDE);
            }
            return;
        }
    }
    if (g_audio_tipo != AUDIO_MUSICA || g_volumen_voz == 0) {
        g_william_fase = 1;
    }
}
