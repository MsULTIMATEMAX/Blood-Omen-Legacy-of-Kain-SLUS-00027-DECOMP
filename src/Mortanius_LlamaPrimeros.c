#include "funciones.h"

/* 0x8006B058: con Kain a 2 casillas o menos de (0x24, 0x2E), busca objetos parados (OBJETO_FUERA
 * con desvanece a 0) o sin usar (OBJETO_LIBRE) y pone hasta g_mortanius_primeros de ellos junto a
 * Mortanius (Objeto_CreaCopia), en la casilla (0x24, 0x2A) y luego en la (0x24, 0x2E). Mortanius
 * pasa a OBJETO_ATACA2, y g_mortanius_ayudantes guarda el primer objeto encontrado y el ultimo
 * colocado. */
void Mortanius_LlamaPrimeros(void)
{
    Objeto *o;
    int i, j;
    int x = 0x24, y = 0x2A;
    int primero = 1;

    o = g_mapa.objetos;
    if (Kain_EstaCerca(0x24, 0x2E, 2)) {
        for (j = 0; j < 2; j++) {
            for (i = 0; i < 0x20; i++, o++) {
                if ((o->estado == OBJETO_FUERA && o->desvanece == 0) || o->estado == OBJETO_LIBRE) {
                    if (g_mortanius_primeros != 0) {
                        if (primero) {
                            g_mortanius_objeto->estado = OBJETO_ATACA2;
                            g_mortanius_objeto->anim = ANIM_ATACA2;
                            primero = 0;
                            g_mortanius_ayudantes[0] = o;
                        }
                        g_mortanius_objeto->plantilla_crea = 2;
                        if (g_ocupacion[x][y] == 0) {
                            Objeto_CreaCopia(o, g_mortanius_objeto, x, y, i + 1);
                            Objeto_CentraEnCasilla(o);
                            y = 0x2E;
                            g_mortanius_ayudantes[1] = o;
                            g_mortanius_primeros--;
                        }
                    }
                }
            }
        }
    }
}
