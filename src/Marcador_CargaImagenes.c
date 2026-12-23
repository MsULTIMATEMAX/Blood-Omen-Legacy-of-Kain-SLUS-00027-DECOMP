#include "funciones.h"

/* 0x80039F0C: salvo con MARCADOR_PARTES, lee GAME/GAM.ALL en g_bufer_trabajo y sube sus dos
 * imagenes a la VRAM (Imagen_Sube): una de 8 bits en (0x2C0, 0) con su paleta en (0x300, 0xDF) y
 * otra de 16 bits en (0x280, 0); entre las dos llama a Paleta_CopiaQuieta y pone la paleta del
 * sprite g_sprite_barra. Salvo con MARCADOR_IMAGENES, llama despues a Marcador_CargaPartes. */
void Marcador_CargaImagenes(int n)
{
    if (n < MARCADOR_PARTES) {
        Pill_CargaArchivo("GAME/GAM.ALL", g_bufer_trabajo, 0);
        g_imagen_tim.paleta = (unsigned long *)(g_bufer_trabajo + 0x14);
        g_imagen_tim.pixeles = (unsigned long *)(g_bufer_trabajo + 0x220);
        Imagen_Sube(&g_imagen_tim, COLORES_8BITS, 0x2C0, 0, 0x80, 0xF0, 0x300, 0xDF);
        Paleta_CopiaQuieta();
        g_sprite_barra.clut = 0x37F0;
        g_imagen_tim.pixeles = (unsigned long *)(g_bufer_trabajo + 0x7A34);
        Imagen_Sube(&g_imagen_tim, COLORES_16BITS, 0x280, 0, 0x40, 0xF0, 0, 0);
    }
    if (n != MARCADOR_IMAGENES) {
        Marcador_CargaPartes();
    }
}
