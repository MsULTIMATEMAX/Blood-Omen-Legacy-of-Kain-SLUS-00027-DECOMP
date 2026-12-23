#include "funciones.h"

/* 0x80013D18: resta vida (energia) a Kain segun los bits de g_formas_gastan: con GASTA_NIEBLA en
 * cada llamada (salvo sobre CASILLA_RECHAZA), con GASTA_DISFRAZ cada 4 y con GASTA_LOBO cada 8 (si
 * no tiene salto). Al llegar a 0 para el audio en streaming (Audio_Pausa), llama a
 * Hechizo_ApagaTodos y a Kain_CambiaForma (FORMA_NIEBLA, FORMA_DISFRAZ si no hay g_beguile, o
 * FORMA_LOBO). Cada 10 llamadas sin bits recupera regeneracion + 1 hasta energia_max; si con eso
 * pasa del limite g_hechizo_coste[g_hechizo], llama a Marcador_DibujaElegido. */
void Kain_GastaEnergia(int t)
{
    int casilla;
    unsigned char bajo;

    casilla = g_mapa.tipos[g_kain->x][g_kain->y];
    bajo = 0;
    if (g_formas_gastan & GASTA_NIEBLA) {
        if (--g_kain->energia <= 0 && casilla != CASILLA_RECHAZA) {
            if (g_audio_activo != 0) {
                Audio_Pausa();
            }
            Hechizo_ApagaTodos();
            Kain_CambiaForma(FORMA_NIEBLA);
        }
    } else if ((t & 3) == 0 && (g_formas_gastan & GASTA_DISFRAZ)) {
        if (--g_kain->energia <= 0) {
            if (g_audio_activo != 0) {
                Audio_Pausa();
            }
            if (g_beguile == 0) {
                Kain_CambiaForma(FORMA_DISFRAZ);
            }
            Hechizo_ApagaTodos();
        }
    } else if ((t & 7) == 0 && (g_formas_gastan & GASTA_LOBO)) {
        if (--g_kain->energia <= 0 && g_kain->salto == 0) {
            if (g_audio_activo != 0) {
                Audio_Pausa();
            }
            Kain_CambiaForma(FORMA_LOBO);
            Hechizo_ApagaTodos();
        }
    }
    if (g_hechizo >= 0) {
        bajo = g_kain->energia < g_hechizo_coste[g_hechizo];
    }
    if (t % 10 == 0 && g_formas_gastan == 0 && g_kain->energia < g_kain->energia_max) {
        g_kain->energia += g_kain->regeneracion + 1;
    }
    if (bajo && g_kain->energia >= g_hechizo_coste[g_hechizo]) {
        Marcador_DibujaElegido();
    }
}
