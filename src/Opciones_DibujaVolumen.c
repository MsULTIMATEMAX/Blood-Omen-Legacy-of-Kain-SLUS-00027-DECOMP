#include "variables.h"

/* Copia la fila (x, y) de 0x8E x 0x1C de la VRAM a la zona de dibujo
 * (0x5A, dy). */
#define FILA(px, py, dy) \
    r.x = px; r.y = py; r.w = 0x8E; r.h = 0x1C; \
    COPIA_AL_BUFER(&r, 0x5A, dy); \
    DrawSync(0)

/* 0x8005C7E4: dibuja las tres opciones de un menu (g_opcion_volumen es la
 * elegida): copia cada fila de la VRAM a la pantalla, desde x 0x19A la
 * elegida y desde x 0x5A las demas. */
void Opciones_DibujaVolumen(void)
{
    RECT r;

    switch (g_opcion_volumen) {
    case VOLUMEN_VOCES:
        FILA(0x19A, 0x14B, 0x4B);
        FILA(0x5A, 0x185, 0x85);
        FILA(0x5A, 0x1C1, 0xC1);
        break;
    case VOLUMEN_MUSICA:
        FILA(0x5A, 0x14B, 0x4B);
        FILA(0x19A, 0x185, 0x85);
        FILA(0x5A, 0x1C1, 0xC1);
        break;
    case VOLUMEN_SALIR:
        FILA(0x5A, 0x14B, 0x4B);
        FILA(0x5A, 0x185, 0x85);
        FILA(0x19A, 0x1C1, 0xC1);
        break;
    }
}
