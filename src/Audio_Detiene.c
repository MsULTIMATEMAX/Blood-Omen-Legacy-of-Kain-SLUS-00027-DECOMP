#include "funciones.h"

/* 0x8005B924: detiene el audio en streaming si sigue sonando. */
void Audio_Detiene(void)
{
    if (g_audio_terminado == 0) {
        Pill_LiberaPrimera(g_audio_peticion);
        SpuSetKey(SPU_OFF, SPU_21CH);
        SpuSetIRQ(SPU_OFF);
        g_audio_carga = 0;
        g_audio_paso = 0;
        g_audio_pide = 0;
        g_audio_parado = 1;
        g_audio_terminado = 1;
        g_voz_en_marcha = 0;
        g_audio_tipo = AUDIO_MUSICA;
    }
}
