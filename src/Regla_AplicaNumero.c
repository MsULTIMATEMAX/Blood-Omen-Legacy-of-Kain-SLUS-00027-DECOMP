#include "funciones.h"

/* 0x8002C33C: para cada ESPECIAL_REGLA cuya regla de g_mapa.reglas tiene el numero id: suena
 * Sonido_TocaUnlock, cambia REGLA_PUESTA y su bit de g_reglas_puestas, pone en su casilla del mapa
 * el valor que toca, y llama a Senal_Cambia(id, 2) y Senal_CompruebaFinal(1). */
void Regla_AplicaNumero(short id)
{
    CasillaEspecial *e;
    Regla *c;
    int i;
    int n;
    int b;

    for (i = 0, e = g_mapa.especiales; i < 255; i++, e++) {
        if (e->tipo != ESPECIAL_REGLA) {
            continue;
        }
        c = &g_mapa.reglas[e->regla];
        if (c->id != id) {
            continue;
        }
        n = c->bit >> 3;
        b = c->bit & 7;
        Sonido_TocaUnlock();
        c->estado ^= REGLA_PUESTA;
        g_reglas_puestas[n] ^= 1 << b;
        g_mapa.dibujos[e->fila][e->col] = c->valor[(c->estado & REGLA_PUESTA) != 0];
        Senal_Cambia(c->id, SENAL_INVIERTE);
        Senal_CompruebaFinal(1);
    }
}
