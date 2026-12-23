#include "variables.h"

/* 0x80032174: carga la fuente de depuracion de PsyQ en la VRAM (896, 0),
 * abre una ventana de texto de 320x440 y la usa para los mensajes. */
void Depura_CargaFuente(void)
{
    FntLoad(896, 0);
    g_fuente_depuracion = FntOpen(8, 20, 320, 440, 0, 256);
    SetDumpFnt(g_fuente_depuracion);
}
