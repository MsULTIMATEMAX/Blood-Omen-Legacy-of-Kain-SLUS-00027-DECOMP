#include "funciones.h"

/* 0x80049374: Kain empieza a cambiar a la forma n (de FORMA_LOBO a FORMA_DISFRAZ; Sprite_LeeForma)
 * o a dejar la que tiene (forma). Suena SONIDO_TELE, pone los datos de su sprite (g_forma_sprite) y
 * lo carga con Sprite_CargaForma. Si ya tiene una de esas formas, la deja: KAIN_DE_LOBO a
 * KAIN_DE_DISFRAZ, quita su bit de g_formas_gastan y empieza por el ultimo cuadro de
 * g_cambio_cuadros. Si no, la toma: KAIN_A_LOBO a KAIN_A_DISFRAZ, pone su bit, empieza por el
 * primer cuadro y guarda en g_armadura_antes y g_forma_antes lo que tenia. No hace nada si ya esta
 * cambiando. */
void Kain_CambiaForma(int n)
{
    Sonido_TocaEn(SONIDO_TELE, 0x400, g_kain->x, g_kain->y);
    g_cuerpo_espera = 0;
    g_repel = 0;
    g_stoptime = 0;
    g_kain->dano_suelo = 0;
    g_forma_dir = g_kain->dir;
    g_forma_anim = g_kain->anim;
    g_rastro_copias = 0;
    g_kain->espera_cuenta = 0;
    if (g_kain->estado >= KAIN_CAMBIA && g_kain->estado <= KAIN_DE_DISFRAZ) {
        return;
    }
    g_kain->dir = g_kain->anim = DIR_ABAJO;
    g_kain_sujeto = 0;
    g_kain->fichas = g_forma_sprite->fichas;
    g_kain->pixeles = g_forma_sprite->pixeles;
    if (g_kain->forma >= FORMA_LOBO && g_kain->forma < FORMA_PROLOGO) {
        g_kain->armadura = g_armadura_antes;
    }
    Sprite_CargaForma(n);
    g_kain->paso = 0;
    if (g_kain->forma >= FORMA_LOBO && g_kain->forma < FORMA_PROLOGO) {
        switch (g_kain->forma) {
        case FORMA_LOBO:
            g_kain->estado = KAIN_DE_LOBO;
            g_formas_gastan &= ~GASTA_LOBO;
            break;
        case FORMA_NIEBLA:
            g_kain->estado = KAIN_DE_NIEBLA;
            g_formas_gastan &= ~GASTA_NIEBLA;
            break;
        case FORMA_MURCIELAGO:
            g_kain->estado = KAIN_DE_MURCIELAGO;
            g_volando = 0;
            break;
        case FORMA_DISFRAZ:
            g_kain->estado = KAIN_DE_DISFRAZ;
            g_formas_gastan &= ~GASTA_DISFRAZ;
            break;
        }
        g_kain->velocidad_normal = g_kain->velocidad = 0x21C;
        g_kain->cuadro = g_cambio_cuadros[g_kain->forma - 4][g_cambio_pasos[g_kain->forma - 4] - 1] - 1;
    } else {
        switch (n) {
        case FORMA_LOBO:
            g_kain->estado = KAIN_A_LOBO;
            g_kain->velocidad_normal = g_kain->velocidad = 0x438;
            g_formas_gastan |= GASTA_LOBO;
            break;
        case FORMA_NIEBLA:
            g_kain->estado = KAIN_A_NIEBLA;
            g_kain->velocidad_normal = g_kain->velocidad = 0x1A4;
            g_formas_gastan |= GASTA_NIEBLA;
            break;
        case FORMA_MURCIELAGO:
            Kain_PreparaMurcielagos();
            g_kain->estado = KAIN_A_MURCIELAGO;
            break;
        case FORMA_DISFRAZ:
            g_kain->estado = KAIN_A_DISFRAZ;
            g_formas_gastan |= GASTA_DISFRAZ;
            break;
        }
        g_kain->cuadro = g_cambio_cuadros[n - 4][g_kain->paso] - 1;
        g_armadura_antes = g_kain->armadura;
        if (g_vuelo_pilares == 0 && g_vuelo_mapa5 == 0) {
            g_forma_antes = g_kain->forma;
        }
        g_kain->armadura = ARMADURA_HIERRO;
        g_armadura_espectral = 0;
    }
}
