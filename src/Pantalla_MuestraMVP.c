#include "funciones.h"

/* 0x80075488: como Pantalla_MuestraVP, pero con "MVP0xxxx.TIM": lo carga con Imagen_Carga en
 * (0x340, 0) (187x167), aplica su pagina de textura, dibuja g_sprite_mvp y espera a que haya
 * g_boton_nuevo o se pulse la X (PADRdown), con el audio en streaming si lo hay. */
void Pantalla_MuestraMVP(void)
{
    char nombre[80] = "MVP00000.TIM";
    int a;
    int b;
    int c;
    int d;

    a = (g_imagen_vp % 10000 / 1000);
    nombre[4] = a + '0';
    b = (g_imagen_vp % 1000 / 100);
    nombre[5] = b + '0';
    c = (g_imagen_vp % 100 / 10);
    nombre[6] = c + '0';
    d = (g_imagen_vp % 10);
    nombre[7] = d + '0';
    Imagen_Carga(&g_imagen_tim, nombre, COLORES_16BITS, MEZCLA_MITAD, 0x340, 0, 0xBB, 0xA7, 0, 0xFF);
    g_bufer->draw.tpage = GetTPage(COLORES_16BITS, MEZCLA_MITAD, 0x340, 0);
    PutDrawEnv(&g_bufer->draw);
    DrawPrim(&g_sprite_mvp);
    Pantalla_CambiaBufer();
    Pantalla_CopiaVisible();
    PutDrawEnv(&g_bufer->mapa.draw2);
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
    if (g_imagen_voz != 0) {
        Audio_Detiene();
    }
    g_imagen_voz = 0;
}
