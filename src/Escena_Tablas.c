/* 0x800893AC-0x80089457: tablas del dibujo del mapa, que son solo datos: los huecos de texturas,
 * las llamas y el temblor de la vista. No se sabe en que archivo del original estaban. */
#define SOLO_DATOS
#include "funciones.h"

s32 g_huecos_x[8] = {
    0, 128, 256, 384, 512, 640, 768, 896
};

s32 g_huecos_y[8] = {
    256, 256, 256, 256, 256, 256, 256, 256
};

s32 g_huecos_modo[8] = {
    MEZCLA_MITAD, MEZCLA_MITAD, MEZCLA_MITAD, MEZCLA_MITAD,
    MEZCLA_MITAD, MEZCLA_MITAD, MEZCLA_MITAD, MEZCLA_MITAD
};

short g_huecos_grupo[8] = {
    -1, -1, -1, -1, -1, -1, -1, -1
};

/* Caben 50 llamas (Particula_PreparaDeSprite), que lo ponen al azar */
unsigned char g_llamas_paso[52] = {
    0, 10, 30, 20, 40, 40, 10, 30, 20, 0, 0, 10, 30, 20, 40, 40, 10, 30, 20, 0
};

unsigned char g_sacude_tabla[8] = {
    0, 2, 4, 6, 4, 2, 0, 0
};
