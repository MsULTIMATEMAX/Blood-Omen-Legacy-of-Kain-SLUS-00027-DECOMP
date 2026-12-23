#include "funciones.h"

/* 0x8006A588: un paso de la lucha contra Moebius, el primer objeto de g_mapa.objetos: cuenta los
 * objetos (Moebius_CuentaObjetos) y las voces (Moebius_Habla); cuando g_kain_frenado llega a 0,
 * Kain recupera velocidad = velocidad_normal y espera = espera_normal. Si Moebius llega al cuadro
 * 0x18 en MODO_SITIO, pone MODO_ACECHA. Con una entrada activa de g_moebius_ayudantes
 * (g_moebius_etapa) llama a Moebius_LlamaAyudantes y, si no, con un solo objeto que no esta en
 * OBJETO_FUERA y sin FORMA_POSEIDO, a Moebius_SeVa. Si el de la lucha final (g_moebius_final) esta en
 * OBJETO_CAE, llama a Juego_HaceTransicion(VIDEO_ACT14B). */
void Moebius_Avanza(void)
{
    Objeto *o;

    o = g_mapa.objetos;
    Moebius_CuentaObjetos();
    Moebius_Habla();
    if (g_kain_frenado != 0) {
        g_kain_frenado--;
    } else {
        g_kain->velocidad = g_kain->velocidad_normal;
        g_kain->espera = g_kain->espera_normal;
    }
    if (o->paso == 0x18 && o->modo == MODO_SITIO) {
        o->modo = MODO_ACECHA;
    }
    if (g_moebius_etapa >= 0 && g_moebius_ayudantes[g_moebius_etapa].quedan != 0) {
        Moebius_LlamaAyudantes(o);
    } else if (g_moebius_quedan == 1 && o->estado != OBJETO_FUERA && g_voz_escena != 10
               && g_kain->forma != FORMA_POSEIDO
               && (g_moebius_etapa < 0 || g_moebius_ayudantes[g_moebius_etapa].quedan == 0)) {
        Moebius_SeVa(o);
    }
    if (g_moebius_final != 0 && g_moebius_final->estado == OBJETO_CAE) {
        Juego_HaceTransicion(VIDEO_ACT14B);
    }
}
