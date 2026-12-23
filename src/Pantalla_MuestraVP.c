#include "funciones.h"

/* 0x80041878: muestra la imagen VPxxxx.TIM, con las 4 ultimas cifras de g_imagen_vp, en la VRAM en
 * (0, 0), 480x240. Si hay audio en streaming (g_imagen_voz y g_volumen_voz) lo empieza con
 * Audio_Empieza. Espera hasta que haya g_boton_nuevo o se pulse la X (PADRdown), para el audio
 * (Audio_Detiene) y llama a Pantalla_Borra. */
void Pantalla_MuestraVP(void)
{
    char nombre[80] = "VP00000.TIM";
    int a;
    int b;
    int c;
    int d;

    a = (g_imagen_vp % 10000 / 1000);
    nombre[3] = a + '0';
    b = (g_imagen_vp % 1000 / 100);
    nombre[4] = b + '0';
    c = (g_imagen_vp % 100 / 10);
    nombre[5] = c + '0';
    d = (g_imagen_vp % 10);
    nombre[6] = d + '0';
    Imagen_Lee(&g_imagen_pantalla, nombre);
    PutDispEnv(&g_pantalla_24);
    g_imagen_pantalla.rect.x = 0;
    g_imagen_pantalla.rect.y = 0;
    g_imagen_pantalla.rect.w = 480;
    g_imagen_pantalla.rect.h = 240;
    LoadImage(&g_imagen_pantalla.rect, g_imagen_pantalla.pixeles);
    DrawSync(0);
    if (g_imagen_voz != 0 && g_volumen_voz != 0) {
        Audio_Empieza(g_imagen_voz, AUDIO_VOZ);
    } else {
        g_imagen_voz = 0;
    }
    do {
        Mando_Lee();
        if (g_imagen_voz != 0) {
            if (g_audio_terminado == 0) {
                Audio_Rellena();
            }
            VSync(0);
        }
    } while (g_boton_nuevo == 0 && (!(g_botones & PADRdown) || (g_botones_antes & PADRdown)));
    if (g_imagen_voz != 0 && g_audio_terminado == 0) {
        Audio_Detiene();
    }
    g_imagen_voz = 0;
    Pantalla_Borra();
}
