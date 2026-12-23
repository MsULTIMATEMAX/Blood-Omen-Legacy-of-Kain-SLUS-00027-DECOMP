#include "variables.h"

/* 0x80030C94: recorre los objetos de g_mapa.objetos cuyo bit esta puesto en g_objetos_quitados (bit
 * no es 0 ni 0xFFFF). Con g_partida_cargada, si es CLASE_JEFE o si es una fuente, el objeto pasa a
 * OBJETO_FUERA y deja libre su casilla. Los demas, menos los munecos, PERSONAJE_ZOMBI_GRIS y los
 * tres esqueletos rojos, vuelven a OBJETO_ANDA con espera doble, velocidad_caza, velocidad_paseo y
 * vida a la mitad y BANDERA_FANTASMA. Todos los que la tienen quedan con SANGRE_AZUL. */
void Objeto_RevisaQuitados(void)
{
    Objeto *o;
    int i;
    unsigned int n;

    o = g_mapa.objetos;
    for (i = 0; i < 0x20; i++, o++) {
        n = o->bit;
        if (n == 0xFFFF) {
            continue;
        }
        if ((g_objetos_quitados[n >> 3] & (1 << (n & 7))) && n != 0) {
            if (g_partida_cargada != 0 || o->clase == CLASE_JEFE || o->tipo == PERSONAJE_FUENTE) {
                o->estado = OBJETO_FUERA;
                g_ocupacion[o->x][o->y] = 0;
            } else if (o->tipo != PERSONAJE_MUNECO && o->tipo != PERSONAJE_MUNECO_MARRON
                       && o->tipo != PERSONAJE_ZOMBI_GRIS && (o->tipo < PERSONAJE_ESQUELETO_ROJO
                       || o->tipo > PERSONAJE_ESQUELETO_ROJO_HACHA)) {
                o->estado = OBJETO_ANDA;
                o->espera <<= 1;
                o->velocidad_caza >>= 1;
                o->velocidad_paseo >>= 1;
                o->vida >>= 1;
                o->banderas |= BANDERA_FANTASMA;
            }
        }
        if (o->banderas & BANDERA_FANTASMA) {
            o->sangre = SANGRE_AZUL;
        }
    }
}
