#include "funciones.h"

/* 0x800705E8: mientras el volumen de voces no sea 0, espera fotograma a
 * fotograma (VSync y Audio_Atiende) a que g_voces_primera alcance a g_voces_ultima.
 * Despues, si suena audio en streaming, llama a Audio_Pausa. */
void Voz_EsperaCola(void)
{
    while (g_voces_primera != g_voces_ultima && g_volumen_voz != 0) {
        VSync(0);
        Audio_Atiende();
    }
    if (g_audio_activo != 0) {
        Audio_Pausa();
    }
}
