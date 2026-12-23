#include "funciones.h"

/* 0x80013FEC: lo que hacen los botones en cada vuelta del juego. Si hay una imagen en pantalla
 * (g_imagen_visible), la cierra: con IMAGEN_VP (Plano_Muestra) vuelve a cargar la paleta, las
 * imagenes de GAM.ALL y el sprite del hechizo de Kain; con IMAGEN_MVP llama a Imagen_CargaPowerup
 * (POWERUP.TIM). Si no, para el boton recien pulsado: L2 (PADL2), el plano (PLANO_ZONA); start, el
 * inventario (Inventario_Abre); PADR1, PADR2 y g_boton_formas, las tres listas rapidas
 * (Inventario_AbreRapida; la tercera, con g_beguile, solo quita ese efecto); y select, las opciones
 * (Opciones_AbreMenu). Casi todos piden que Kain pueda
 * actuar: estado menor que KAIN_MUERTO y distinto de KAIN_HECHIZO y g_teleport_cuenta negativo.
 * Desde FORMA_LOBO, el inventario y las opciones solo sacan AVISO_FORMA (Partida_MuestraAviso). */
void Juego_AtiendeBotones(void)
{
    if (g_imagen_visible == IMAGEN_VP) {
        g_imagen_visible = IMAGEN_NINGUNA;
        DrawSync(0);
        Plano_Muestra(PLANO_IMAGEN, 1);
        Pantalla_PreparaFondos();
        Marcador_CargaImagenes(MARCADOR_TODO);
        Sprite_CargaKain();
        if (g_kain->forma != FORMA_HACHA && g_kain->forma != FORMA_ESPADA_ALMAS && g_kain->forma < FORMA_LOBO) {
            Sprite_LeeConjuro(g_kain->tipo_hechizo);
        }
        if (g_audio_activo != 0) {
            Audio_Reanuda();
        }
    } else if (g_imagen_visible == IMAGEN_MVP) {
        g_imagen_visible = IMAGEN_NINGUNA;
        DrawSync(0);
        Imagen_CargaPowerup();
    } else if (PULSADO(PADL2) && (g_kain->estado == KAIN_ANDA || g_kain->estado == KAIN_QUIETO)
               && g_teleport_cuenta < 0) {
        DrawSync(0);
        Plano_Muestra(PLANO_ZONA, 0);
    } else if (PULSADO(PADstart) && (g_kain->estado == KAIN_ANDA || g_kain->estado == KAIN_QUIETO)
               && g_teleport_cuenta < 0) {
        Sonido_TocaClic();
        if (g_kain->forma < FORMA_LOBO) {
            DrawSync(0);
            Inventario_Abre();
        } else {
            Partida_MuestraAviso(AVISO_FORMA, AVISA_SIN_PREGUNTAR);
        }
    } else if (PULSADO(PADR1) && g_kain->forma < FORMA_LOBO
               && (g_hechizo_propio[g_hechizo] != CONJURO_PROPIO
                   || (g_efecto_kain->estado == MARCHA_NO && g_rayos_cuenta == 0))
               && g_repel < 0x500 && g_kain->estado < KAIN_MUERTO && g_kain->estado != KAIN_HECHIZO
               && g_rapidas_hay[RAPIDA_HECHIZOS] != 0 && g_teleport_cuenta < 0) {
        DrawSync(0);
        Inventario_AbreRapida(RAPIDA_HECHIZOS);
    } else if (PULSADO(PADR2) && g_kain->forma < FORMA_LOBO
               && (g_hechizo_propio[g_hechizo] != CONJURO_PROPIO
                   || (g_efecto_kain->estado == MARCHA_NO && g_rayos_cuenta == 0))
               && g_repel < 0x500 && g_kain->estado < KAIN_MUERTO && g_kain->estado != KAIN_HECHIZO
               && g_rapidas_hay[RAPIDA_OBJETOS] != 0 && g_teleport_cuenta < 0) {
        DrawSync(0);
        Inventario_AbreRapida(RAPIDA_OBJETOS);
    } else if (PULSADO(g_boton_formas) && g_kain->forma != FORMA_MURCIELAGO && g_rapidas_hay[RAPIDA_FORMAS] != 0
               && (g_kain->forma != FORMA_PROLOGO && g_kain->forma != FORMA_POSEIDO)
               && g_kain->estado < KAIN_MUERTO && g_kain->estado != KAIN_HECHIZO && g_teleport_cuenta < 0) {
        if (g_audio_activo != 0) {
            Audio_Pausa();
        }
        DrawSync(0);
        if (g_beguile != 0) {
            g_beguile = 0;
            g_formas_gastan &= ~GASTA_DISFRAZ;
            if (g_audio_activo != 0) {
                Audio_Reanuda();
            }
        } else if (g_kain->forma < FORMA_LOBO) {
            Inventario_AbreRapida(RAPIDA_FORMAS);
        } else {
            Kain_CambiaForma(g_kain->forma);
        }
    } else if (PULSADO(PADselect) && g_kain->estado < KAIN_MUERTO && g_kain->estado != KAIN_HECHIZO
               && g_teleport_cuenta < 0) {
        Sonido_TocaClic();
        if (g_kain->forma >= FORMA_LOBO) {
            Partida_MuestraAviso(AVISO_FORMA, AVISA_SIN_PREGUNTAR);
        } else {
            DrawSync(0);
            Opciones_AbreMenu(0);
        }
    }
}
