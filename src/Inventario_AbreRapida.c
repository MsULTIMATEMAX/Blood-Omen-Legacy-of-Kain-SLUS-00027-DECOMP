#include "funciones.h"

/* Forma de Kain de cada hueco de la lista rapida de formas, por DA_FORMA_ */
unsigned char g_rapidas_formas[5] = {
    FORMA_ESPADA,
    FORMA_MURCIELAGO,
    FORMA_LOBO,
    FORMA_DISFRAZ,
    FORMA_NIEBLA
};

/* 0x8003DF84: abre la cruz de 5 objetos de la lista n (RAPIDA_; g_rapidas; la dibujan
 * Inventario_DibujaMarcoRapida y Inventario_DibujaRapida) y espera a que se pulse la X (PADRdown).
 * Cada direccion elige una casilla que no este vacia (HUECO_VACIO) desde el centro, y la contraria
 * vuelve al centro. Con RAPIDA_FORMAS, las de los lados y la de abajo piden Kain->energia, y la de
 * arriba g_puede_volar y g_mapa.interior = 0. Al salir:
 * - RAPIDA_HECHIZOS y RAPIDA_OBJETOS: el objeto elegido pasa a g_hechizo y se carga
 *   (Inventario_SubeRapida, Marcador_DibujaElegido y Hechizo_Elige).
 * - RAPIDA_FORMAS: el centro deja la ropa normal (Sprite_LeeConjuro); las demas cambian de forma
 *   (Kain_CambiaForma), salvo la de abajo (DA_FORMA_DISFRAZ) con g_beguile_hay, que solo pone
 *   g_beguile y GASTA_DISFRAZ. */
void Inventario_AbreRapida(int n)
{
    int dibuja = 2;
    unsigned char fin = 0;
    int cambia = 0;
    signed char k;

    if (g_rapidas[n][HUECO_CENTRO] == HUECO_VACIO) {
        g_rapidas_elegida[n] = HUECO_ARRIBA;
    } else {
        g_rapidas_elegida[n] = HUECO_CENTRO;
    }
    Pantalla_CopiaVisible();
    if (g_audio_activo != 0) {
        Audio_Pausa();
    }
    Inventario_CargaRapida(n);
    do {
        Mando_Lee();
        if (g_rapidas_elegida[n] == HUECO_CENTRO) {
            if (PULSADO(PADLleft) && (g_kain->energia != 0 || n != RAPIDA_FORMAS)) {
                Sonido_TocaLatido();
                dibuja = 2;
                k = HUECO_IZQUIERDA;
                if (g_rapidas[n][k] != HUECO_VACIO) {
                    g_rapidas_elegida[n] = k;
                }
            } else if (PULSADO(PADLright) && (g_kain->energia != 0 || n != RAPIDA_FORMAS)) {
                Sonido_TocaLatido();
                dibuja = 2;
                k = HUECO_DERECHA;
                if (g_rapidas[n][k] != HUECO_VACIO) {
                    g_rapidas_elegida[n] = k;
                }
            } else if (PULSADO(PADLup) && ((g_puede_volar != 0 && g_mapa.interior == 0) || n != RAPIDA_FORMAS)) {
                Sonido_TocaLatido();
                dibuja = 2;
                k = HUECO_ARRIBA;
                if (g_rapidas[n][k] != HUECO_VACIO) {
                    g_rapidas_elegida[n] = k;
                }
            } else if (PULSADO(PADLdown) && (g_kain->energia != 0 || n != RAPIDA_FORMAS)) {
                Sonido_TocaLatido();
                dibuja = 2;
                k = HUECO_ABAJO;
                if (g_rapidas[n][k] != HUECO_VACIO) {
                    g_rapidas_elegida[n] = k;
                }
            }
        } else if (PULSADO(PADLleft) && g_rapidas_elegida[n] == HUECO_DERECHA) {
            Sonido_TocaLatido();
            dibuja = 2;
            g_rapidas_elegida[n] = HUECO_CENTRO;
        } else if (PULSADO(PADLright) && g_rapidas_elegida[n] == HUECO_IZQUIERDA) {
            Sonido_TocaLatido();
            dibuja = 2;
            g_rapidas_elegida[n] = HUECO_CENTRO;
        } else if (PULSADO(PADLup) && g_rapidas_elegida[n] == HUECO_ABAJO) {
            Sonido_TocaLatido();
            dibuja = 2;
            g_rapidas_elegida[n] = HUECO_CENTRO;
        } else if (PULSADO(PADLdown) && g_rapidas_elegida[n] == HUECO_ARRIBA) {
            Sonido_TocaLatido();
            dibuja = 2;
            g_rapidas_elegida[n] = HUECO_CENTRO;
        }
        if (PULSADO(PADRdown) && dibuja == 0) {
            fin = 1;
        }
        if (dibuja != 0 && !fin) {
            dibuja--;
            g_bufer->draw.tpage = g_marcador_paginas[2];
            PutDrawEnv(&g_bufer->draw);
            Inventario_DibujaMarcoRapida(0, 0);
            Inventario_DibujaRapida(n);
        }
        if (!fin) {
            Pantalla_CambiaBufer();
            Pantalla_CopiaVisible();
        }
    } while (!fin);
    if (g_rapidas[n][g_rapidas_elegida[n]] != HUECO_VACIO) {
        if (n != RAPIDA_FORMAS) {
            g_hechizo_gasta = n;
            if (g_hechizo != g_rapidas[n][g_rapidas_elegida[n]]) {
                Inventario_SubeRapida(g_hechizo_gasta);
                g_hechizo = g_rapidas[n][g_rapidas_elegida[n]];
                Marcador_DibujaElegido();
                Hechizo_Elige();
            }
        } else {
            if (g_rapidas_elegida[RAPIDA_FORMAS] != HUECO_CENTRO) {
                if (g_rapidas_elegida[RAPIDA_FORMAS] == HUECO_ABAJO && g_beguile_hay != 0) {
                    g_beguile = 1;
                    g_formas_gastan |= GASTA_DISFRAZ;
                } else {
                    cambia = 1;
                    Efecto_QuitaDeKain();
                    Kain_CambiaForma(g_rapidas_formas[g_rapidas_elegida[n]]);
                    g_beguile = 0;
                }
            } else if (g_kain->forma != FORMA_HACHA && g_kain->forma != FORMA_ESPADA_ALMAS) {
                Sprite_LeeConjuro(g_kain->tipo_hechizo);
            }
        }
    }
    if (g_audio_activo != 0 && !cambia) {
        Audio_Reanuda();
    }
}
