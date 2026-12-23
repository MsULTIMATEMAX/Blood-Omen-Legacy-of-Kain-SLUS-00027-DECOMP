#include "funciones.h"

/* 0x8003CD60: arranca el contador 1. */
void Depura_ArrancaContador(void)
{
    StartRCnt(RCntCNT1);
}
