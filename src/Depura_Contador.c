/* 0x8003CD84-0x8003D190: medidas de tiempo con el contador 1 de la consola, y el texto de
 * depuracion. */
#include "funciones.h"

short g_contador1_fin; /* ultima lectura del contador 1 al acabar de medir */

/* 0x8003CD84: lee el contador 1, lo para y devuelve el valor leido. */
short Depura_DevuelveContador(void)
{
    g_contador1_fin = GetRCnt(RCntCNT1);
    StopRCnt(RCntCNT1);
    return g_contador1_fin;
}

/* 0x8003CDBC: texto de depuracion (FntPrint en la ventana g_fuente_depuracion):
 * cuadros por segundo segun las lineas contadas (g_contador1_lineas, que suma
 * en g_contador1_total), mapa y seccion, casilla de Kain y hora del juego
 * (g_hora cuenta cuartos de hora desde mediodia). Si la partida guardada es de
 * otra version, tambien las dos versiones. Al final pone a cero el contador 1. */
void Depura_MuestraEstado(void)
{
    unsigned char horas[24] = { 12, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11 };
    unsigned char hora;
    int mitad = 'a';

    g_contador1_total += g_contador1_lineas;
    if (g_contador1_lineas != 0) {
        FntPrint(g_fuente_depuracion, "%3d fps\n", 0x3DE0 / g_contador1_lineas);
    }
    hora = g_hora / 4;
    if (hora < 12) {
        mitad = 'p';
    }
    FntPrint(g_fuente_depuracion, "M=%d S=%d\n", g_num_mapa, g_seccion);
    FntPrint(g_fuente_depuracion, "%d,%d\n", g_kain->x, g_kain->y);
    FntPrint(g_fuente_depuracion, "%d %cm\n", horas[hora], mitad);
    if (g_partida_otra_version != 0) {
        FntPrint(g_fuente_depuracion, "*** Mem Card Load Error ***\n");
        FntPrint(g_fuente_depuracion, "Current Save Version: %d\n", g_partida_version);
        FntPrint(g_fuente_depuracion, "Load Version: %d\n", g_partida_version_leida);
    }
    FntFlush(g_fuente_depuracion);
    ResetRCnt(RCntCNT1);
}

/* 0x8003CFF0: guarda el valor del contador 1. */
void Depura_GuardaContador(void)
{
    g_contador1_lineas = GetRCnt(RCntCNT1);
}

/* 0x8003D01C: pone a cero el contador 1. */
void Depura_BorraContador(void)
{
    ResetRCnt(RCntCNT1);
}

/* 0x8003D040: lee el contador 1 y lo para. */
void Depura_ParaContador(void)
{
    g_contador1_fin = GetRCnt(RCntCNT1);
    StopRCnt(RCntCNT1);
}

/* 0x8003D074: mide cuanto tarda memset: borra 10 veces 100001 bytes de
 * g_bufer_medida con el contador 1 en marcha y guarda dos lecturas del contador
 * (g_contador1_lineas y g_contador1_fin). `t` es una variable local de 24 bytes que el
 * original rellena a medias y no usa (R36): su tipo real no se conoce. */
void Depura_MideMemset(void)
{
    short t[12];
    int i;

    ResetRCnt(RCntCNT1);
    t[0] = 10000;
    t[1] = 10000;
    for (i = 0; i < 10; i++) {
        memset(g_bufer_medida, 0, 100001);
    }
    g_contador1_lineas = GetRCnt(RCntCNT1);
    g_contador1_fin = GetRCnt(RCntCNT1);
    StopRCnt(RCntCNT1);
}

/* 0x8003D104: como Depura_MideMemset, pero mide Memoria_Borra en vez de memset. */
void Depura_MideBorra(void)
{
    short t[12];
    int i;

    ResetRCnt(RCntCNT1);
    t[0] = 10000;
    t[1] = 10000;
    for (i = 0; i < 10; i++) {
        Memoria_Borra(g_bufer_medida, 100001);
    }
    g_contador1_lineas = GetRCnt(RCntCNT1);
    g_contador1_fin = GetRCnt(RCntCNT1);
    StopRCnt(RCntCNT1);
}
