#include "funciones.h"

/* 0x8002C12C: hace avanzar los temporizadores g_mapa.relojes cuyo bit esta activo
 * en g_senales. Al vencer cambian su casilla (en g_mapa.dibujos y en
 * g_mapa.tipos) entre dos valores; los que ya no se repiten apagan su bit. Si
 * cambio alguna casilla, llama a Senal_CompruebaFinal(1). */
void Senal_AvanzaRelojes(void)
{
    Reloj *e;
    int i;
    int c;
    short s;
    int b;

    i = 0;
    c = 0;
    for (e = g_mapa.relojes; i < 100; i++, e++) {
        if (e->bit == -1 || e->activo == 0) {
            continue;
        }
        b = e->bit & 7;
        s = g_senales[e->bit >> 3] & (1 << b);
        if (s == 0) {
            continue;
        }
        if (e->tiempo-- > 0) {
            continue;
        }
        if (e->repite != 0 || e->cuenta == 0) {
            c = 1;
            e->estado ^= 1;
            g_mapa.dibujos[e->fila][e->col] = e->valor[e->estado];
            g_mapa.tipos[e->fila][e->col] = e->marca[e->estado];
        }
        if (e->estado != 0) {
            e->tiempo = e->espera_en1;
        } else if (e->repite != 0 || e->cuenta == 0) {
            e->tiempo = e->espera_en0;
            e->cuenta++;
        } else {
            s = g_senales[e->bit >> 3] & (1 << (e->bit & 7));
            if (s != 0) {
                Regla_AplicaNumero(e->bit);
            }
        }
    }
    if (c) {
        Senal_CompruebaFinal(1);
    }
}
