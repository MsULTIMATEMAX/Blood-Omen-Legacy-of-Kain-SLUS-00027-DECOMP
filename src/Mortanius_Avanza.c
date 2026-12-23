#include "funciones.h"

/* 0x8006AF38: dirige a Mortanius (g_mortanius_objeto, en MODO_ACECHA y con sus tres velocidades a
 * 0). En la fase 0 llama a Mortanius_CuentaAyudantes y despues a Mortanius_LlamaPrimeros (con
 * g_mortanius_primeros) o, con menos de 4 en g_mortanius_vivos, g_mortanius_quedan y sin estar en
 * OBJETO_ATACA2, a Mortanius_LlamaMas; cuando los dos de g_mortanius_ayudantes llegan a
 * OBJETO_FUERA pasa a la fase 1, en la que llama a Mortanius_LuchaSolo. */
void Mortanius_Avanza(void)
{
    Objeto *k;

    k = g_mortanius_objeto;
    k->modo = MODO_ACECHA;
    k->velocidad = 0;
    k->velocidad_paseo = 0;
    k->velocidad_caza = 0;
    switch (g_mortanius_fase) {
    case 0:
        Mortanius_CuentaAyudantes();
        if (g_mortanius_primeros != 0) {
            Mortanius_LlamaPrimeros();
        } else if (g_mortanius_vivos < 4 && g_mortanius_quedan != 0 && g_mortanius_objeto->estado != OBJETO_ATACA2) {
            Mortanius_LlamaMas();
        }
        if (g_mortanius_ayudantes[0]->estado == OBJETO_FUERA && g_mortanius_ayudantes[1]->estado == OBJETO_FUERA) {
            g_mortanius_fase = 1;
        }
        break;
    case 1:
        Mortanius_LuchaSolo();
        break;
    }
}
