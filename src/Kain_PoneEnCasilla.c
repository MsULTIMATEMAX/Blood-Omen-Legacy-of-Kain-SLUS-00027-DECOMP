#include "funciones.h"

/* 0x8002BB70: lleva a Kain a la casilla (x, y): vacia su casilla vieja en el mapa g_ocupacion,
 * centra la camara (g_camara_x y las demas) tres casillas antes, coloca a Kain en el centro de la
 * casilla, la marca con NUMERO_KAIN y llama a Camara_Coloca. */
void Kain_PoneEnCasilla(unsigned char x, unsigned char y)
{
    Kain *k;
    long a;
    long b;

    g_ocupacion[g_kain->x][g_kain->y] = 0;
    a = ((x - 3) * 32 + 16) << 16;
    b = ((y - 3) * 32 + 16) << 16;
    g_camara_antes_x = g_camara_x = a;
    g_camara_antes_y = g_camara_y = b;
    k = g_kain;
    g_camara_antes_px = g_camara_px = a >> 16;
    k->px = (x * 32 + 16) << 16;
    g_camara_antes_py = g_camara_py = b >> 16;
    k->x = k->px >> 21;
    k->py = (y * 32 + 16) << 16;
    g_kain->y = g_kain->py >> 21;
    g_ocupacion[g_kain->x][g_kain->y] = NUMERO_KAIN;
    Camara_Coloca();
}
