#include "funciones.h"

/* 0x8003AD6C: vuelve a subir a la VRAM las filas de paleta que guardo Marcador_GuardaPaletas
 * ((0x320, 0xE3) de 32 y (0x39D, 0xE4) de 99), pasandolas antes por Paleta_Tine (que las deja en
 * g_paleta_trabajo). Con g_sangre_negra solo la segunda (TINTE_NEGRO); con g_veneno las dos
 * (TINTE_VERDE, y pone g_sangre_verde = 1); si no, una sola vez (g_sangre_normal) las dos con
 * TINTE_NINGUNO. */
void Marcador_TineSangre(void)
{
    RECT r;

    if (g_sangre_negra != 0 && g_veneno_baja == 0) {
        r.x = 0x39D;
        r.y = 0xE4;
        r.w = 0x63;
        r.h = 1;
        Paleta_Tine(g_paleta_sangre, 0x63, TINTE_NEGRO, 0x64);
        LoadImage(&r, (unsigned long *)g_paleta_trabajo);
        DrawSync(0);
        g_sangre_normal = 0;
    } else if (g_veneno != 0 && g_veneno_baja == 0) {
        g_sangre_verde = 1;
        r.x = 0x320;
        r.y = 0xE3;
        r.w = 0x20;
        r.h = 1;
        Paleta_Tine(g_paleta_salpicadura, 0x20, TINTE_VERDE, 0x64);
        LoadImage(&r, (unsigned long *)g_paleta_trabajo);
        DrawSync(0);
        r.x = 0x39D;
        r.y = 0xE4;
        r.w = 0x63;
        r.h = 1;
        Paleta_Tine(g_paleta_sangre, 0x63, TINTE_VERDE, 0x64);
        LoadImage(&r, (unsigned long *)g_paleta_trabajo);
        DrawSync(0);
        g_sangre_normal = 0;
    } else if (g_sangre_normal == 0) {
        g_sangre_normal = 1;
        r.x = 0x320;
        r.y = 0xE3;
        r.w = 0x20;
        r.h = 1;
        Paleta_Tine(g_paleta_salpicadura, 0x20, TINTE_NINGUNO, 0);
        LoadImage(&r, (unsigned long *)g_paleta_trabajo);
        DrawSync(0);
        r.x = 0x39D;
        r.y = 0xE4;
        r.w = 0x63;
        r.h = 1;
        Paleta_Tine(g_paleta_sangre, 0x63, TINTE_NINGUNO, 0);
        LoadImage(&r, (unsigned long *)g_paleta_trabajo);
        DrawSync(0);
    }
}
