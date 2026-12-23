#include "funciones.h"

/* 0x8006D468: prepara las tarjetas de memoria (secuencia de inicio de libcard). */
void Tarjeta_Inicia(void)
{
    Tarjeta_AbreEventos();
    InitCARD(1);
    StartCARD();
    _bu_init();
}
