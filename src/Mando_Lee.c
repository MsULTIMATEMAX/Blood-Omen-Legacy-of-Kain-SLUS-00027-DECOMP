#include "funciones.h"

/* 0x8001ABE4: lee el mando (g_botones; antes, g_botones_antes). g_boton_nuevo vale 1
 * si acaba de quedar pulsado un solo boton de los 12 primeros. Si algo cambio, avanza
 * la secuencia de botones empezada (o empieza una); al completarla llama a
 * Juego_HaceTruco con su numero. */
void Mando_Lee(void)
{
    int i;
    int j;
    int n;

    g_botones_antes = g_botones;
    if (g_kain->vida > 0 && g_velo_cuenta == 0 && g_destello == 0) {
        g_botones = PadRead(1);
    } else {
        g_botones = 0;
    }
    if ((g_botones_antes & PAD_SIN_CRUZ) != (g_botones & PAD_SIN_CRUZ)) {
        n = 0;
        for (i = 0; i < 12; i++) {
            if ((1 << i) & g_botones) {
                n++;
            }
        }
        if (n == 1) {
            g_boton_nuevo = 1;
        } else {
            g_boton_nuevo = 0;
        }
    } else {
        g_boton_nuevo = 0;
    }
    if (g_botones != g_botones_antes) {
        if (g_truco_empezado == TRUCO_NINGUNO) {
            for (j = 0; j < 3; j++) {
                if (g_botones == g_trucos_botones[j][0]) {
                    g_truco_empezado = j;
                    g_truco_paso = 1;
                    break;
                }
            }
        } else if (g_botones == g_trucos_botones[g_truco_empezado][g_truco_paso]) {
            g_truco_paso++;
            if (g_trucos_botones[g_truco_empezado][g_truco_paso] == -1) {
                g_truco = g_truco_empezado;
                Juego_HaceTruco(g_truco);
                g_truco_paso = 0;
                g_truco_empezado = TRUCO_NINGUNO;
            }
        } else {
            g_truco_empezado = TRUCO_NINGUNO;
        }
    }
}
