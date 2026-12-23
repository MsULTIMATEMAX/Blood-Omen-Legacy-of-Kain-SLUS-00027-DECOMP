/* 0x80089FF0-0x8008A0F0: por donde va una zona que sale despedida, que son solo datos. No se sabe en
 * que archivo del original estaban. */
#include "funciones.h"

/* En pixeles, uno por paso (Zona_Dibuja). Con VUELA_DERECHA, la x cambia de signo */
long g_despedida_x[32] = {
    0, -1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -11, -12, -13, -14, -15,
    -16, -17, -18, -19, -20, -21, -22, -23, -24, -25, -26, -27, -28, -29, -30, -30
};

/* Cae 16 pixeles y rebota dos veces: en los pasos 14, 26 y 30 suena el golpe */
long g_despedida_y[32] = {
    0, 0, 1, 1, 2, 3, 4, 5, 6, 7, 8, 10, 11, 13, 16, 14,
    13, 12, 11, 10, 10, 10, 11, 12, 13, 15, 16, 14, 14, 14, 16, 16
};
