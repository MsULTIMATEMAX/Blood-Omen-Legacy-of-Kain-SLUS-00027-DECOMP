#include "funciones.h"

/* 0x8006E348: pantalla de resultados: guarda en g_resultados los valores que muestra (g_hora
 * desplazado 48 y / 4, g_dias, las muertes, las mutilaciones y los secretos de Kain y una nota de 0
 * a 10; todo 0 con FORMA_PROLOGO), la dibuja (Resultados_Carga, Resultados_Dibuja) y espera a que
 * se pulse la X (PADRdown). */
void Resultados_Muestra(void)
{
    unsigned char hecho;
    signed char a;
    signed char b;

    hecho = 0;
    if (g_kain->forma != FORMA_PROLOGO) {
        b = g_hora;
        a = g_dias;
        if (b < 48) {
            b += 48;
        } else {
            b -= 48;
        }
    } else {
        a = 0;
        b = 0;
    }
    g_resultados[RESULTADO_HORA] = b >> 2;
    g_resultados[RESULTADO_DIAS] = a;
    g_resultados[RESULTADO_SECRETOS] = g_kain->secretos;
    g_resultados[RESULTADO_MUTILACIONES] = g_kain->mutilaciones;
    g_resultados[RESULTADO_MUERTES] = g_kain->muertes;
    g_resultados[RESULTADO_RANGO] = ((g_kain->secretos / 20) + 1) * g_kain->muertes / 1250;
    if (g_resultados[RESULTADO_RANGO] > 10) {
        g_resultados[RESULTADO_RANGO] = 10;
    }
    PutDrawEnv(&g_bufer->draw);
    PutDispEnv(&g_bufer->disp);
    Resultados_Carga();
    Resultados_Dibuja();
    Pantalla_CambiaBufer();
    Pantalla_CopiaVisible();
    do {
        Mando_Lee();
        if ((g_botones & PADRdown) && !(g_botones_antes & PADRdown)) {
            hecho = 1;
        }
        Pantalla_CambiaBufer();
        Pantalla_CopiaVisible();
    } while (!hecho);
}
