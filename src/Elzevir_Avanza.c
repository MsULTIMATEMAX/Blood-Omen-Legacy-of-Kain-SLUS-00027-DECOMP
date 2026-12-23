#include "funciones.h"

/* 0x8006B9FC: paso propio de Elzevir (o), que va y viene: si ha llegado a su destino (destino_x,
 * destino_y) con g_elzevir_acude activo, vuelve a MODO_ELZEVIR hacia Kain, pone g_elzevir_turno 360
 * mas alla de g_vueltas (modulo 3600) y llama a Elzevir_LevantaMuerto. Si no, con
 * g_elzevir_ayudantes menor que 4 y llegado su turno, va en MODO_ANDA a (0x3B0, 0x250). Cuando le
 * llega el turno, lo adelanta 360 otra vez. */
void Elzevir_Avanza(Objeto *o)
{
    if (o->x == o->destino_x >> 5 && o->y == o->destino_y >> 5 && g_elzevir_acude != 0) {
        g_elzevir_acude = 0;
        o->destino_x = g_kain->px >> 16;
        o->destino_y = g_kain->py >> 16;
        g_elzevir_turno = g_vueltas + 360;
        g_elzevir_turno %= 3600;
        o->modo = MODO_ELZEVIR;
        Elzevir_LevantaMuerto();
    }
    if (g_elzevir_ayudantes < 4 && g_elzevir_acude == 0) {
        if (g_elzevir_turno != g_vueltas) {
            return;
        }
        g_elzevir_acude = 1;
        o->destino_x = 0x3B0;
        o->destino_y = 0x250;
        o->modo = MODO_ANDA;
    }
    if (g_elzevir_turno == g_vueltas) {
        g_elzevir_turno = g_vueltas + 360;
        g_elzevir_turno %= 3600;
    }
}
