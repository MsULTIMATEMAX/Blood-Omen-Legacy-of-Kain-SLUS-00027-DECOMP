/* 0x8006F308-0x800705E8: los creditos, la pantalla del final y el titulo de una partida
 * guardada. */
#include "funciones.h"

unsigned char g_creditos_cafe = 1; /* 1 hasta que sale MADE BY THIS PROJECT y suena el cafe */
unsigned char g_letra_pequena = 0; /* 1 para escribir con la letra pequena (Partida_EscribeNombre) */
short D_800A812E = 0; /* no la usa nadie */
unsigned char g_creditos_cuantas; /* cuantas frases de los creditos hay ahora en pantalla */

/* Los tres juegos de letras: el grande, el mediano (desde 58) y el pequeno (desde 116). Cada uno va de ! a Z,
 * y el pequeno sigue hasta la ~, sin las minusculas; 0 en las que no estan dibujadas */
unsigned char g_letras_ancho[184] = {
    5, 0, 0, 0, 0, 17, 5, 7, 7, 0, 0, 5, 9, 5, 12, 15, 9, 12, 12, 13,
    12, 12, 12, 12, 13, 6, 5, 0, 0, 0, 0, 0, 17, 13, 17, 20, 13, 13, 19, 19,
    8, 9, 18, 12, 23, 18, 19, 14, 20, 16, 11, 17, 17, 18, 23, 16, 16, 14,

    6, 0, 0, 0, 0, 14, 4, 7, 6, 0, 0, 5, 8, 5, 10, 12, 10, 11, 10, 12,
    11, 11, 11, 12, 11, 5, 4, 0, 0, 0, 0, 0, 16, 12, 15, 17, 12, 11, 16, 17,
    8, 8, 15, 11, 20, 16, 17, 12, 17, 14, 10, 14, 16, 16, 20, 16, 14, 14,

    3, 5, 5, 6, 8, 8, 2, 4, 4, 5, 6, 3, 4, 2, 7, 7, 4, 6, 6, 7,
    6, 7, 6, 6, 7, 2, 2, 6, 4, 6, 6, 9, 9, 8, 9, 11, 7, 7, 9, 9,
    4, 4, 9, 7, 12, 9, 10, 7, 10, 9, 6, 10, 9, 10, 12, 9, 8, 8, 3, 7,
    4, 8, 7, 3, 4, 2, 4, 6
};

/* 0x8006F308: los creditos: las frases de g_frases_final o, con otra distinto
 * de 0, las de g_frases_creditos con la cancion 4 o 5. Cada vuelta dibuja el
 * fondo y las frases (Creditos_DibujaFrases); al acabar la cuenta pone la
 * siguiente (Creditos_AnadeFrase). Entre una frase y otra pasan 22 vueltas, y
 * algunas mas segun el tipo ('0' o '1') de la que acaba de salir y el de la
 * siguiente. Acaba cuando no queda ninguna o con X. */
void Creditos_Muestra(int otra)
{
    int fin = 0;
    long n = 0;
    long espera[2] = { 22, 22 }; /* por tipo de letra */
    int cuenta;
    int primera;

    g_creditos_cafe = 1;
    g_letra_pequena = 0;
    Memoria_Borra(g_creditos_visibles, 0x78);
    g_creditos_cuantas = 0;
    if (otra == CREDITOS_PARTIDA) {
        Creditos_RellenaDatos();
    }
    PutDrawEnv(&g_bufer->draw);
    PutDispEnv(&g_bufer->disp);
    Creditos_CargaFondo(otra);
    Pantalla_CambiaBufer();
    Pantalla_CopiaVisible();
    if (otra != CREDITOS_PARTIDA) {
        primera = espera[g_frases_creditos[n][0] - '0'];
    } else {
        primera = espera[g_frases_final[n][0] - '0'];
    }
    cuenta = primera;
    Creditos_AnadeFrase(&n, otra);
    if (otra != CREDITOS_PARTIDA) {
        Audio_Empieza(rand() % 2 + 4, AUDIO_MUSICA);
    }
    while (g_creditos_cuantas != 0 && fin == 0) {
        MoveImage(&g_imagen_pantalla.rect, g_bufer->draw.clip.x, g_bufer->draw.clip.y);
        cuenta--;
        DrawSync(0);
        Creditos_DibujaFrases(otra);
        Pantalla_CambiaBufer();
        Pantalla_CopiaVisible();
        if (cuenta == 0) {
            Creditos_AnadeFrase(&n, otra);
            if (otra != CREDITOS_PARTIDA) {
                cuenta = espera[g_frases_creditos[n][0] - '0'];
            } else {
                cuenta = espera[g_frases_final[n][0] - '0'];
            }
            if (otra != CREDITOS_PARTIDA) {
                if (g_frases_creditos[n - 1][0] == '1') {
                    if (g_frases_creditos[n][0] == '0') {
                        cuenta += 10;
                    } else if (g_frases_creditos[n][0] == '1') {
                        cuenta += 1;
                    }
                } else if (g_frases_creditos[n][0] == '1') {
                    cuenta += 40;
                }
            } else {
                if (g_frases_final[n - 1][0] == '1') {
                    if (g_frases_final[n][0] == '0') {
                        cuenta += 10;
                    } else if (g_frases_final[n][0] == '1') {
                        cuenta += 1;
                    }
                } else if (g_frases_final[n][0] == '1') {
                    cuenta += 40;
                }
            }
        }
        Mando_Lee();
        if (otra != CREDITOS_PARTIDA) {
            Audio_Rellena();
        }
        if (PULSADO(PADRdown)) {
            fin = 1;
        }
    }
    if (otra != CREDITOS_PARTIDA) {
        Audio_Detiene();
    }
    Sonido_CargaTrueno(1);
}

/* 0x8006F6B8: dibuja las frases activas de g_creditos_visibles (Creditos_EscribeTexto) en su
 * altura, que baja de uno en uno: suben por la pantalla y al pasar de -9 se apagan y dejan el hueco
 * libre. Con CREDITOS_AUTORES el texto sale de g_frases_creditos y con CREDITOS_PARTIDA de
 * g_frases_final. */
void Creditos_DibujaFrases(int otra)
{
    FraseCreditos *m;
    int i;
    int paso = 1;

    m = g_creditos_visibles;
    for (i = 0; i < 20; i++, m++) {
        if (m->activo != 0) {
            if (m->y < -9) {
                m->activo = 0;
                g_creditos_cuantas--;
            } else {
                if (otra != CREDITOS_PARTIDA) {
                    Creditos_EscribeTexto(g_frases_creditos[m->id], m->x, m->y, 0);
                } else {
                    Creditos_EscribeTexto(g_frases_final[m->id], m->x, m->y, 0);
                }
                m->y -= paso;
            }
        }
    }
}

/* 0x8006F7C0: pone en pantalla la frase numero *n en el primer hueco libre de g_creditos_visibles.
 * Con CREDITOS_AUTORES la toma de g_frases_creditos y con CREDITOS_PARTIDA de g_frases_final; si es
 * "END" no hace nada. Creditos_MideTexto da el ancho, que se usa para centrarla. Despues pasa a la
 * siguiente (*n) y suma 1 a g_creditos_cuantas. Al llegar a "MADE BY THIS PROJECT" llama una sola
 * vez a Sonido_TocaCafe (pone g_creditos_cafe a 0). */
void Creditos_AnadeFrase(long *n, int a1)
{
    FraseCreditos *m;
    int i;
    int w;

    m = g_creditos_visibles;
    for (i = 0; i < 20; i++, m++) {
        if (strcmp(g_frases_creditos[*n], "0MADE BY THIS PROJECT") == 0 && g_creditos_cafe != 0) {
            g_creditos_cafe = 0;
            Sonido_TocaCafe();
        }
        if (m->activo == 0) {
            if ((strcmp(g_frases_creditos[*n], "END") != 0 && a1 != CREDITOS_PARTIDA) ||
                (strcmp(g_frases_final[*n], "END") != 0 && a1 == CREDITOS_PARTIDA)) {
                if (a1 != CREDITOS_PARTIDA) {
                    w = Creditos_MideTexto(g_frases_creditos[*n], g_frases_creditos[*n][0] - '0');
                } else {
                    w = Creditos_MideTexto(g_frases_final[*n], g_frases_final[*n][0] - '0');
                }
                if (w > 320) {
                    m->x = 0;
                } else {
                    m->x = (320 - w) >> 1;
                }
                m->y = 0xFA;
                m->id = *n;
                m->activo = 1;
                (*n)++;
                g_creditos_cuantas++;
                return;
            }
        }
    }
}

/* 0x8006F9C8: escribe el texto s desde (x, y0), hacia la derecha o, si alreves
 * vale 1, desde la ultima letra hacia la izquierda. Si no hay letra pequena, un
 * '0' al principio elige el tipo 0; 'c' y 's' son dibujos sueltos. */
void Creditos_EscribeTexto(unsigned char *s, int x, int y0, int alreves)
{
    unsigned char *p;
    int tabla;
    int fuente;
    int y;
    int d;

    p = s;
    tabla = 0;
    fuente = 1;
    y = y0;
    d = alreves;
    if (g_letra_pequena != 0) {
        fuente = 2;
        tabla = 0x74;
    } else if (*p == '0') {
        tabla = 0x3A;
        fuente = 0;
    }
    if (d == 1) {
        p = s + (strlen(s) - 1);
    }
    if (g_letra_pequena == 0) {
        p++;
    }
    do {
        if (*p == 0 || d != 0) {
            if (p < s || d != 1) {
                return;
            }
        }
        if (*p == ' ') {
            x += 5;
        } else if (*p == 'c' || *p == 's') {
            Creditos_DibujaLetra(*p, x, y, fuente);
            if (*p == 'c') {
                x += 25;
            } else {
                x += 20;
            }
        } else {
            Creditos_DibujaLetra(*p - '!', x, y, fuente);
            if (d == 0) {
                x += g_letras_ancho[*p - '!' + tabla] + 1;
            } else {
                p--;
                x -= g_letras_ancho[*p - '!' + tabla] + 1;
            }
        }
        if (d == 0) {
            p++;
        } else if (*p == ' ') {
            p--;
        }
    } while ((g_letra_pequena == 0 || x < 0xE2) && x >= -10 && x < 0x14B);
}

/* 0x8006FBCC: dibuja la letra c en (x, y) con el tipo de letra "fuente": 0
 * (g_poli_letra_chica, 12 por fila de 0x15 x 0x12), 1 (g_poli_letra_grande, 10
 * por fila de 0x18 x 0x16) o 2 (g_poli_lista, 10 por fila de 0xC x 0xB). 0x73 y
 * 0x63 son dos dibujos sueltos del primero. */
void Creditos_DibujaLetra(int c, int x, int y, int fuente)
{
    POLY_FT4 *p;
    int w;
    int h;
    int u;
    int v;

    w = 0x15;
    u = (c % 12) * w;
    h = 0x12;
    v = (c / 12) * h;
    p = &g_poli_letra_chica;
    if (c == 0x73) {
        w = 0x14;
        h = 0xD;
        u = 0;
        v = 0x5B;
    } else if (c == 0x63) {
        w = 0x19;
        h = 0xD;
        u = 0x14;
        v = 0x5B;
    } else if (fuente == 1) {
        w = 0x18;
        u = (c % 10) * w;
        h = 0x16;
        v = (c / 10) * h;
        p = &g_poli_letra_grande;
    } else if (fuente == 2) {
        w = 0xC;
        u = (c % 10) * w;
        h = 0xB;
        v = (c / 10) * h + 0x97;
        p = &g_poli_lista;
    }
    p->u0 = u;
    p->v0 = v;
    p->u1 = u + w;
    p->v1 = v;
    p->u2 = u;
    p->v2 = v + h;
    p->u3 = u + w;
    p->v3 = v + h;
    p->x0 = x;
    p->y0 = y;
    p->x1 = x + w;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y + h;
    p->x3 = x + w;
    p->y3 = y + h;
    DrawPrim(p);
}

/* 0x8006FD7C: carga los dos tipos de letra (CRDSMALL.TIM y CRDLARGE.TIM) y el
 * fondo, y dibuja el fondo: con otra distinto de 0, una imagen al azar de
 * CRDBK000.TIM a CRDBK009.TIM; con 0, la del final de la partida segun
 * g_final (VICTORY1.TIM, VICTORY2.TIM o GAMEOVER.TIM), con las dos primeras
 * frases a juego ("YOU ARE VICTORIOUS" o "YOU HAVE PERISHED"). */
void Creditos_CargaFondo(int otra)
{
    int n = Azar_Entre(0, 9);
    char nombre[15] = "CRDBK00";
    char ext[5] = ".TIM";

    /* "CRDBK00", la cifra y ".TIM" */
    memcpy(&nombre[8], ext, 4);
    nombre[7] = n % 10 + '0';
    Imagen_Carga(&g_imagen_tim, "CRDSMALL.TIM", COLORES_8BITS, MEZCLA_MITAD, 0x140, 0x100, 0x100, 0x100, 0x300, 0xD0);
    Poligono_IniciaFT4(&g_poli_letra_chica, 1, 1);
    g_poli_letra_chica.clut = 0x3430;
    g_poli_letra_chica.tpage = GetTPage(COLORES_8BITS, MEZCLA_MITAD, 0x140, 0x100);
    Imagen_Carga(&g_imagen_tim, "CRDLARGE.TIM", COLORES_8BITS, MEZCLA_MITAD, 0x1C0, 0x100, 0x100, 0x100, 0x300, 0xD1);
    Poligono_IniciaFT4(&g_poli_letra_grande, 1, 1);
    g_poli_letra_grande.clut = 0x3470;
    g_poli_letra_grande.tpage = GetTPage(COLORES_8BITS, MEZCLA_MITAD, 0x1C0, 0x100);
    if (otra != CREDITOS_PARTIDA) {
        Imagen_Lee(&g_imagen_pantalla, nombre);
        Sonido_CargaCafe();
    } else if (g_final == FINAL_VICTORY1) {
        strcpy(&g_frases_final[0][1], "YOU ARE");
        strcpy(&g_frases_final[1][1], "VICTORIOUS");
        Imagen_Lee(&g_imagen_pantalla, "VICTORY1.TIM");
    } else if (g_final == FINAL_VICTORY2) {
        strcpy(&g_frases_final[0][1], "YOU ARE");
        strcpy(&g_frases_final[1][1], "VICTORIOUS");
        Imagen_Lee(&g_imagen_pantalla, "VICTORY2.TIM");
    } else {
        strcpy(&g_frases_final[0][1], "YOU HAVE");
        strcpy(&g_frases_final[1][1], "PERISHED");
        Imagen_Lee(&g_imagen_pantalla, "GAMEOVER.TIM");
    }
    setRECT(&g_imagen_pantalla.rect, 0, 0x100, 0x140, 0xF0);
    LoadImage(&g_imagen_pantalla.rect, g_imagen_pantalla.pixeles);
    DrawSync(0);
    MoveImage(&g_imagen_pantalla.rect, g_bufer->draw.clip.x, g_bufer->draw.clip.y);
    DrawSync(0);
}

/* 0x800701BC: ancho en pixeles del texto s (desde el segundo caracter): 5 por
 * espacio y 1 + el ancho de cada letra en g_letras_ancho. Si a1 es 0 usa el juego
 * de letras que empieza 0x3A mas alla. */
int Creditos_MideTexto(unsigned char *s, int a1)
{
    int n;
    int juego;

    n = 0;
    s++;
    juego = a1 ? 0 : 0x3A;
    while (*s) {
        if (*s == ' ') {
            n += 5;
        } else {
            n += 1 + g_letras_ancho[*s - '!' + juego];
        }
        s++;
    }
    return n;
}

/* 0x8007022C: rellena las frases de g_frases_final que llevan un dato de la partida:
 * las que van tras "SLAYINGS", "MEALS", "MUTILATIONS" y "SECRETS" (hasta 4
 * cifras, sin ceros delante; la ultima acaba en " / 100" o, si es 0, dice
 * "NONE") y la de "PRESTIGE", el rango, que calcula igual que Resultados_Muestra. */
void Creditos_RellenaDatos(void)
{
    int v[4];
    char *rangos[11] = {
        "WHELP", "GIMP", "PRINCESS", "BRIDE", "PRINCE", "BLOOD HUNTER",
        "COUNT", "BARON", "OVERLORD", "SAINT", "DEVOURER OF WORLDS",
    };
    int i;
    int j;
    int k;
    int hay;

    v[0] = g_kain->muertes;
    v[1] = g_resultados[RESULTADO_COMIDAS];
    v[2] = g_kain->mutilaciones;
    v[3] = g_kain->secretos;
    g_frases_final[10][1] = 0;
    for (i = 0, j = 4; i < 4; i++, j += 2) {
        k = 1;
        hay = 0;
        memset(g_frases_final[j], 0, 25);
        strcpy(g_frases_final[j], "0 ");
        if (v[i] / 1000 != 0) {
            g_frases_final[j][k] = v[i] / 1000 + '0';
            k++;
            hay = 1;
        }
        if (v[i] / 100 % 10 != 0 || hay != 0) {
            g_frases_final[j][k] = v[i] / 100 % 10 + '0';
            k++;
            hay = 1;
        }
        if (v[i] / 10 % 10 != 0 || hay != 0) {
            g_frases_final[j][k] = v[i] / 10 % 10 + '0';
            k++;
        }
        g_frases_final[j][k] = v[i] % 10 + '0';
        if (i == 3) {
            if (v[3] == 0) {
                strcpy(&g_frases_final[j][1], "NONE");
            } else {
                strcat(g_frases_final[j], " / 100");
            }
        }
    }
    g_resultados[RESULTADO_RANGO] = (g_kain->secretos / 20 + 1) * g_kain->muertes / 1250;
    if (g_resultados[RESULTADO_RANGO] > 10) {
        g_resultados[RESULTADO_RANGO] = 10;
    }
    strcpy(&g_frases_final[12][1], rangos[g_resultados[RESULTADO_RANGO]]);
}

/* 0x800705A0: marca g_letra_pequena y llama a Creditos_EscribeTexto con el nombre de la
 * partida n (g_partidas_nombre[n]), 0x21, 0xD0 y 0. */
void Partida_EscribeNombre(int n)
{
    g_letra_pequena = 1;
    Creditos_EscribeTexto(g_partidas_nombre[n], 0x21, 0xD0, 0);
}
