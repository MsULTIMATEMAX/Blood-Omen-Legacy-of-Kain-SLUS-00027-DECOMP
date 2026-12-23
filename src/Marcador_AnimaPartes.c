#include "funciones.h"

/* 0x8003AB70: recorre las 11 entradas activas de g_parte_anima (las de indice 3
 * en adelante usan las tablas de la 3). Si el valor de g_parte_orden[k] en la
 * posicion g_parte_paso[i] cambio respecto a g_parte_dibujado[i], llama a
 * Sprite_SubeCuadroSprt, dibuja g_marcador_modos[1] y una funcion distinta
 * segun k. Desde la entrada 1 avanza g_parte_paso[i] y, al pasar de
 * g_parte_fin[i], la apaga y pone g_sangre_negra a 0. */
void Marcador_AnimaPartes(void)
{
    int i;
    int k;

    for (i = 0; i < 11; i++) {
        if (g_parte_anima[i] == 0) {
            continue;
        }
        k = i;
        if (i >= 4) {
            k = 3;
        }
        if (g_parte_orden[k][g_parte_paso[i]] != g_parte_orden[k][g_parte_dibujado[i]]) {
            Sprite_SubeCuadroSprt(g_parte_sprite[k], g_parte_orden[k][g_parte_paso[i]], g_parte_fichas[k],
                                  g_parte_pixeles[k]);
            DrawPrim(&g_marcador_modos[1]);
            switch (k) {
            case 0:
                Marcador_DibujaGolpes();
                break;
            case 1:
                Marcador_TineSangre();
                Marcador_PreparaSangre();
                Marcador_DibujaSangre();
                DrawPrim(&g_marcador_modos[2]);
                Marcador_DibujaTapa();
                break;
            case 2:
                Marcador_DibujaSalpicadura();
                break;
            case 3:
                DrawPrim(&g_marcador_modos[1]);
                Marcador_DibujaTramo();
                break;
            }
        }
        if (i != 0) {
            g_parte_dibujado[i] = g_parte_paso[i];
            g_parte_paso[i]++;
            if (g_parte_paso[i] > g_parte_fin[i]) {
                g_parte_paso[i] = 0;
                g_parte_anima[i] = 0;
                g_sangre_negra = 0;
            }
        }
    }
}
