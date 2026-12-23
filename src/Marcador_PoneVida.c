#include "funciones.h"

/* 0x8003A724: si la vida de Kain (vida) ha subido desde g_vida_mostrada (o con g_sangre_negra),
 * suena SONIDO_BLOODUP y pone g_sangre_empieza = 1. Guarda la vida en g_vida_mostrada y su alto de
 * barra (vida * 160 / 400) en g_barra_vida; si pasa del maximo (g_barra_vida_tope - 3), lo recorta
 * y ajusta la vida a ese alto. */
void Marcador_PoneVida(void)
{
    if (g_kain->vida > g_vida_mostrada || g_sangre_negra != 0) {
        g_sangre_empieza = 1;
        Sonido_Toca(SONIDO_BLOODUP, 0x500, g_volumen_voz, g_volumen_voz);
    }
    g_vida_mostrada = g_kain->vida;
    g_barra_vida = (g_kain->vida * 160) / 400;
    if (g_barra_vida > g_barra_vida_tope - 3) {
        g_barra_vida = g_barra_vida_tope - 3;
        g_kain->vida = g_barra_vida * 400 / 160;
        g_vida_mostrada = g_kain->vida;
    }
}
