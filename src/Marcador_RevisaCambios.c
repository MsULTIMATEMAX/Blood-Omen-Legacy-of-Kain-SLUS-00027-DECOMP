#include "funciones.h"

/* 0x8003A1E4: revisa que partes del marcador han cambiado (lo llama Marcador_Atiende). Compara los
 * valores de Kain (vida, vida_max, energia, energia_max) y otros con su copia ya dibujada y llama a
 * la funcion que actualiza cada parte (Marcador_PoneVida, Marcador_PoneVidaMax,
 * Marcador_PoneEnergia, Marcador_PoneEnergiaMax, ...). Marca en g_marcador_cambios CAMBIO_SANGRE,
 * CAMBIO_SALPICADURA y CAMBIO_ENERGIA_MAX segun g_parte_anima[1], g_parte_anima[2] y
 * g_parte_anima[3 + tramo], y si queda algo por dibujar pone g_marcador_pinta = 2. */
void Marcador_RevisaCambios(void)
{
    unsigned char c;

    if (g_kain->golpe != 0) {
        Marcador_SigueGolpes();
    } else {
        g_golpes_vaiven = 0;
        if (g_parte_paso[PARTE_GOLPES] != 0) {
            g_parte_paso[PARTE_GOLPES]--;
        } else {
            g_parte_anima[PARTE_GOLPES] = 0;
        }
    }
    if (g_parte_anima[PARTE_GOLPES] != 0) {
        g_marcador_pinta = 2;
    }
    if (g_sangre_empieza != 0) {
        Marcador_EmpiezaSangre();
    }
    if (g_parte_anima[PARTE_SANGRE] != 0) {
        g_marcador_cambios |= CAMBIO_SANGRE;
    }
    c = g_parte_anima[PARTE_SALPICADURA];
    if (c != 0) {
        g_marcador_cambios |= CAMBIO_SALPICADURA;
    }
    if (g_kain->vida != g_vida_mostrada && c == 0) {
        Marcador_PoneVida();
    }
    if (g_kain->vida_max != g_vida_max_mostrada) {
        Marcador_PoneVidaMax();
    }
    if (g_kain->energia != g_energia_mostrada) {
        Marcador_PoneEnergia();
    }
    if (g_kain->energia_max != g_energia_max_mostrada) {
        Marcador_PoneEnergiaMax();
    }
    if (g_barra_vida != g_barra_vida_hecha) {
        Marcador_MueveVida();
    } else {
        g_sangre_llega = 0;
    }
    if (g_barra_vida_max > g_barra_vida_max_hecha && g_parte_anima[PARTE_SANGRE] == 0
        && g_parte_anima[PARTE_SALPICADURA] == 0) {
        Marcador_SubeVidaMax();
    }
    if (g_barra_energia != g_barra_energia_hecha && g_parte_anima[PARTE_TRAMO + g_tramo_energia] == 0) {
        Marcador_MueveEnergia();
    }
    if (g_barra_energia_max > g_barra_energia_max_hecha) {
        Marcador_SubeEnergiaMax();
    }
    if (g_parte_anima[PARTE_TRAMO + g_tramo_energia] != 0) {
        g_marcador_cambios |= CAMBIO_ENERGIA_MAX;
    }
    if (g_marcador_cambios != 0 || g_marcador_reloj != 0) {
        g_marcador_pinta = 2;
    }
}
