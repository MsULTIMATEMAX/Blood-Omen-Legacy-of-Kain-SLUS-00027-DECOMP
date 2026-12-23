#include "funciones.h"

/* 0x8006BBB4: paso del ayudante de Elzevir que revienta (PERSONAJE_OSITO): si ha llegado a su destino
 * (destino_x, destino_y) con MODO_ANDA, pasa a seguir a Kain (destino = su posicion, MODO_ACECHA)
 * durante 600 cuadros (mecha). Descuenta g_elzevir_cuenta y al llegar a 0 llama a
 * Senal_Cambia(0x26D, SENAL_APAGA). Al acabarse mecha, si no esta en OBJETO_CAE ni OBJETO_FUERA,
 * llama a Elzevir_RevientaAyudante(o, 0). */
void Elzevir_AvanzaAyudante(Objeto *o)
{
    if (o->x == (o->destino_x >> 5) && o->y == (o->destino_y >> 5) && o->modo == MODO_ANDA) {
        o->destino_x = g_kain->px >> 16;
        o->destino_y = g_kain->py >> 16;
        o->modo = MODO_ACECHA;
        o->mecha = 600;
        o->velocidad = o->velocidad_caza;
    }
    if (g_elzevir_cuenta != 0) {
        g_elzevir_cuenta--;
        if (g_elzevir_cuenta == 0) {
            Senal_Cambia(0x26D, SENAL_APAGA);
        }
    }
    if (o->mecha != 0) {
        (o->mecha)--;
        if (o->mecha == 0 && o->estado != OBJETO_CAE && o->estado != OBJETO_FUERA) {
            Elzevir_RevientaAyudante(o, 0);
        }
    }
}
