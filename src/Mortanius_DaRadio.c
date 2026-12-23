#include "variables.h"

/* 0x8006B7E8: segun la distancia en casillas entre (x0, y0) y (x1, y1) (la mayor
 * de las dos), descuenta mas o menos de g_mortanius_copia_espera (15 pegados; 12, 10, 8 y 5
 * hasta 5 casillas; nada desde 6) y devuelve de 1 (cerca) a 4 (8 casillas o
 * mas). */
int Mortanius_DaRadio(int x0, int y0, int x1, int y1)
{
    switch (MAX(abs(x0 - x1), abs(y0 - y1))) {
    case 0:
        g_mortanius_copia_espera += 0xF1;
        return 1;
    case 1:
        g_mortanius_copia_espera += 0xF4;
        return 1;
    case 2:
        g_mortanius_copia_espera += 0xF6;
        return 1;
    case 3:
    case 4:
        g_mortanius_copia_espera += 0xF8;
        return 2;
    case 5:
        g_mortanius_copia_espera += 0xFB;
        return 2;
    case 6:
    case 7:
        return 3;
    default:
        return 4;
    }
}
