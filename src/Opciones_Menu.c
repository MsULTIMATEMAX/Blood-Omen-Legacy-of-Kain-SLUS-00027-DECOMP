/* 0x8005B9A8-0x8005BF40: el menu de opciones. */
#include "funciones.h"

/* 0x8005B9A8: menu de opciones (Opciones_CargaMenu y Opciones_DibujaMenu): las OPCION_
 * (OPCION_VIDEOS no se puede elegir en el prologo, con FORMA_PROLOGO). Si se llama en medio de la
 * partida (a0 = 0), al salir restablece el juego: la zona donde estaba o, si se ha cargado una
 * partida (g_partida_cargada), la nueva. */
void Opciones_AbreMenu(unsigned char a0)
{
    if (g_audio_activo != 0) {
        Audio_Pausa();
    }
    Marcador_DibujaFranja();
    PutDrawEnv(&g_bufer->draw);
    PutDispEnv(&g_bufer->disp);
    if (a0 != 0) {
        g_carga_animada = 0;
    } else {
        g_carga_animada = 1;
    }
    Opciones_CargaMenu();
    Opciones_DibujaMenu();
    Pantalla_CambiaBufer();
    Pantalla_CopiaVisible();
    g_carga_animada = 0;
    g_opciones_sale = 0;
    g_opcion = OPCION_PLANO;
    do {
        Mando_Lee();
        if (PULSADO(PADLup) || PULSADO(PADLleft)) {
            Sonido_TocaLatido();
            g_opcion--;
            if (g_kain->forma == FORMA_PROLOGO && g_opcion == OPCION_VIDEOS) {
                g_opcion = OPCION_PLANO;
            } else if (g_opcion < 0) {
                g_opcion = OPCION_SALIR;
            }
        } else if (PULSADO(PADLdown) || PULSADO(PADLright)) {
            Sonido_TocaLatido();
            g_opcion++;
            if (g_kain->forma == FORMA_PROLOGO && g_opcion == OPCION_VIDEOS) {
                g_opcion = OPCION_RESULTADOS;
            } else if (g_opcion > OPCION_SALIR) {
                g_opcion = OPCION_PLANO;
            }
        } else if (PULSADO(PAD_FIGURAS)) {
            Sonido_TocaClic();
            switch (g_opcion) {
            case OPCION_PLANO:
                Plano_Muestra(PLANO_SECCIONES, 0);
                Sonido_TocaClic();
                Opciones_CargaMenu();
                g_opcion_dibujada = -1;
                break;
            case OPCION_VIDEOS:
                Opciones_AbreVideos();
                Sonido_TocaClic();
                Opciones_CargaMenu();
                Sprite_OlvidaPersonajes();
                g_opcion_dibujada = -1;
                break;
            case OPCION_RESULTADOS:
                Resultados_Muestra();
                Sonido_TocaClic();
                Opciones_CargaMenu();
                g_opcion_dibujada = -1;
                break;
            case OPCION_CARGAR:
                if (Partida_MenuCarga() != RESPUESTA_CANCELAR) {
                    g_partida_cargada = 1;
                    g_opciones_sale = 1;
                    g_opcion_dibujada = g_opcion;
                } else {
                    Opciones_CargaMenu();
                    g_opcion_dibujada = -1;
                }
                break;
            case OPCION_BOTONES:
                Opciones_AbreBotones();
                Sonido_TocaClic();
                Opciones_CargaMenu();
                g_opcion_dibujada = -1;
                break;
            case OPCION_VOLUMEN:
                Opciones_AbreVolumen();
                Sonido_TocaClic();
                Opciones_CargaMenu();
                g_opcion_dibujada = -1;
                break;
            case OPCION_CREDITOS:
                Creditos_Muestra(CREDITOS_AUTORES);
                Sonido_TocaClic();
                Opciones_CargaMenu();
                g_opcion_dibujada = -1;
                break;
            case OPCION_SALIR:
                g_opciones_sale = 1;
                break;
            }
        }
        if (g_opcion_dibujada != g_opcion) {
            g_opcion_dibujada = g_opcion;
            Opciones_DibujaMenu();
            Pantalla_CambiaBufer();
            Pantalla_CopiaVisible();
        }
    } while (g_opciones_sale == 0);
    if (a0 == 0) {
        g_vuelve_de = VUELVE_MENU;
        g_carga_animada = 1;
        if (g_partida_cargada == 0) {
            Sprite_CargaKain();
            Pantalla_PreparaFondos();
            Mapa_CargaSeccion(g_num_mapa, g_seccion, CARGA_TEXTURAS, CANCION_SI_CAMBIA);
            Marcador_CargaImagenes(MARCADOR_TODO);
        } else {
            Marcador_Reinicia(0);
        }
        g_marcador_pinta = 2;
        if (g_kain->forma != FORMA_HACHA && g_kain->forma != FORMA_ESPADA_ALMAS && g_kain->forma < FORMA_LOBO) {
            Sprite_LeeConjuro(g_kain->tipo_hechizo);
        }
        if (g_audio_activo != 0) {
            Audio_Reanuda();
        }
        g_carga_animada = 0;
    }
}

/* 0x8005BE60: lee de PILL.BIG la imagen HIOPTION.TIM y la sube a la VRAM en
 * (0x140, 0x100); despues LOOPTION.TIM en (0, 0x100). Las dos de 320x240. */
void Opciones_CargaMenu(void)
{
    Imagen_Lee(&g_imagen_pantalla, "HIOPTION.TIM");
    g_imagen_pantalla.rect.x = 0x140;
    g_imagen_pantalla.rect.y = 0x100;
    g_imagen_pantalla.rect.w = 0x140;
    g_imagen_pantalla.rect.h = 0xF0;
    LoadImage(&g_imagen_pantalla.rect, g_imagen_pantalla.pixeles);
    DrawSync(0);
    Imagen_Lee(&g_imagen_pantalla, "LOOPTION.TIM");
    g_imagen_pantalla.rect.x = 0;
    g_imagen_pantalla.rect.y = 0x100;
    g_imagen_pantalla.rect.w = 0x140;
    g_imagen_pantalla.rect.h = 0xF0;
    LoadImage(&g_imagen_pantalla.rect, g_imagen_pantalla.pixeles);
    DrawSync(0);
}
