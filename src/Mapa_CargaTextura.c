#include "funciones.h"

unsigned char *g_ctm_comprimido; /* textura .CTM del mapa tal como viene en PILL.BIG (Mapa_CargaTextura) */
unsigned char *g_ctm_descomprimido; /* textura .CTM del mapa ya descomprimida */

/* 0x8001B4E4: carga la textura de casillas GAME/<name> (.CTM): la descomprime
 * (Lzss_Descomprime), sube la paleta a (cx, cy) y los pixeles, de w x h, a la
 * pagina (x, y). A algunos colores les pone el bit 15 (semitransparente): el
 * 0x1041 siempre y, segun el archivo, otros o los ultimos de la paleta. Si la
 * pagina es una de g_huecos_x apunta en g_huecos_modo su semitransparencia. Con
 * segundo usa otro bufer. a7 no se usa. */
void Mapa_CargaTextura(char *name, int x, int y, int w, int h, int cx, int cy, int a7, int segundo)
{
    char ruta[80];
    int clase;
    int i;
    int k;
    short *clut;
    short *c;
    clase = 0;
    k = -1;

    if (strcmp("GRP00043.CTM", name) == 0 || strcmp("GRP00044.CTM", name) == 0) {
        clase = 1;
    } else if (strcmp("GRP00034.CTM", name) == 0) {
        clase = 2;
    } else if (strcmp("GRP00124.CTM", name) == 0 || strcmp("GRP00125.CTM", name) == 0
               || strcmp("GRP00126.CTM", name) == 0 || strcmp("GRP00128.CTM", name) == 0
               || strcmp("GRP00127.CTM", name) == 0) {
        clase = 3;
    } else if (strcmp("GRP00079.CTM", name) == 0 || strcmp("GRP00080.CTM", name) == 0
               || strcmp("GRP00081.CTM", name) == 0) {
        clase = 4;
    }
    if (segundo) {
        g_ctm_comprimido = g_bufer_pixeles;
    } else {
        g_ctm_comprimido = (unsigned char *)g_sistemas;
    }
    strcpy(ruta, "GAME/");
    strcat(ruta, name);
    Pill_CargaArchivo(ruta, g_ctm_comprimido, 0);
    DrawSync(0);
    Lzss_Descomprime(g_ctm_comprimido + 4, g_pill_tamano, g_bufer_trabajo);
    g_ctm_descomprimido = g_bufer_trabajo;
    clut = (short *)(g_bufer_trabajo + 0x14);
    c = clut;
    for (i = 0; i < 256; i++, c++) {
        if (*c == 0x1041) {
            *c |= 0x8000;
        }
        if (clase == 2) {
            if (*c == 0xD61 || *c == 0x25E7 || *c == 0x19A4 || *c == 0xD21) {
                *c |= 0x8000;
            }
        } else if (clase == 1) {
            if (*c == 0x35AD) {
                *c |= 0x8000;
            }
        }
    }
    if (clase == 3) {
        c = clut + 0xE0;
        for (i = 0xE0; i < 256; i++, c++) {
            *c |= 0x8000;
        }
    } else if (clase == 4) {
        c = clut + 0xEE;
        for (i = 0xEE; i < 256; i++, c++) {
            if (!(i & 1)) {
                *c |= 0x8000;
            }
        }
    }
    LoadClut((unsigned long *)clut, cx, cy);
    LoadTPage((unsigned long *)(g_ctm_descomprimido + 0x220), COLORES_8BITS, MEZCLA_MITAD, x, y, w, h);
    do {
        k++;
    } while (g_huecos_x[k] != x && k < 8);
    if (k < 8) {
        if (clase == 3) {
            g_huecos_modo[k] = MEZCLA_SUMA_CUARTO;
        } else {
            g_huecos_modo[k] = MEZCLA_MITAD;
        }
    }
}
