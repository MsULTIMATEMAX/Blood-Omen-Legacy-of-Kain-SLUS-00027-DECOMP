#include "variables.h"

/* 0x8002BD54: copia g_camara_x-g_camara_py en g_camara_antes_x-g_camara_antes_py. */
void Camara_GuardaAnterior(void)
{
    g_camara_antes_x = g_camara_x;
    g_camara_antes_y = g_camara_y;
    g_camara_antes_px = g_camara_px;
    g_camara_antes_py = g_camara_py;
}
