#include "variables.h"

/* 0x80040698: tapa en el mapa de secciones que carga Plano_Prepara las que Kain
 * no conoce (g_secciones_vistas a 0). El mapa es una cuadricula de 10 x 9 secciones de
 * 50 x 50 pixeles que empieza en (42, 20) y esta en la VRAM en dos mitades: las
 * filas 0 a 3 en (0, 0x100) (pag 0) y las 4 a 8 en (0x200, 0x100) (pag 1).
 * Dibuja siempre con el mismo TILE semitransparente casi negro, dos veces:
 * - los bordes del mapa, a la izquierda y arriba;
 * - la seccion entera, si no se conoce;
 * - si se conoce, una franja por cada lado que da a una que no, linea a linea,
 *   con un grueso que va y viene entre minimo / 4 y maximo / 4 y un poco de azar;
 *   y la esquina de 8 x 8 en diagonal si solo falta la seccion de esa esquina.
 * Lo que pasa de y = 200 en la primera mitad sigue arriba en la segunda. */
void Plano_TapaDesconocidas(void)
{
    DRAWENV env;
    TILE tile;
    int esquina, maximo, minimo;
    int ini, fin;
    int x, y, yb;
    int pag, sec, col;
    int grueso, paso, azar;
    int sigue; /* pixeles ya dibujados al pasar a la otra mitad */
    int abajo; /* 1: la franja de abajo cae en la otra mitad */
    short i;

    SetTile(&tile);
    SetSemiTrans(&tile, 1);
    SetShadeTex(&tile, 0);
    tile.r0 = 8;
    tile.g0 = 8;
    tile.b0 = 8;
    for (pag = 0; pag < 2; pag++) {
        esquina = 8;
        maximo = 32;
        minimo = 7;
        if (pag == 1) {
            SetDefDrawEnv(&env, 0x200, 0x100, 0x200, 0x100);
            env.tpage = GetTPage(COLORES_8BITS, MEZCLA_MITAD, 0x340, 0);
            PutDrawEnv(&env);
            ini = 40;
            fin = 90;
        } else {
            SetDefDrawEnv(&env, 0, 0x100, 0x200, 0x100);
            env.tpage = GetTPage(COLORES_8BITS, MEZCLA_MITAD, 0x340, 0);
            PutDrawEnv(&env);
            ini = 0;
            fin = 40;
        }
        for (sec = ini; sec < fin; sec++) {
            col = sec % 10;
            if (pag == 1) {
                int xb = (sec - 40) % 10 * 50;

                x = xb + 42;
                yb = (sec - 40) / 10 * 50;
                y = yb + 20;
                if (col == 0) {
                    tile.x0 = xb;
                    tile.y0 = yb;
                    tile.w = 42;
                    tile.h = 50;
                    DrawPrim(&tile);
                    DrawPrim(&tile);
                }
                if (sec < 50 && g_secciones_vistas[sec - 10] == 0) {
                    tile.x0 = x;
                    tile.y0 = yb;
                    tile.w = 50;
                    tile.h = 20;
                    DrawPrim(&tile);
                    DrawPrim(&tile);
                }
            } else {
                int xb = col * 50;

                x = xb + 42;
                yb = sec / 10 * 50;
                y = yb + 20;
                if (col == 0) {
                    tile.x0 = xb;
                    tile.y0 = yb;
                    tile.w = 42;
                    tile.h = 50;
                    DrawPrim(&tile);
                    DrawPrim(&tile);
                }
                if (sec < 10) {
                    tile.x0 = x;
                    tile.y0 = yb;
                    tile.w = 50;
                    tile.h = 20;
                    DrawPrim(&tile);
                    DrawPrim(&tile);
                }
            }
            if (g_secciones_vistas[sec] != 0) {
                if (g_secciones_vistas[sec + 1] != 0 && g_secciones_vistas[sec + 10] != 0
                    && g_secciones_vistas[sec + 11] == 0) {
                    for (i = 0; i < esquina; i++) {
                        azar = rand() % 3;
                        tile.x0 = i + (x + 50 - esquina);
                        tile.y0 = y + 50 - i - azar;
                        tile.w = 1;
                        tile.h = i + azar;
                        DrawPrim(&tile);
                        DrawPrim(&tile);
                    }
                }
                if (col > 0 && sec > 0 && g_secciones_vistas[sec - 1] != 0
                    && g_secciones_vistas[sec + 10] != 0 && g_secciones_vistas[sec + 9] == 0) {
                    for (i = 0; i < esquina; i++) {
                        azar = rand() % 3;
                        tile.x0 = i + x;
                        tile.y0 = i + (y + 50 - esquina) - azar;
                        tile.w = 1;
                        tile.h = esquina - i + azar;
                        DrawPrim(&tile);
                        DrawPrim(&tile);
                    }
                }
                if (col > 0 && sec > 10 && g_secciones_vistas[sec - 1] != 0
                    && g_secciones_vistas[sec - 10] != 0 && g_secciones_vistas[sec - 11] == 0) {
                    for (i = 0; i < esquina; i++) {
                        azar = rand() % 3;
                        tile.x0 = i + x;
                        tile.y0 = y;
                        tile.w = 1;
                        tile.h = esquina - i + azar;
                        DrawPrim(&tile);
                        DrawPrim(&tile);
                    }
                }
                if (sec >= 10 && g_secciones_vistas[sec + 1] != 0 && g_secciones_vistas[sec - 10] != 0
                    && g_secciones_vistas[sec - 9] == 0) {
                    for (i = 0; i < esquina; i++) {
                        azar = rand() % 3;
                        tile.x0 = i + (x + 50 - esquina);
                        tile.y0 = y;
                        tile.w = 1;
                        tile.h = i + azar;
                        DrawPrim(&tile);
                        DrawPrim(&tile);
                    }
                }
                sigue = 0;
                if (col == 9 || g_secciones_vistas[sec + 1] == 0) {
                    grueso = maximo;
                    paso = -1;
                    for (i = 0; i < 50; i++) {
                        if (grueso > maximo || grueso < minimo) {
                            paso = -paso;
                        }
                        azar = rand() % 3;
                        if (pag == 0 && sigue == 0 && y + i > 200) {
                            SetDefDrawEnv(&env, 0x200, 0x100, 0x200, 0x100);
                            PutDrawEnv(&env);
                            sigue = i;
                        }
                        if (sigue == 0) {
                            tile.x0 = x + 50 - (grueso >> 2);
                            tile.y0 = i + y;
                        } else {
                            tile.x0 = x + 50 - (grueso >> 2);
                            tile.y0 = i - sigue;
                        }
                        tile.w = (grueso >> 2) + azar;
                        tile.h = 1;
                        DrawPrim(&tile);
                        DrawPrim(&tile);
                        grueso += paso;
                    }
                    if (sigue != 0) {
                        SetDefDrawEnv(&env, 0, 0x100, 0x200, 0x100);
                        PutDrawEnv(&env);
                    }
                }
                sigue = 0;
                if (col == 0 || g_secciones_vistas[sec - 1] == 0) {
                    grueso = maximo;
                    paso = -1;
                    for (i = 0; i < 50; i++) {
                        if (grueso > maximo || grueso < minimo) {
                            paso = -paso;
                        }
                        azar = rand() % 3;
                        if (pag == 0 && sigue == 0 && y + i > 200) {
                            SetDefDrawEnv(&env, 0x200, 0x100, 0x200, 0x100);
                            PutDrawEnv(&env);
                            sigue = i;
                        }
                        if (sigue == 0) {
                            tile.x0 = x;
                            tile.y0 = i + y;
                        } else {
                            tile.x0 = x;
                            tile.y0 = i - sigue;
                        }
                        tile.w = (grueso >> 2) + azar;
                        tile.h = 1;
                        DrawPrim(&tile);
                        DrawPrim(&tile);
                        grueso += paso;
                    }
                    if (sigue != 0) {
                        SetDefDrawEnv(&env, 0, 0x100, 0x200, 0x100);
                        PutDrawEnv(&env);
                    }
                }
                if (sec <= 10 || g_secciones_vistas[sec - 10] == 0) {
                    grueso = maximo;
                    paso = -1;
                    for (i = 0; i < 50; i++) {
                        if (grueso > maximo || grueso < minimo) {
                            paso = -paso;
                        }
                        azar = rand() % 3;
                        tile.x0 = i + x;
                        tile.y0 = y;
                        tile.w = 1;
                        tile.h = (grueso >> 2) + azar;
                        DrawPrim(&tile);
                        DrawPrim(&tile);
                        grueso += paso;
                    }
                }
                abajo = 0;
                if (sec >= 80 || g_secciones_vistas[sec + 10] == 0) {
                    grueso = maximo;
                    paso = -1;
                    if (pag == 0 && y + 50 - (grueso >> 2) > 200) {
                        SetDefDrawEnv(&env, 0x200, 0x100, 0x200, 0x100);
                        PutDrawEnv(&env);
                        abajo = 1;
                    }
                    for (i = 0; i < 50; i++) {
                        if (grueso > maximo || grueso < minimo) {
                            paso = -paso;
                        }
                        azar = rand() % 3;
                        if (abajo == 0) {
                            tile.x0 = i + x;
                            tile.y0 = y + 50 - (grueso >> 2) - azar;
                        } else {
                            tile.x0 = i + x;
                            tile.y0 = 20 - (grueso >> 2) - azar;
                        }
                        tile.w = 1;
                        tile.h = (grueso >> 2) + azar;
                        DrawPrim(&tile);
                        DrawPrim(&tile);
                        grueso += paso;
                    }
                    if (abajo != 0) {
                        SetDefDrawEnv(&env, 0, 0x100, 0x200, 0x100);
                        PutDrawEnv(&env);
                    }
                }
            } else {
                tile.x0 = x;
                tile.y0 = y;
                tile.w = 50;
                tile.h = 50;
                DrawPrim(&tile);
                DrawPrim(&tile);
            }
        }
    }
}
