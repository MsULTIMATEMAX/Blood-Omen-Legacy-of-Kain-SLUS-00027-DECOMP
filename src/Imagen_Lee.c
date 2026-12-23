#include "funciones.h"

/* Copia n bytes de p a d y avanza p. */
#define COPIA(d, n) (memcpy(d, p, n), p += n)

/* 0x8001B1B8: lee la imagen TIM name de PILL.BIG: la cabecera, la paleta (si el
 * bit 3 de mode dice que la hay) en tim->paleta y los pixeles en tim->pixeles.
 * Lee primero 4 sectores (0x2000 bytes) en g_bufer_trabajo y, si los pixeles no
 * caben, el resto en bloques de 64 KB. Acaba con la comprobacion de
 * Imagen_CompruebaConcept. */
void Imagen_Lee(ImagenTIM *tim, char *name)
{
    int largo;
    unsigned char *p;
    unsigned char *dest;
    int cab;    /* bytes de cabecera y paleta */
    int n;      /* pixeles que venian en los 4 primeros sectores */
    int pos;
    int quedan;

    cab = 0;
    p = g_bufer_trabajo;
    dest = (unsigned char *)tim->pixeles;
    DrawSync(0);
    Sprite_AbreArchivo(name);
    Pill_LeeSectores(4, p, CdlModeSpeed);
    pos = 0x2000;
    p += 4;
    COPIA(&tim->mode, 4);
    if (tim->mode & 8) {
        COPIA(&largo, 4);
        COPIA(&tim->rect_paleta.x, 2);
        COPIA(&tim->rect_paleta.y, 2);
        COPIA(&tim->rect_paleta.h, 2);
        COPIA(&tim->rect_paleta.w, 2);
        memcpy(tim->paleta, p, largo - 12);
        p += largo - 12;
        cab = largo;
    }
    COPIA(&largo, 4);
    COPIA(&tim->rect.x, 2);
    COPIA(&tim->rect.y, 2);
    COPIA(&tim->rect.w, 2);
    COPIA(&tim->rect.h, 2);
    cab += 0x14;
    quedan = largo - 0x2000;
    if (quedan > 0) {
        n = pos - cab;
        largo = quedan;
    } else {
        n = largo;
    }
    memcpy(dest, p, n);
    p = g_bufer_trabajo;
    dest += n;
    while (quedan > 0x10000) {
        Pill_MueveLector(pos + g_pill_posicion);
        Pill_LeeSectores(0x20, p, CdlModeSpeed);
        quedan -= 0x10000;
        pos += 0x10000;
        memcpy(dest, p, 0x10000);
        dest += 0x10000;
    }
    if (quedan > 0) {
        Pill_MueveLector(pos + g_pill_posicion);
        Pill_LeeSectores((quedan >> 11) + 1, p, CdlModeSpeed);
        memcpy(dest, p, quedan);
    }
    Imagen_CompruebaConcept(name, tim->pixeles);
}
