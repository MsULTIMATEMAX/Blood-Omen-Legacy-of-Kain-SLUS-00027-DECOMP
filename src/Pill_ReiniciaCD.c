#include "funciones.h"

/* 0x8005A5DC: reinicia el CD: quita los avisos, reinicia la libreria y vuelve
 * a poner los avisos de PILL.BIG (Pill_AvisoOrden y Pill_AvisoSector). */
void Pill_ReiniciaCD(void)
{
    CdSyncCallback(0);
    CdReadyCallback(0);
    ResetCallback();
    CdInit();
    CdSync(0, 0);
    CdSyncCallback(Pill_AvisoOrden);
    CdReadyCallback(Pill_AvisoSector);
}
