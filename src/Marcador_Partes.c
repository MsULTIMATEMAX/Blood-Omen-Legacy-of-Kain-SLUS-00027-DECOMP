/* 0x80089690-0x8008977F: las partes animadas del marcador, que son solo datos. No se sabe en que
 * archivo del original estaban. */
#define SOLO_DATOS
#include "funciones.h"

/* Las listas: que cuadro toca en cada paso */
unsigned char g_parte_lista_golpes[10] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9
};

/* La sangre que cae, y desde el 17 la que llena la barra (Marcador_DibujaSangreDentro) */
unsigned char g_parte_lista_sangre[34] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25,
    26, 27, 28, 29, 30, 31, 32, 33
};

unsigned char g_parte_lista_salpicadura[20] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19
};

/* Una fila por tramo; cada uno acaba en el cuadro 96 */
unsigned char g_parte_lista_tramos[8][13] = {
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 96 },
    { 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 96 },
    { 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 96 },
    { 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 96 },
    { 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 96 },
    { 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 96 },
    { 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 96 },
    { 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96 }
};

SPRT *g_parte_sprite[4] = {
    &g_sprite_golpes, &g_sprite_sangre, &g_sprite_salpicadura, &g_sprite_tramo
};

unsigned char *g_parte_orden[4] = {
    g_parte_lista_golpes, g_parte_lista_sangre, g_parte_lista_salpicadura, g_parte_lista_tramos[0]
};

unsigned char g_parte_paso[11] = { 0 }; /* paso de la animacion de cada parte */

/* Los tramos van seguidos en una sola lista, de 13 en 13 */
unsigned char g_parte_fin[11] = {
    9, 16, 19, 12, 25, 38, 51, 64, 77, 90, 103
};

unsigned char g_parte_dibujado[11] = {
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255
};
