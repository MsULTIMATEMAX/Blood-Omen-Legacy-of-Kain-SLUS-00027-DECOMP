#include "funciones.h"

long g_evento_contador1; /* evento de la BIOS para el contador 1, el de las medidas de depuracion */

/* 0x8003CD00: abre y activa el evento del contador 1 y lo programa para que
 * interrumpa cada 2000 unidades. */
void Depura_AbreContador(void)
{
    EnterCriticalSection();
    g_evento_contador1 = OpenEvent(RCntCNT1, EvSpINT, EvMdNOINTR, 0);
    EnableEvent(g_evento_contador1);
    SetRCnt(RCntCNT1, 2000, RCntMdINTR);
    ExitCriticalSection();
}
