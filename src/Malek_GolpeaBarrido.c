#include "funciones.h"

/* 0x80069DA0: golpe de una fila (y, << 16) del efecto e: si Kain esta en esa fila o mas arriba, sin
 * g_destello y con estado menor que KAIN_MUERE, le quita 15 de vida (KAIN_EMPUJADO, empuje = 15,
 * direccion del efecto). Luego, a los objetos de g_mapa.objetos (hasta bit = 0xFFFF) que estan en
 * esa fila (y en pixeles), menos Malek, Objeto_RecibeAtaque con 12/100 o 5/150 al azar y
 * SONIDO_EXPLODE en su casilla. */
void Malek_GolpeaBarrido(long y, Efecto *e)
{
    Objeto *o;
    int fila;

    o = g_mapa.objetos;
    fila = (y >> 16) + 0x20;
    if ((g_kain->py >> 21) <= (fila >> 5) && g_destello == 0 &&
        g_kain->estado < KAIN_MUERE) {
        Sonido_TocaHeridaKain();
        g_kain->vida -= 15;
        Kain_CompruebaVida();
        g_kain->paso = 0;
        g_kain->accion = ACCION_EMPUJADO;
        g_kain->estado = KAIN_EMPUJADO;
        g_kain->empuje = 15;
        g_kain->dir_empuje = e->dir;
        g_kain->golpe = 0;
    }
    for (; o->bit != 0xFFFF; o++) {
        if (o->tipo != PERSONAJE_MALEK && o->py >> 16 == fila) {
            if (Azar_DeTabla() < 50) {
                Objeto_RecibeAtaque(o, CUERPO_TROZOS, 100, 0);
            } else {
                Objeto_RecibeAtaque(o, CUERPO_REVIENTA, 150, 0);
            }
            Sonido_TocaEn(SONIDO_EXPLODE, 0x190, o->x, o->y);
        }
    }
}
