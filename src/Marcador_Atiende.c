#include "funciones.h"

/* 0x8003A0C0: sin dibujo pendiente del marcador (g_marcador_pinta), limita vida
 * de Kain a vida_max y energia entre 0 y energia_max, borra g_marcador_cambios y llama
 * a Marcador_RevisaCambios. Si queda dibujo pendiente: en el paso 2 dibuja con
 * Marcador_DibujaCambios (y Marcador_PintaVeneno si g_sangre_verde y g_sangre_llega);
 * en los demas llama a Marcador_CopiaFranja. Despues descuenta
 * g_marcador_pinta. */
void Marcador_Atiende(void)
{
    if (g_marcador_pinta == 0) {
        g_marcador_cambios = 0;
        if (g_kain->vida_max < g_kain->vida) {
            g_kain->vida = g_kain->vida_max;
        }
        if (g_kain->energia_max < g_kain->energia) {
            g_kain->energia = g_kain->energia_max;
        } else if (g_kain->energia < 0) {
            g_kain->energia = 0;
        }
        Marcador_RevisaCambios();
    }
    if (g_marcador_pinta != 0) {
        if (g_marcador_pinta == 2) {
            Marcador_DibujaCambios();
            if (g_sangre_verde != 0) {
                if (g_sangre_llega != 0) {
                    Marcador_PintaVeneno();
                    g_veneno_baja = 0;
                } else {
                    g_sangre_verde = 0;
                }
            }
        } else {
            Marcador_CopiaFranja();
        }
        g_marcador_pinta--;
    }
}
