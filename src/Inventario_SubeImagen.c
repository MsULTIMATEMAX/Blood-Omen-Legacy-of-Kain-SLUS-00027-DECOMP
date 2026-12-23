#include "variables.h"

/* 0x8001EFC0: sube los pixeles de img (en base + img->pos) a la VRAM como
 * pagina de textura de 8 bits en (832, 0) y la pone en el entorno de dibujo
 * actual. */
void Inventario_SubeImagen(Imagen *img, unsigned char *base)
{
    g_bufer->draw.tpage = LoadTPage((unsigned long *)(base + img->pos), COLORES_8BITS, MEZCLA_MITAD, 0x340, 0,
                                    img->ancho, img->alto);
}
