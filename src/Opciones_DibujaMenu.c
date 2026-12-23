#include "variables.h"

/* 0x8005BF40: dibuja un menu de 8 opciones: copia el fondo entero al bufer de
 * dibujo y, encima, el trozo de la opcion g_opcion, que esta en la segunda
 * imagen (a partir de (0x140, 0x100)) en el mismo sitio que en la pantalla. */
void Opciones_DibujaMenu(void)
{
    RECT r;
    unsigned char x[8] = { 0x5E, 0x5E, 0x78, 0x64, 0x2A, 0xA0, 0x56, 0xB3 };
    unsigned char y[8] = { 0x4A, 0x64, 0x7D, 0x96, 0xAE, 0xAE, 0xC7, 0xC7 };
    unsigned char w[8] = { 0x84, 0x84, 0x50, 0x7A, 0x74, 0x74, 0x5B, 0x36 };
    unsigned char h[8] = { 0x19, 0x17, 0x17, 0x16, 0x17, 0x17, 0x17, 0x17 };

    MoveImage(&g_imagen_pantalla.rect, g_bufer->draw.clip.x, g_bufer->draw.clip.y);
    DrawSync(0);
    r.x = x[g_opcion] + 0x140;
    r.y = y[g_opcion] + 0x100;
    r.w = w[g_opcion];
    r.h = h[g_opcion];
    MoveImage(&r, g_bufer->draw.clip.x + x[g_opcion], g_bufer->draw.clip.y + y[g_opcion]);
    DrawSync(0);
}
