/* 0x8006E10C-0x8006E348: dar formato a una tarjeta y leer su lista de archivos. */
#include "funciones.h"

/* 0x8006E10C: da formato a la tarjeta de memoria de la ranura n ("bu00:" o
 * "bu10:"). Devuelve 4 si sale bien y 1 si no. */
signed char Tarjeta_Formatea(int n)
{
    char nombre[] = "bu00:";
    int r;

    if (n == 0) {
        nombre[2] = '0';
    } else {
        nombre[2] = '1';
    }
    r = format(nombre);
    if (r != 1) {
        return TARJETA_FALLA;
    }
    return TARJETA_CABE;
}

/* 0x8006E180: lee la lista de archivos de la tarjeta de memoria g_ranura (1:
 * "bu00:"; si no, "bu10:"). Deja sus nombres en g_archivos, un 1 en g_archivos_estado
 * por cada uno, su primer bloque (de 8192 bytes) en g_archivos_bloque y cuantos hay en
 * g_num_archivos; los nombres que sobran quedan con '!' en la primera letra.
 * Devuelve 0, o 1 si no encuentra ninguno. */
int Tarjeta_ListaArchivos(void)
{
    struct DIRENTRY dir;
    char nombre[6];
    int n;
    int i;
    int extra;
    unsigned char *bloque;

    n = 0;
    memset(g_archivos, 0, 300);
    memset(g_archivos_estado, 0, 0xF);
    for (i = 15, bloque = &g_archivos_bloque[15]; i >= 0; i--) {
        *bloque-- = i;
    }
    if (g_ranura == 1) {
        strcpy(nombre, "bu00:");
    } else {
        strcpy(nombre, "bu10:");
    }
    if (firstfile(nombre, &dir) == &dir) {
        do {
            g_archivos_estado[n] = ARCHIVO_NUESTRO;
            strcpy(&g_archivos[n * 20], dir.name);
            n++;
            /* los archivos de mas de un bloque retrasan a los siguientes */
            extra = dir.size / 8192 - 1;
            if (extra > 0) {
                for (i = n; i < 16; i++) {
                    g_archivos_bloque[i] += extra;
                }
            }
        } while (nextfile(&dir) == &dir);
        g_num_archivos = n;
        for (i = n; i < 15; i++) {
            g_archivos[i * 20] = '!';
        }
        return 0;
    }
    memset(g_archivos_estado, 0, 0xF);
    g_num_archivos = 0;
    return 1;
}
