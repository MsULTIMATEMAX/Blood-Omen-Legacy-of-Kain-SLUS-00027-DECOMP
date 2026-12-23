#include "variables.h"

/* 0x80068D74: elige al azar las 5 letras (a-z) del final del nombre de
 * archivo de la tarjeta (g_partida_nombre1 si g_ranura == 1, si no g_partida_nombre2;
 * posiciones 15 a 19) hasta que no coincidan con ninguno de los g_num_archivos
 * archivos de g_archivos. */
void Partida_EligeNombre(void)
{
    char *s;
    unsigned char i;
    unsigned char ok;

    s = g_partida_nombre2 + 5;
    if (g_ranura == 1) {
        s = g_partida_nombre1 + 5;
    }
    do {
        ok = 1;
        s[15] = rand() % 26 + 'a';
        s[16] = rand() % 26 + 'a';
        s[17] = rand() % 26 + 'a';
        s[18] = rand() % 26 + 'a';
        s[19] = rand() % 26 + 'a';
        for (i = 0; i < g_num_archivos; i++) {
            if (strncmp(s + 15, &g_archivos[i * 20 + 15], 5) == 0) {
                ok = 0;
                break;
            }
        }
    } while (ok == 0);
}
