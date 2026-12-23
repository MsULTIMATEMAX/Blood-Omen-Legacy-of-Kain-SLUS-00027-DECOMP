#include "funciones.h"

/* 0x8005C5DC: copia al bufer la barra n (volumen g_ajustes[n], cada 58
 * lineas): la parte llena, la vacia y encima el mando de 15 x 29. */
void Opciones_DibujaBarra(int n)
{
    RECT r;

    if (g_ajustes[n] != 0) {
        r.x = 0x174;
        r.y = n * 58 + 0x167;
        r.w = g_ajustes[n] * 2 + 15;
        r.h = 0x1D;
        COPIA_AL_BUFER(&r, 0x34, n * 58 + 0x67);
        DrawSync(0);
        r.x = g_ajustes[n] * 2 + 0x34;
        r.y = n * 58 + 0x167;
        r.w = 0xD8 - g_ajustes[n] * 2;
        r.h = 0x1D;
        COPIA_AL_BUFER(&r, g_ajustes[n] * 2 + 0x34, n * 58 + 0x67);
    } else {
        r.x = 0x34;
        r.y = n * 58 + 0x167;
        r.w = 0xD8;
        r.h = 0x1D;
        COPIA_AL_BUFER(&r, 0x34, n * 58 + 0x67);
    }
    DrawSync(0);
    r.x = 0x16C;
    r.y = 0x1D2;
    r.w = 0xF;
    r.h = 0x1D;
    COPIA_AL_BUFER(&r, g_ajustes[n] * 2 + 0x34, n * 58 + 0x67);
    DrawSync(0);
}
