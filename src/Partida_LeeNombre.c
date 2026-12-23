#include "variables.h"

/* Del espacio a la ~, en Shift-JIS y con los dos bytes al reves: el espacio, 0x8140, es 0x4081 */
short g_letras_sjis[0x5F] = {
    0x4081, 0x4981, 0x6881, 0x9481, 0x9081, 0x9381, 0x9581, 0x6681,
    0x6981, 0x6A81, 0x9681, 0x7B81, 0x4381, 0x7C81, 0x4481, 0x5E81,
    0x4F82, 0x5082, 0x5182, 0x5282, 0x5382, 0x5482, 0x5582, 0x5682,
    0x5782, 0x5882, 0x4681, 0x4781, 0x7181, 0x8181, 0x7281, 0x4881,
    0x9781, 0x6082, 0x6182, 0x6282, 0x6382, 0x6482, 0x6582, 0x6682,
    0x6782, 0x6882, 0x6982, 0x6A82, 0x6B82, 0x6C82, 0x6D82, 0x6E82,
    0x6F82, 0x7082, 0x7182, 0x7282, 0x7382, 0x7482, 0x7582, 0x7682,
    0x7782, 0x7882, 0x7982, 0x6D81, 0x8F81, 0x6E81, 0x4F81, 0x5181,
    0x6581, 0x8182, 0x8282, 0x8382, 0x8482, 0x8582, 0x8682, 0x8782,
    0x8882, 0x8982, 0x8A82, 0x8B82, 0x8C82, 0x8D82, 0x8E82, 0x8F82,
    0x9082, 0x9182, 0x9282, 0x9382, 0x9482, 0x9582, 0x9682, 0x9782,
    0x9882, 0x9982, 0x9A82, 0x6F81, 0x6281, 0x7081, 0x5081
};

/* 0x80060258: pasa a letras normales, en g_partidas_nombre[n], el nombre de la partida
 * guardada g_partida (desde el byte 4, con dos bytes por letra). Si el bit 7 del
 * primer byte esta puesto, busca cada letra en la tabla g_letras_sjis (hasta 32;
 * posicion + 0x20, o sin sumar nada de 0x41 a 0x5A, que son las minusculas: salen
 * en mayusculas; las que no estan, un espacio). Si no, son letras normales
 * seguidas y solo pasa las minusculas a mayusculas. */
void Partida_LeeNombre(unsigned char n)
{
    short *s;
    int i;
    int j;
    int k;
    unsigned char hay;
    unsigned char a;
    unsigned char b;

    s = (short *)(g_partida + 4);
    j = 0;
    if (*s & 0x80) {
        for (i = 0; i < 0x20; i++) {
            hay = 0;
            for (k = 0; k < 0x5F; k++) {
                if (*s == g_letras_sjis[k]) {
                    hay = 1;
                    if (k >= 0x41 && k <= 0x5A) {
                        g_partidas_nombre[n][j] = k;
                    } else {
                        g_partidas_nombre[n][j] = k + 0x20;
                    }
                    break;
                }
            }
            s++;
            if (hay == 0) {
                g_partidas_nombre[n][j] = ' ';
            }
            j++;
            if (*s == 0) {
                break;
            }
        }
    } else {
        while (*s != 0) {
            b = (*s & 0xFF00) >> 8;
            a = *s;
            if (b >= 'a' && b <= 'z') {
                b -= 0x20;
            }
            if (a >= 'a' && a <= 'z') {
                a -= 0x20;
            }
            s++;
            g_partidas_nombre[n][j++] = a;
            g_partidas_nombre[n][j++] = b;
        }
    }
}
