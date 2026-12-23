/* 0x8008947C-0x8008957B: tablas de sprites, que son solo datos: los personajes, los murcielagos y
 * los tramos de la barra de energia. No se sabe en que archivo del original estaban. */
#define SOLO_DATOS
#include "funciones.h"

/* Solo el primero tiene valor inicial; se ponen todos al cargar una seccion (Sprite_Personajes.c) */
unsigned char *g_personajes_pixeles[10] = { g_bufer_pixeles + 0x53BD8 }; /* pixeles del sprite de cada plantilla */

/* Cuadros de GLOBMISS.SDR */
unsigned char g_despelleja_cuadros[23] = {
    34, 34, 35, 35, 36, 37, 38, 39, 39, 40, 40, 41, 41, 42, 43, 44, 45, 46, 47, 47, 48, 48, 49
};

/* Diez filas de 8 bytes que no usa nadie */
unsigned char D_800894BC[10][8] = {
    { 15, 0, 0, 0, 0, 41, 0, 0 },
    { 15, 0, 0, 0, 0, 42, 0, 0 },
    { 14, 0, 0, 0, 0, 36, 0, 0 },
    { 14, 0, 0, 0, 0, 67, 0, 0 },
    { 14, 0, 0, 0, 0, 56, 0, 0 },
    { 14, 0, 0, 0, 0, 49, 0, 0 },
    { 15, 0, 0, 0, 0, 36, 0, 0 },
    { 14, 0, 0, 0, 0, 50, 0, 0 },
    { 14, 0, 0, 0, 72, 48, 0, 0 },
    { 14, 0, 0, 0, 0, 39, 0, 0 }
};

signed char g_murcielagos_sitio[6][2] = {
    { 1, -30 },
    { 14, -31 },
    { 6, -10 },
    { 1, -22 },
    { -2, -10 },
    { -10, -30 }
};

unsigned char g_murcielagos_aleteo[8] = {
    6, 7, 8, 9, 10, 11, 12, 13
};

unsigned char g_parte_anima[12] = { 0 }; /* 1 mientras se anima cada parte del marcador, los golpes, la sangre, la
                                          * salpicadura y los tramos */

unsigned char g_tramos_y[40] = {
    141, 137, 133, 129, 125, 122, 119, 116, 113, 110, 107, 103, 100, 96, 93, 90, 87, 84, 81, 78,
    75, 72, 70, 67, 64, 60, 56, 51, 47, 43, 39, 36, 32, 29, 25, 22, 18, 15, 11, 8
};

unsigned char g_tramos_alto[40] = {
    5, 4, 4, 4, 4, 3, 3, 3, 3, 3, 3, 4, 3, 4, 3, 3, 3, 3, 3, 3, 3, 3, 2, 3, 3, 4, 4, 5, 4, 4, 4,
    3, 4, 3, 4, 3, 4, 3, 4, 3
};
