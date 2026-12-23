#include "funciones.h"

/* 0x8001ADDC: segun tipo: TRUCO_VIDEOS, g_videos_todos = 1; TRUCO_VIDA, g_kain->vida = vida_max;
 * TRUCO_ENERGIA, energia = energia_max. Despues llama a Marcador_DibujaElegido. */
void Juego_HaceTruco(unsigned char tipo)
{
    if (tipo == TRUCO_VIDEOS) {
        g_videos_todos = 1;
    } else if (tipo == TRUCO_VIDA) {
        g_kain->vida = g_kain->vida_max;
    } else if (tipo == TRUCO_ENERGIA) {
        g_kain->energia = g_kain->energia_max;
    }
    Marcador_DibujaElegido();
}
