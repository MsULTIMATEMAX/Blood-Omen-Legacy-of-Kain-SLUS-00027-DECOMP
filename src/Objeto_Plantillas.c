/* 0x8004EDF4-0x8004F46C: crear personajes a partir de una plantilla. */
#include "funciones.h"

/* 0x8004EDF4: crea el objeto o en (x, y) desde la plantilla g_mapa.plantillas[n], con
 * direccion dir, numero = casilla y bando = seguir. */
inline void Objeto_CreaDePlantilla(Objeto *o, int x, int y, int n, unsigned char dir, unsigned char casilla, int seguir)
{
    Objeto *t;

    t = &g_mapa.plantillas[n];
    *o = *t;
    o->dir = dir;
    o->estado = OBJETO_ANDA;
    o->paso = 0;
    o->efecto = CUERPO_ENTERO;
    o->quitado = QUITADO_NO;
    o->anim = ANIM_ANDA;
    o->numero = casilla;
    o->espera = 1;
    o->espera_cuenta = 1;
    o->bit = 0;
    o->plantilla = n;
    o->fase = FASE_NINGUNA;
    o->senal = -1;
    o->voz = 0xFFFF;
    o->traslado_cuenta = 0;
    o->bando = seguir;
    o->banderas |= BANDERA_OCUPA;
    o->modo = seguir ? MODO_CERCANO : MODO_SENALADO;
    Objeto_PoneEnCasilla(o, x, y);
}

/* 0x8004EEFC: crea un objeto en el borde de la zona visible: busca una casilla
 * libre (g_ocupacion y g_mapa.tipos a 0) en uno de sus 4 lados, empezando por uno al
 * azar, y usa el primer hueco de g_mapa.objetos con una plantilla al azar de
 * g_bando1 (a == 1) o de g_bando0 (a == 0; la primera con g_batalla_modo == 1).
 * Devuelve 1 si lo crea y 0 si no quedan huecos. */
int Objeto_CreaEnBorde(int a)
{
    Objeto *o;
    int falta;
    int lado;
    int x;
    int y;
    int i;
    int k;
    int j;

    falta = 1;
    lado = Azar_Entre(0, 3);
    o = g_mapa.objetos;
    do {
        switch (lado) {
        case 0:
            y = g_vista_y;
            x = g_vista_x;
            if (y >= 0 && y < 80) {
                for (j = 0; j < g_casillas_vista; j++) {
                    if (g_ocupacion[x + j][y] == 0 && g_mapa.tipos[x + j][y] == CASILLA_LIBRE && x + j >= 0
                        && x + j < 80) {
                        x = x + j;
                        falta = 0;
                        break;
                    }
                }
            }
            break;
        case 1:
            x = g_vista_x;
            y = g_vista_y;
            if (x >= 0 && x < 80) {
                for (j = 0; j < g_casillas_vista; j++) {
                    if (g_ocupacion[x][y + j] == 0 && g_mapa.tipos[x][y + j] == CASILLA_LIBRE && y + j >= 0
                        && y + j < 80) {
                        y = y + j;
                        falta = 0;
                        break;
                    }
                }
            }
            break;
        case 2:
            y = g_vista_y + g_casillas_vista;
            x = g_vista_x;
            if (y >= 0 && y < 80) {
                for (j = 0; j < g_casillas_vista; j++) {
                    if (g_ocupacion[x + j][y] == 0 && g_mapa.tipos[x + j][y] == CASILLA_LIBRE && x + j >= 0
                        && x + j < 80) {
                        x = x + j;
                        falta = 0;
                        break;
                    }
                }
            }
            break;
        case 3:
            x = g_vista_x + g_casillas_vista;
            y = g_vista_y;
            if (x >= 0 && x < 80) {
                for (j = 0; j < g_casillas_vista; j++) {
                    if (g_ocupacion[x][y + j] == 0 && g_mapa.tipos[x][y + j] == CASILLA_LIBRE && y + j >= 0
                        && y + j < 80) {
                        y = y + j;
                        falta = 0;
                        break;
                    }
                }
            }
            break;
        }
        lado++;
        lado &= 3;
    } while (falta);
    for (i = 0; i < 32; i++, o++) {
        if ((o->estado == OBJETO_FUERA && o->desvanece == 0) || o->estado == OBJETO_LIBRE) {
            if (a != 0) {
                k = Azar_Entre(0, g_bando1_cuantas - 1);
                Objeto_CreaDePlantilla(o, x, y, g_bando1[k], a == 1 ? DIR_ABAJO : DIR_ARRIBA, i + 1, 1);
            } else {
                k = Azar_Entre(0, g_bando0_cuantas - 1);
                if (g_batalla_modo == 1) {
                    k = 0;
                }
                Objeto_CreaDePlantilla(o, x, y, g_bando0[k], a == 1 ? DIR_ABAJO : DIR_ARRIBA, i + 1, 0);
            }
            return 1;
        }
    }
    return 0;
}
