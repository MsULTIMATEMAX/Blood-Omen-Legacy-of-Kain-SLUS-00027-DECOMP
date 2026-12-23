#include "funciones.h"

/* 0x800369CC: un paso de la sacudida de pantalla. g_sacude_valor es un valor al azar (Azar_Entre)
 * entre g_sacude_tabla[n] y g_sacude_tabla[n] (n = g_sacude_paso); g_sacude_cuenta cuenta los pasos
 * (al empezar suena SONIDO_EXPLODE) y pasa al tramo siguiente cuando supera g_sacude_tabla[n] * 5
 * (en el tramo 5 suena SONIDO_KLAUGH). Despues del tramo 6 lo pone todo a 0. Suma o resta
 * g_sacude_valor al azar a g_camara_px y g_camara_py. */
void Camara_Sacude(void)
{
    int lo;
    int hi;
    int c;

    lo = g_sacude_tabla[g_sacude_paso];
    if (g_sacude_tabla[g_sacude_paso + 1] < lo) {
        lo = g_sacude_tabla[g_sacude_paso + 1];
    }
    hi = g_sacude_tabla[g_sacude_paso];
    if (hi < g_sacude_tabla[g_sacude_paso + 1]) {
        hi = g_sacude_tabla[g_sacude_paso + 1];
    }
    g_sacude_valor = Azar_Entre(lo, hi);
    c = g_sacude_cuenta++;
    if (c == 0) {
        Sonido_Toca(SONIDO_EXPLODE, 0x200, g_volumen_voz, g_volumen_voz);
    }
    if (g_sacude_tabla[g_sacude_paso] * 5 < g_sacude_cuenta) {
        g_sacude_cuenta = 0;
        g_sacude_paso++;
    }
    if (g_sacude_cuenta == 0 && g_sacude_paso == 5) {
        Sonido_Toca(SONIDO_KLAUGH, 0x400, g_volumen_voz, g_volumen_voz);
    }
    if (g_sacude_paso >= 7) {
        g_sacude_valor = 0;
        g_sacude_cuenta = 0;
        g_sacude_paso = 0;
        g_sacude = 0;
    }
    if (rand() & 1) {
        if (rand() & 1) {
            g_camara_px += g_sacude_valor;
            g_camara_py += g_sacude_valor;
        } else {
            g_camara_px -= g_sacude_valor;
            g_camara_py += g_sacude_valor;
        }
    } else {
        if (rand() & 1) {
            g_camara_px += g_sacude_valor;
            g_camara_py -= g_sacude_valor;
        } else {
            g_camara_px -= g_sacude_valor;
            g_camara_py -= g_sacude_valor;
        }
    }
}
