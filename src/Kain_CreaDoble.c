#include "funciones.h"

/* 0x800399E4: crea un doble de Kain en la primera entrada libre i de
 * g_mapa.objetos: copia las dos filas de paleta (0x300, 0xD0) y (0x300, 0xD1) a
 * la fila 0xF0 + i, le da el sprite de Kain (g_bufer_pixeles, fichas g_kain_fichas),
 * su casilla y su posicion, y llama a Objeto_RecibeAtaque(o, 12, 100, 0). */
void Kain_CreaDoble(void)
{
    RECT r;
    Objeto *o;
    int i;

    i = 0;
    o = g_mapa.objetos;
    while (o->estado != OBJETO_LIBRE) {
        o++;
        i++;
    }
    r.x = 0x300;
    r.y = 0xD0;
    r.w = 0x100;
    r.h = 1;
    MoveImage(&r, 0, i + 0xF0);
    r.x = 0x300;
    r.y = 0xD1;
    r.w = 0x100;
    r.h = 1;
    MoveImage(&r, 0x100, i + 0xF0);
    g_personajes_sprite[i].fichas = g_kain_fichas;
    g_personajes_sprite[i].pixeles = g_bufer_pixeles;
    o->sangre = SANGRE_ROJA;
    o->plantilla = i;
    o->x = g_kain->x;
    o->y = g_kain->y;
    o->px = g_kain->px;
    o->py = g_kain->py;
    o->vida = -1;
    o->paso = 1;
    o->efecto = CUERPO_ENTERO;
    o->banderas = BANDERA_OCUPA;
    o->estado = OBJETO_ANDA;
    o->cuadro = 0;
    g_kain->dir = DIR_ARRIBA;
    g_plantillas_cuadros[i] = g_kain_cuadros;
    Objeto_RecibeAtaque(o, CUERPO_TROZOS, 100, 0);
}
