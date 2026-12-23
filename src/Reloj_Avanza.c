#include "funciones.h"

/* 0x8005DB44: avanza el reloj g_hora (al llegar a 0x30 suma 1 a g_dias; en 0x60 vuelve a 0 y suma 1
 * a g_dia_luna). Sin g_batalla, con una probabilidad de 20 en 100 empieza una tormenta (g_tormenta)
 * con valores al azar en g_tiempo_cantidad y g_tormenta_dura; mientras dura cuenta
 * g_tormenta_cuenta hacia abajo, lo copia a g_tormenta_luz y a veces llama a
 * Sonido_TocaTruenoLejano. Despues clasifica g_hora como Reloj_PoneTramo, llama a Regla_RevisaLuna
 * y, cada 4 pasos, pone g_marcador_reloj = 1 (con SONIDO_HOWL05 en TRAMO_NOCHE si es LUNA_LLENA).
 * Al final llama a Reloj_PoneColorLuz. */
void Reloj_Avanza(void)
{
    if (++g_hora == 0x30) {
        g_dias++;
    }
    if (g_hora >= 0x60) {
        g_hora = 0;
        g_dia_luna++;
        if (g_batalla == 0 && g_tormenta == 0 && Azar_Entre(0, 99) < 20) {
            g_tormenta = 1;
            g_tiempo_cantidad = Azar_Entre(0x28, 0x64);
            g_tormenta_cuenta = 0x32;
            g_tormenta_dura = Azar_Entre(0x14, 0x5F);
            g_tormenta_luz = 0x10;
        }
    }
    if (g_tormenta != 0) {
        if (g_tormenta_cuenta >= 9) {
            g_tormenta_luz = --g_tormenta_cuenta;
            if (Azar_DeTabla() < 30) {
                Sonido_TocaTruenoLejano();
            }
            if (g_tormenta_cuenta == 9) {
                Particula_PreparaTiempo(g_mapa.particulas, 8, g_tiempo_cantidad);
            }
        } else if (g_tormenta_dura != 0) {
            g_tormenta_dura--;
        } else if (g_tormenta_cuenta != 0) {
            g_tiempo = TIEMPO_NADA;
            g_tormenta_luz = 0x10 - g_tormenta_cuenta;
            g_tormenta_cuenta--;
            if (Azar_DeTabla() < 30) {
                Sonido_TocaTruenoLejano();
            }
        } else {
            g_tormenta = 0;
        }
    }
    if (g_hora < 0x20 || g_hora >= 0x50) {
        g_tramo_dia = TRAMO_DIA;
        g_kain->dano_extra = 0;
    } else if (g_hora >= 0x28 && g_hora < 0x48) {
        g_tramo_dia = TRAMO_NOCHE;
        g_kain->dano_extra = 1;
    } else if (g_hora < 0x28) {
        g_tramo_dia = TRAMO_ANOCHECER;
        g_kain->dano_extra = 0;
    } else {
        g_tramo_dia = TRAMO_AMANECER;
        g_kain->dano_extra = 0;
    }
    g_luna = g_dia_luna & 7;
    Regla_RevisaLuna();
    if ((g_hora & 3) == 0) {
        g_marcador_reloj = 1;
        if (g_tramo_dia == TRAMO_NOCHE && g_luna == LUNA_LLENA) {
            Sonido_Toca(SONIDO_HOWL05, 0x200, g_volumen_voz, g_volumen_voz);
        }
    }
    Reloj_PoneColorLuz();
}
