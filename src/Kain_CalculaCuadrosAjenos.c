#include "variables.h"

/* 0x800396EC: con la fila n de g_tipos_animaciones (9 bytes) rellena
 * g_kain_pasos[k] = g_animaciones[9 + k][fila[k]] y g_kain_orden[k] = fila[k] *
 * g_listas_bytes[k] + g_listas[k] para k = 0, 1, 2, 4 y 5 (los demas a 0).
 * Despues escribe en g_kain_primero (5 filas de 10) la suma acumulada de
 * g_animaciones[j][fila[j]] (j = 0..5), cinco veces, y deja el total en
 * g_kain_primero[2][6] y g_kain_primero[4][7]. */
void Kain_CalculaCuadrosAjenos(int n)
{
    int i;
    int j;
    int s;

    g_kain_pasos[ACCION_ANDA] = g_animaciones[9][g_tipos_animaciones[n][ANIM_ANDA]];
    g_kain_orden[ACCION_ANDA] = g_tipos_animaciones[n][ANIM_ANDA] * g_listas_bytes[0] + g_listas[0];
    g_kain_pasos[ACCION_GOLPEA] = g_animaciones[10][g_tipos_animaciones[n][ANIM_ATACA]];
    g_kain_orden[ACCION_GOLPEA] = g_tipos_animaciones[n][ANIM_ATACA] * g_listas_bytes[1] + g_listas[1];
    g_kain_pasos[ACCION_HECHIZO] = g_animaciones[11][g_tipos_animaciones[n][ANIM_ATACA2]];
    g_kain_orden[ACCION_HECHIZO] = g_tipos_animaciones[n][ANIM_ATACA2] * g_listas_bytes[2] + g_listas[2];
    g_kain_pasos[ACCION_EMPUJA] = 0;
    g_kain_orden[ACCION_EMPUJA] = 0;
    g_kain_pasos[ACCION_QUIETO] = g_animaciones[13][g_tipos_animaciones[n][ANIM_QUIETO]];
    g_kain_orden[ACCION_QUIETO] = g_tipos_animaciones[n][ANIM_QUIETO] * g_listas_bytes[4] + g_listas[4];
    g_kain_pasos[ACCION_EMPUJADO] = g_animaciones[14][g_tipos_animaciones[n][ANIM_EMPUJADO]];
    g_kain_orden[ACCION_EMPUJADO] = g_tipos_animaciones[n][ANIM_EMPUJADO] * g_listas_bytes[5] + g_listas[5];
    g_kain_pasos[ACCION_AGARRA] = 0;
    g_kain_orden[ACCION_AGARRA] = 0;
    g_kain_pasos[7] = 0;
    g_kain_orden[7] = 0;
    g_kain_pasos[ACCION_MUERE] = 0;
    g_kain_orden[ACCION_MUERE] = 0;
    for (i = 0, s = 0; i < 5; i++) {
        for (j = 0; j < 6; j++) {
            g_kain_primero[i][j] = s;
            s += g_animaciones[j][g_tipos_animaciones[n][j]];
        }
    }
    g_kain_primero[DIR_DERECHA][ACCION_AGARRA] = s;
    g_kain_primero[DIR_ABAJO][7] = s;
}
