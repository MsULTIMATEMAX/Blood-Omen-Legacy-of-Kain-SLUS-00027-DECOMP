#include "funciones.h"

/* 0x8001AE5C: lee la imagen TIM name de PILL.BIG en t (pixeles en
 * g_bufer_trabajo, paleta en g_imagen_paleta), sube la paleta con LoadClut en (cx, cy)
 * (el color 0x1041 se marca con el bit 0x8000; MALEKS y BIGSPELS suben una
 * copia toda marcada en (cx, cy + 1), POWERUP y NUPPIES en (0x300, 0xF9)) y
 * los pixeles con LoadTPage. Si no caben en el bufer de 8 KB lee el resto del
 * CD directamente. */
void Imagen_Carga(ImagenTIM *t, char *name, int tp, int abr, int x, int y, int w, int h,
                   int cx, int cy)
{
    long cab[2];
    short *p;
    char *q;
    int clase;
    int i;
    int len;
    int n;
    int l;

    t->pixeles = (unsigned long *)g_bufer_trabajo;
    t->paleta = (unsigned long *)g_imagen_paleta;
    clase = 0;
    if (strcmp("MALEKS.TIM", name) == 0 || strcmp("BIGSPELS.TIM", name) == 0) {
        clase = 4;
    } else if (strcmp("POWERUP.TIM", name) == 0 || strcmp("NUPPIES.TIM", name) == 0) {
        clase = 5;
    }
    g_leido = 0;
    Sprite_AbreArchivo(name);
    DrawSync(0);
    Pill_LeeSectores(4, g_bufer_lectura, CdlModeSpeed);
    Sprite_LeeBytes(&cab[0], 4);
    Sprite_LeeBytes(t, 4);
    if (t->mode & 8) {
        Sprite_LeeBytes(&cab[1], 4);
        Sprite_LeeBytes(&cab[0], 2);
        Sprite_LeeBytes(&cab[0], 2);
        Sprite_LeeBytes(&cab[0], 2);
        Sprite_LeeBytes(&cab[0], 2);
        Sprite_LeeBytes(t->paleta, cab[1] - 12);
        p = (short *)t->paleta;
        for (i = 0; i < 0x100; i++, p++) {
            if (*p == 0x1041) {
                *p |= 0x8000;
            }
        }
        LoadClut(t->paleta, cx, cy);
        if (clase == 4 || clase == 5) {
            p = (short *)t->paleta;
            for (i = 0; i < 0x100; i++, p++) {
                *p |= 0x8000;
            }
            if (clase == 4) {
                LoadClut(t->paleta, cx, cy + 1);
            } else if (clase == 5) {
                LoadClut(t->paleta, 0x300, 0xF9);
            }
        }
    }
    Sprite_LeeBytes(&cab[1], 4);
    Sprite_LeeBytes(&cab[0], 2);
    Sprite_LeeBytes(&cab[0], 2);
    Sprite_LeeBytes(&cab[0], 2);
    Sprite_LeeBytes(&cab[0], 2);
    len = cab[1] - 12;
    l = cab[1] - 0x200C;
    q = (char *)t->pixeles;
    n = l + g_leido;
    if (n > 0) {
        Sprite_LeeBytes(q, MIN(n, 0x2000 - g_leido));
        q += len - n;
        Pill_MueveLector(g_pill_posicion + 0x2000);
        Pill_LeeSectores((n >> 11) + 1, q, CdlModeSpeed);
    } else {
        Sprite_LeeBytes(q, len);
    }
    if (cab[1] - 12 > 0x10000) {
        cab[1] = 0;
    }
    LoadTPage(t->pixeles, tp, abr, x, y, w, h);
    DrawSync(0);
}
