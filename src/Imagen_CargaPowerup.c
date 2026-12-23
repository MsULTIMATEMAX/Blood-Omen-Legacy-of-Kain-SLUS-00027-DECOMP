#include "funciones.h"

/* 0x8007537C: carga la imagen POWERUP.TIM. Si suena audio en streaming
 * (g_audio_activo) llama antes a Audio_Pausa y despues a Audio_Reanuda. */
void Imagen_CargaPowerup(void)
{
    Pantalla_CopiaVisible();
    if (g_audio_activo != 0) {
        Audio_Pausa();
    }
    Pantalla_MuestraMVP();
    Imagen_Carga(&g_imagen_tim, "POWERUP.TIM", COLORES_8BITS, MEZCLA_MITAD, 0x3C0, 0, 0x80, 0xC8, 0x300, 0xD3);
    Sprite_CargaCartas();
    Depura_CargaFuente();
    if (g_audio_activo != 0) {
        Audio_Reanuda();
    }
}
