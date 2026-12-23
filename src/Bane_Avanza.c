#include "funciones.h"

/* 0x8006BF78: paso propio de Bane (o), que salta de un sitio a otro: en OBJETO_ANDA, al llegar a su
 * destino (destino_x, destino_y, en pixeles), elige otra casilla al azar (x de 23 a 35, y de 37 a
 * 45) y pasa a OBJETO_ATACA (velocidad = 800); en ese estado, cuando su animacion llega al final
 * (g_personajes_pasos[plantilla][anim] - 15) vuelve a OBJETO_ANDA y llama a Bane_PoneCharco con su
 * casilla. Con g_dejoule_voz, una vez de cada 500 dice algo (Voz_Encola). */
void Bane_Avanza(Objeto *o)
{
    int a;
    int b;

    if (o->estado == OBJETO_ANDA) {
        if (o->x == o->destino_x >> 5 && o->y == o->destino_y >> 5) {
            a = Azar_Entre(0x17, 0x23);
            b = Azar_Entre(0x25, 0x2D);
            o->destino_x = a * 32 + 16;
            o->destino_y = b * 32 + 16;
            o->estado = OBJETO_ATACA;
            o->anim = ANIM_ATACA;
            o->paso = 1;
            o->velocidad = 800;
        }
    } else if (o->estado == OBJETO_ATACA) {
        if (o->paso == g_personajes_pasos[o->plantilla][o->anim] - 15) {
            o->estado = OBJETO_ANDA;
            o->anim = ANIM_ANDA;
            o->paso = 1;
            Bane_PoneCharco(o->x, o->y);
        }
    }
    if (g_dejoule_voz != 0 && rand() % 500 == 1) {
        Voz_Encola(0x20);
        g_dejoule_voz = 0;
    }
}
