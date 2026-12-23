#include "funciones.h"

/* 0x8001D650: bucle de un menu de 4 posiciones de la lista n: con las cuatro direcciones recien
 * pulsadas elige el hueco (pos es su HUECO_ menos 1) y suena Sonido_TocaLatido. Tras cada cambio
 * dibuja dos veces la pantalla (g_inv_modos[1], g_sprite_fondo_lista, Inventario_DibujaLista,
 * Inventario_DibujaMarcoRapida y Inventario_DibujaHuecos). Sale con la X, el cuadrado o start
 * (PADRdown, PADRleft, PADstart); con la X guarda g_lista_elegido[n] en ese hueco de g_rapidas[n]
 * y, si HUECO_CENTRO tenia ese mismo valor, lo vacia (HUECO_VACIO). */
void Inventario_EligeHueco(int sel, int n, int a2)
{
    int pos;
    int pintar;

    pintar = 2;
    pos = sel;
    do {
        Mando_Lee();
        if ((g_botones & PADLup) && !(g_botones_antes & PADLup)) {
            Sonido_TocaLatido();
            pos = 0;
            pintar = 2;
        } else if ((g_botones & PADLright) && !(g_botones_antes & PADLright)) {
            Sonido_TocaLatido();
            pos = 1;
            pintar = 2;
        } else if ((g_botones & PADLdown) && !(g_botones_antes & PADLdown)) {
            Sonido_TocaLatido();
            pos = 2;
            pintar = 2;
        } else if ((g_botones & PADLleft) && !(g_botones_antes & PADLleft)) {
            Sonido_TocaLatido();
            pos = 3;
            pintar = 2;
        }
        if (pintar != 0) {
            pintar--;
            DrawPrim(&g_inv_modos[1]);
            DrawPrim(&g_sprite_fondo_lista);
            Inventario_DibujaLista(n, g_lista_primera[n], a2, sel);
            Inventario_DibujaMarcoRapida(1, 0);
            Inventario_DibujaHuecos(pos, n);
        }
        Inventario_RefrescaPantalla();
    } while (!((g_botones & PADRdown) && !(g_botones_antes & PADRdown)) &&
             !((g_botones & PADRleft) && !(g_botones_antes & PADRleft)) &&
             !((g_botones & PADstart) && !(g_botones_antes & PADstart)));
    if ((g_botones & PADRdown) && !(g_botones_antes & PADRdown)) {
        g_rapidas[n][pos + 1] = g_lista_elegido[n];
        if (g_rapidas[n][HUECO_CENTRO] == g_lista_elegido[n]) {
            g_rapidas[n][HUECO_CENTRO] = HUECO_VACIO;
        }
    }
}
