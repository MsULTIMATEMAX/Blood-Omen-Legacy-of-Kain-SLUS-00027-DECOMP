#include "funciones.h"

/* 0x8001E1FC: avanza y dibuja la animacion de los tres iconos g_iconos que
 * estan visibles (g_iconos_mueven). Al acabar una secuencia pasa a la siguiente,
 * salvo que este marcada como fija; tras la tercera el icono se oculta. */
void Inventario_AnimaIconos(void)
{
    AnimIcono *e;
    unsigned char *q;
    unsigned char c;
    int i;
    int k;

    e = g_iconos;
    for (i = 0; i < 3; i++, e++) {
        k = e->sec;
        q = e->seq[k];
        if (g_iconos_mueven[i] == 0) {
            continue;
        }
        if (e->paso > e->largo[k]) {
            e->paso = 0;
            if (e->fija[k] == 0) {
                k = ++e->sec;
                if (k >= 3) {
                    g_iconos_mueven[i] = 0;
                    e->fija[1] = 1;
                } else {
                    q = e->seq[k];
                }
            }
        }
        if (g_iconos_mueven[i] != 0) {
            c = q[e->paso];
            Sprite_SubeCuadroSprt(&g_sprite_icono.sprite, c, g_iconos_fichas[i], g_iconos_pixeles[i]);
            Inventario_DibujaIcono(i, c, g_iconos_fichas[i]);
            e->paso++;
        }
    }
}
