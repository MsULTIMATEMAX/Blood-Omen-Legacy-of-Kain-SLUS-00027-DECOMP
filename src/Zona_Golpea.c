#include "funciones.h"

/* 0x8004A0D0: Kain golpea la zona n de g_mapa.zonas (solo si el bit de su forma esta en formas): le
 * resta la fuerza de Kain (dano) y, cuando no le queda, la abre: Zona_Activa, ZONA_ABIERTA,
 * SONIDO_EXPLODE; si solo la rompe FORMA_HACHA sale volando hacia donde mira Kain y vuelve a
 * ZONA_ENTERA, y si la rompe FORMA_ESPADA pone paso = 2. Marca su bit en g_zonas_abiertas y borra
 * su rectangulo del mapa g_mapa.tipos. */
void Zona_Golpea(int n)
{
    Zona *e;
    int y;
    int x;
    int f;

    e = &g_mapa.zonas[n];
    f = g_kain->dano;
    if ((e->formas >> g_kain->forma) & 1) {
        if (e->aguante < f) {
            e->aguante = 0;
            Zona_Activa(e);
            e->estado = ZONA_ABIERTA;
            Sonido_Toca(SONIDO_EXPLODE, 0x400, g_volumen_voz, g_volumen_voz);
            if (e->formas == 1 << FORMA_HACHA) {
                if (g_kain->dir < DIR_ABAJO) {
                    e->vuela = VUELA_DERECHA;
                } else {
                    e->vuela = VUELA_IZQUIERDA;
                }
                e->estado = ZONA_ENTERA;
            } else if (e->formas & (1 << FORMA_ESPADA)) {
                e->paso = 2;
            }
            g_zonas_abiertas[e->bit >> 3] |= 1 << (e->bit % 8);
            for (y = e->fila; y < e->fila + e->alto; y++) {
                for (x = e->col; x < e->col + e->ancho; x++) {
                    g_mapa.tipos[y][x] = CASILLA_LIBRE;
                }
            }
        } else {
            e->aguante -= f;
        }
    }
}
