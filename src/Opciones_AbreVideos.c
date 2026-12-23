#include "funciones.h"

/* 0x8005CA50: menu de 16 casillas (g_opcion_video) con dos columnas
 * (g_videos_en_salir). En la primera, arriba/abajo saltan a la casilla anterior o
 * siguiente que no tenga su bit en g_videos_sin_ver (salvo con g_videos_todos) y un
 * boton de accion llama a Video_Pone con la casilla; izquierda/derecha
 * cambian de columna (Opciones_DibujaSalir). En la segunda, un boton de accion sale.
 * Si cambia la casilla la redibuja (Opciones_DibujaVideo). Al salir, con audio en
 * streaming, llama a Audio_PreparaVoz. */
void Opciones_AbreVideos(void)
{
    PutDrawEnv(&g_bufer->draw);
    PutDispEnv(&g_bufer->disp);
    Opciones_CargaVideos();
    Opciones_DibujaVideo();
    Pantalla_CambiaBufer();
    Pantalla_CopiaVisible();
    Opciones_DibujaVideo();
    Pantalla_CambiaBufer();
    Pantalla_CopiaVisible();
    g_videos_sale = 0;
    g_videos_en_salir = 0;
    do {
        Mando_Lee();
        if (g_videos_en_salir == 0) {
            if (((g_botones & PADLup) && !(g_botones_antes & PADLup)) ||
                ((g_botones & PADLdown) && !(g_botones_antes & PADLdown))) {
                Sonido_TocaLatido();
                g_videos_en_salir = 1;
                Opciones_DibujaSalir();
                Pantalla_CambiaBufer();
                Pantalla_CopiaVisible();
            } else if ((g_botones & PADLleft) && !(g_botones_antes & PADLleft)) {
                Sonido_TocaLatido();
                do {
                    if (--g_opcion_video < 0) {
                        g_opcion_video = 15;
                    }
                } while ((g_videos_sin_ver & (1 << g_opcion_video)) && g_videos_todos == 0);
            } else if ((g_botones & PADLright) && !(g_botones_antes & PADLright)) {
                Sonido_TocaLatido();
                do {
                    if (++g_opcion_video >= 16) {
                        g_opcion_video = 0;
                    }
                } while ((g_videos_sin_ver & (1 << g_opcion_video)) && g_videos_todos == 0);
            } else if ((g_botones & PAD_FIGURAS) && !(g_botones_antes & PAD_FIGURAS)) {
                Video_Pone(g_opcion_video);
                do {
                    Mando_Lee();
                } while (g_botones & PADselect);
                Opciones_CargaVideos();
                Opciones_DibujaVideo();
                Pantalla_CambiaBufer();
                Pantalla_CopiaVisible();
                g_opcion_video_dibujada = -1;
            }
        } else if (((g_botones & PADLup) && !(g_botones_antes & PADLup)) ||
                   ((g_botones & PADLdown) && !(g_botones_antes & PADLdown))) {
            Sonido_TocaLatido();
            g_videos_en_salir = 0;
            Opciones_DibujaSalir();
            Pantalla_CambiaBufer();
            Pantalla_CopiaVisible();
        } else if ((g_botones & PAD_FIGURAS) && !(g_botones_antes & PAD_FIGURAS)) {
            g_videos_sale = 1;
        }
        if (g_opcion_video_dibujada != g_opcion_video) {
            g_opcion_video_dibujada = g_opcion_video;
            Opciones_DibujaVideo();
            Pantalla_CambiaBufer();
            Pantalla_CopiaVisible();
        }
    } while (g_videos_sale == 0);
    if (g_audio_activo != 0) {
        Audio_PreparaVoz(0, 0x800, g_volumen_musica, g_volumen_musica);
    }
}
