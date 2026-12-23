#include "funciones.h"

/* 0x8006D0C0: cuando el Unspoken (g_unspoken_objeto) llega al cuadro 49, suena SONIDO_EXPLODE y
 * empieza un temblor de la escala g_escala: la guarda en g_unspoken_escala y la cambia en -200 y
 * despues -100 (tabla local, en 0x800A8114 de .sdata), cada 3 cuadros, hasta volver a la guardada.
 */
void Unspoken_SacudeVista(void)
{
    int pasos = 2;
    long d[2] = { -200, -100 };

    if (g_unspoken_objeto->paso == 0x31 && g_unspoken_sacude == 0) {
        Sonido_Toca(SONIDO_EXPLODE, 0x200, g_volumen_voz, g_volumen_voz);
        g_unspoken_sacude_cuenta = 3;
        g_unspoken_sacude = 1;
        g_unspoken_escala = g_escala;
        g_escala = g_unspoken_escala + d[g_unspoken_sacude_paso];
    } else if (g_unspoken_sacude != 0 && g_unspoken_sacude_cuenta == 0) {
        g_unspoken_sacude_paso++;
        if (g_unspoken_sacude_paso == pasos) {
            g_unspoken_sacude = 0;
            g_unspoken_sacude_paso = 0;
            g_escala = g_unspoken_escala;
        } else {
            g_unspoken_sacude_cuenta = 3;
            g_escala = g_unspoken_escala + d[g_unspoken_sacude_paso];
        }
    }
    g_unspoken_sacude_cuenta--;
}
