#include "funciones.h"

/* 0x8002B92C: si Kain_BuscaCercano devuelve un objeto n (g_mapa.objetos[n - 1]) en OBJETO_ATURDIDO,
 * o que es un preso encadenado o alguien dormido en su cama (byte bajo de tipo) y con estado menor
 * que OBJETO_CAE, Kain lo agarra: aturdido = 50, vida = 0, Kain->agarrado = objeto, estado =
 * KAIN_AGARRA y accion = ACCION_AGARRA. */
void Kain_Agarra(void)
{
    int n;
    Objeto *o;
    unsigned char t;

    n = Kain_BuscaCercano();
    if (n == 0) {
        return;
    }
    t = g_mapa.objetos[n - 1].tipo;
    o = &g_mapa.objetos[n - 1];
    if (o->estado == OBJETO_ATURDIDO
        || (((t >= PERSONAJE_PRESO && t <= PERSONAJE_PRESO_ULTIMO)
             || (t >= PERSONAJE_CAMA && t <= PERSONAJE_CAMA_ULTIMA)) && o->estado < OBJETO_CAE)) {
        o->aturdido = 50;
        o->vida = 0;
        g_kain->agarrado = o;
        g_kain->estado = KAIN_AGARRA;
        g_kain->accion = ACCION_AGARRA;
    }
}
