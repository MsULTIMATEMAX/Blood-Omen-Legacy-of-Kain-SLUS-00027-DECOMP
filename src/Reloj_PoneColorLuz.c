#include "variables.h"

/* Rojo, verde y azul con luna llena, y los mismos sin ella (Reloj_PoneColorLuz). En cada uno, un valor
 * por cuarto de hora (g_hora), dos horas por linea desde el mediodia. De dia todos valen 16 */
unsigned char g_reloj_colores[6][0x60] = {
    { /* rojo, con luna llena */
        16, 16, 16, 16, 16, 16, 16, 16, /* 12 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 14 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 16 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 18 h */
        15, 14, 13, 12, 11, 10, 9, 8, /* 20 h */
        7, 6, 6, 6, 6, 6, 6, 6, /* 22 h */
        6, 6, 6, 6, 6, 6, 6, 6, /* 0 h */
        6, 6, 6, 6, 6, 6, 6, 6, /* 2 h */
        6, 6, 6, 6, 6, 6, 6, 7, /* 4 h */
        8, 9, 10, 11, 12, 13, 14, 15, /* 6 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 8 h */
        16, 16, 16, 16, 16, 16, 16, 16 /* 10 h */
    },
    { /* verde */
        16, 16, 16, 16, 16, 16, 16, 16, /* 12 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 14 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 16 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 18 h */
        15, 14, 13, 12, 11, 10, 9, 8, /* 20 h */
        8, 8, 8, 8, 8, 8, 8, 8, /* 22 h */
        8, 8, 8, 8, 8, 8, 8, 8, /* 0 h */
        8, 8, 8, 8, 8, 8, 8, 8, /* 2 h */
        8, 8, 8, 8, 8, 8, 8, 8, /* 4 h */
        8, 8, 10, 11, 12, 13, 14, 15, /* 6 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 8 h */
        16, 16, 16, 16, 16, 16, 16, 16 /* 10 h */
    },
    { /* azul: de noche sube */
        16, 16, 16, 16, 16, 16, 16, 16, /* 12 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 14 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 16 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 18 h */
        17, 18, 18, 18, 18, 18, 18, 18, /* 20 h */
        18, 18, 18, 18, 18, 18, 18, 18, /* 22 h */
        18, 18, 18, 18, 18, 18, 18, 18, /* 0 h */
        18, 18, 18, 18, 18, 18, 18, 18, /* 2 h */
        18, 18, 18, 18, 18, 18, 18, 18, /* 4 h */
        18, 18, 18, 18, 18, 18, 18, 17, /* 6 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 8 h */
        16, 16, 16, 16, 16, 16, 16, 16 /* 10 h */
    },
    { /* rojo, sin luna llena */
        16, 16, 16, 16, 16, 16, 16, 16, /* 12 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 14 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 16 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 18 h */
        16, 16, 16, 16, 15, 14, 13, 12, /* 20 h */
        11, 10, 9, 8, 7, 6, 6, 6, /* 22 h */
        6, 6, 6, 6, 6, 6, 6, 6, /* 0 h */
        6, 6, 6, 6, 6, 6, 6, 6, /* 2 h */
        6, 6, 6, 7, 8, 9, 10, 11, /* 4 h */
        12, 13, 14, 15, 16, 16, 16, 16, /* 6 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 8 h */
        16, 16, 16, 16, 16, 16, 16, 16 /* 10 h */
    },
    { /* verde */
        16, 16, 16, 16, 16, 16, 16, 16, /* 12 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 14 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 16 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 18 h */
        15, 14, 13, 12, 11, 10, 9, 8, /* 20 h */
        8, 8, 8, 8, 8, 8, 8, 8, /* 22 h */
        8, 8, 8, 8, 8, 8, 8, 8, /* 0 h */
        8, 8, 8, 8, 8, 8, 8, 8, /* 2 h */
        8, 8, 8, 8, 8, 9, 10, 11, /* 4 h */
        12, 13, 14, 15, 16, 16, 16, 16, /* 6 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 8 h */
        16, 16, 16, 16, 16, 16, 16, 16 /* 10 h */
    },
    { /* azul */
        16, 16, 16, 16, 16, 16, 16, 16, /* 12 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 14 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 16 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 18 h */
        15, 14, 13, 12, 11, 10, 10, 10, /* 20 h */
        10, 10, 10, 10, 10, 10, 10, 10, /* 22 h */
        10, 10, 10, 10, 10, 10, 10, 10, /* 0 h */
        10, 10, 10, 10, 10, 10, 10, 10, /* 2 h */
        10, 10, 10, 10, 10, 10, 10, 10, /* 4 h */
        10, 10, 10, 11, 12, 13, 14, 15, /* 6 h */
        16, 16, 16, 16, 16, 16, 16, 16, /* 8 h */
        16, 16, 16, 16, 16, 16, 16, 16 /* 10 h */
    }
};

/* 0x8005D7B0: elige el color de la luz del mapa para el valor g_hora. Sin
 * g_mapa.interior lo deja en luz_r, luz_g y luz_b (tablas 0 a 2 con g_luna ==
 * 4, si no 3 a 5); con g_mapa.interior es la luz de fuera la que cambia: la
 * deja en g_luz_fuera_fin_r a g_luz_fuera_b (tablas 3 a 5), y los tres primeros
 * no bajan de la luz del mapa. Con g_tormenta y g_tormenta_cuenta < 0x11 no
 * deja pasar de g_tormenta_luz. */
void Reloj_PoneColorLuz(void)
{
    if (g_mapa.interior == 0) {
        if (g_luna == LUNA_LLENA) {
            g_mapa.luz_r = g_reloj_colores[0][g_hora];
            g_mapa.luz_g = g_reloj_colores[1][g_hora];
            g_mapa.luz_b = g_reloj_colores[2][g_hora];
        } else {
            g_mapa.luz_r = g_reloj_colores[3][g_hora];
            g_mapa.luz_g = g_reloj_colores[4][g_hora];
            g_mapa.luz_b = g_reloj_colores[5][g_hora];
        }
        if (g_tormenta != 0 && g_tormenta_cuenta < 0x11) {
            if (g_mapa.luz_r > g_tormenta_luz) {
                g_mapa.luz_r = g_tormenta_luz;
            }
            if (g_mapa.luz_g > g_tormenta_luz) {
                g_mapa.luz_g = g_tormenta_luz;
            }
            if (g_mapa.luz_b > g_tormenta_luz) {
                g_mapa.luz_b = g_tormenta_luz;
            }
        }
    } else {
        if (g_tormenta != 0 && g_tormenta_cuenta < 0x11) {
            if (g_tormenta_luz < g_reloj_colores[3][g_hora]) {
                g_luz_fuera_r = g_luz_fuera_fin_r = g_tormenta_luz;
            }
            if (g_tormenta_luz < g_reloj_colores[4][g_hora]) {
                g_luz_fuera_g = g_luz_fuera_fin_g = g_tormenta_luz;
            }
            if (g_tormenta_luz < g_reloj_colores[5][g_hora]) {
                g_luz_fuera_b = g_luz_fuera_fin_b = g_tormenta_luz;
            }
        } else {
            g_luz_fuera_r = g_luz_fuera_fin_r = g_reloj_colores[3][g_hora];
            g_luz_fuera_g = g_luz_fuera_fin_g = g_reloj_colores[4][g_hora];
            g_luz_fuera_b = g_luz_fuera_fin_b = g_reloj_colores[5][g_hora];
        }
        if (g_mapa.luz_r > g_luz_fuera_fin_r) {
            g_luz_fuera_fin_r = g_mapa.luz_r;
        }
        if (g_mapa.luz_g > g_luz_fuera_fin_g) {
            g_luz_fuera_fin_g = g_mapa.luz_g;
        }
        if (g_mapa.luz_b > g_luz_fuera_fin_b) {
            g_luz_fuera_fin_b = g_mapa.luz_b;
        }
    }
}
