#include "funciones.h"

/* 0x8005D598: dibuja el menu de Opciones_AbreBotones copiando zonas de la VRAM: el
 * fondo, la fila elegida g_opcion_boton resaltada (0x77 x 0x17) y las cifras de las
 * cuatro filas (g_botones_dibujo; 0x18 x 0x17, tambien resaltada la elegida). Las
 * filas van cada 25 pixeles. */
void Opciones_DibujaBotones(void)
{
    RECT r;
    int i;

    MoveImage(&g_imagen_pantalla.rect, g_bufer->draw.clip.x, g_bufer->draw.clip.y);
    DrawSync(0);
    r.x = 0x174;
    r.w = 0x77;
    r.h = 0x17;
    r.y = g_opcion_boton * 25 + 0x158;
    COPIA_AL_BUFER(&r, 0x34, g_opcion_boton * 25 + 0x58);
    DrawSync(0);
    for (i = 0; i < 4; i++) {
        r.x = i == g_opcion_boton ? 0x21D : 0xDD;
        r.y = g_botones_dibujo[i] * 25 + 0x158;
        r.w = 0x18;
        r.h = 0x17;
        COPIA_AL_BUFER(&r, 0xDD, i * 25 + 0x58);
        DrawSync(0);
    }
}
