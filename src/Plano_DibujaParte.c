#include "variables.h"

/* En el orden de la tabla mapas de Plano_DibujaParte */
short g_plano_mapas_x[8] = {
    68, 161, 232, 251, 363, 362, 284, 130
};

short g_plano_mapas_y[8] = {
    174, 152, 149, 44, 246, 342, 242, 336
};

unsigned char g_destinos_dy[9] = { 20 }; /* lo que se corrige la y de cada destino en el plano */

/* 0x80041444: copia a la pantalla (MoveImage) la parte visible del mapa
 * desde (g_plano_viaje_x, g_plano_viaje_y) con modo, o (g_plano_x, g_plano_y) sin el;
 * por debajo de y 200 la copia en dos trozos. Con modo calcula el centro
 * g_plano_centro_x/g_plano_centro_y (con g_elige_baliza, segun la casilla g_baliza). Si
 * g_plano_kain_x/g_plano_kain_y valen -1, los saca de la tabla local de 8 mapas
 * especiales o de g_fuera_seccion y g_fuera_x/g_fuera_y. */
void Plano_DibujaParte(int modo)
{
    RECT r;
    short mapas[8] = {0x0F, 0x14, 0x17, 0x1F, 0x23, 0x29, 0x1D, 0x3F};
    short *ax;
    short *ay;
    unsigned char hay;
    int x;
    int y;
    int i;
    int d;

    ax = g_destinos_plano_x;
    ay = g_destinos_plano_y;
    if (modo) {
        x = g_plano_viaje_x;
        y = g_plano_viaje_y;
    } else {
        x = g_plano_x;
        y = g_plano_y;
    }
    if (y >= 200) {
        r.x = x + 0x200;
        r.y = y + 0x38;
        r.w = 0x140;
        r.h = 0xF0;
        MoveImage(&r, g_bufer->draw.clip.x, g_bufer->draw.clip.y);
    } else {
        r.y = y + 0x100;
        r.x = x;
        r.w = 0x140;
        r.h = 200 - y;
        MoveImage(&r, g_bufer->draw.clip.x, g_bufer->draw.clip.y);
        DrawSync(0);
        r.x = x + 0x200;
        r.y = 0x100;
        r.w = 0x140;
        r.h = y + 0x28;
        d = y - 200;
        MoveImage(&r, g_bufer->draw.clip.x, g_bufer->draw.clip.y - d);
    }
    DrawSync(0);
    if (modo) {
        if (g_elige_baliza != 0) {
            g_plano_centro_y = (g_balizas_seccion[g_baliza] / 10) * 50 + g_balizas_y[g_baliza] * 5 / 8;
            g_plano_centro_x = (g_balizas_seccion[g_baliza] % 10) * 50 + g_balizas_x[g_baliza] * 5 / 8;
        } else {
            g_plano_centro_x = ax[g_destino];
            g_plano_centro_y = g_destinos_dy[g_destino] + ay[g_destino];
        }
    }
    if (g_plano_kain_x == -1 && g_plano_kain_y == -1) {
        hay = 0;
        for (i = 0; i < 8; i++) {
            if (g_num_mapa == mapas[i]) {
                g_plano_kain_x = g_plano_mapas_x[i];
                g_plano_kain_y = g_plano_mapas_y[i];
                hay = 1;
                break;
            }
        }
        if (!hay) {
            g_plano_kain_x = (g_fuera_seccion % 10 * 50 + 0x2A) + g_fuera_x * 5 / 8;
            g_plano_kain_y = (g_fuera_seccion / 10 * 50 + 0x14) + g_fuera_y * 5 / 8;
        }
    }
}
