/* 0x8003E6C4-0x8003F46C: la cruz de cinco objetos de las listas rapidas. */
#include "funciones.h"

/* 0x8003E6C4: dibuja los 5 objetos de la lista n de g_rapidas en cruz (tablas x e y locales): sube
 * su imagen y su paleta (fila (0x300, 0xE0), en gris salvo el elegido g_rapidas_elegida[n]) y
 * dibuja el sprite g_sprite_rapida_objeto. Con RAPIDA_OBJETOS dibuja tambien g_marcador_modos[2] y,
 * con el sprite g_sprite_rapida_cifras, las dos cifras de g_hechizo_cargas del objeto. */
void Inventario_DibujaRapida(int n)
{
    long x[5] = { 102, 102, 143, 102, 61 };
    long y[5] = { 102, 61, 102, 143, 102 };
    RECT r;
    int i;

    r.x = 0x300;
    r.y = 0xE0;
    r.w = 0x100;
    r.h = 1;
    for (i = 0; i < 5; i++) {
        if (g_rapidas[n][i] == HUECO_VACIO) {
            continue;
        }
        Inventario_SubeImagen(&g_rapida_fichas[g_rapidas[n][i]], g_rapida_pixeles);
        g_sprite_rapida_objeto.x0 = x[i];
        g_sprite_rapida_objeto.y0 = y[i];
        Paleta_SubeRGB(&r, g_rapida_fichas[g_rapidas[n][i]].paleta, i != g_rapidas_elegida[n]);
        PutDrawEnv(&g_bufer->draw);
        DrawPrim(&g_sprite_rapida_objeto);
        if (n == RAPIDA_OBJETOS) {
            DrawPrim(&g_marcador_modos[2]);
            g_sprite_rapida_cifras.clut = 0x37F0;
            g_sprite_rapida_cifras.w = 7;
            g_sprite_rapida_cifras.h = 9;
            g_sprite_rapida_cifras.u0 = (g_hechizo_cargas[g_rapidas[RAPIDA_OBJETOS][i]] / 10) * 7 + 0x3A;
            g_sprite_rapida_cifras.v0 = 0xE7;
            g_sprite_rapida_cifras.x0 = x[i] + 0x16;
            g_sprite_rapida_cifras.y0 = y[i] + 0x1B;
            DrawPrim(&g_sprite_rapida_cifras);
            g_sprite_rapida_cifras.u0 = (g_hechizo_cargas[g_rapidas[RAPIDA_OBJETOS][i]] % 10) * 7 + 0x3A;
            g_sprite_rapida_cifras.v0 = 0xE7;
            g_sprite_rapida_cifras.x0 = x[i] + 0x1D;
            g_sprite_rapida_cifras.y0 = y[i] + 0x1B;
            DrawPrim(&g_sprite_rapida_cifras);
        }
    }
}

/* 0x8003E9B0: prepara a Kain para el hechizo elegido, g_hechizo. Pone tipo_hechizo desde
 * g_hechizo_propio (si cambia y su forma no es FORMA_HACHA ni FORMA_ESPADA_ALMAS, llama a
 * Sprite_LeeConjuro(tipo_hechizo)). Si es de los que se lanzan, guarda su numero en tipo_efecto de
 * Kain y carga su dibujo con Sprite_CargaProyectil; si actua sobre Kain, en g_efecto_kain->tipo y
 * con Sprite_CargaHechizo (REPEL no carga nada). */
void Hechizo_Elige(void)
{
    if (g_kain->tipo_hechizo != g_hechizo_propio[g_hechizo]) {
        g_kain->tipo_hechizo = g_hechizo_propio[g_hechizo];
        if (g_kain->forma != FORMA_HACHA && g_kain->forma != FORMA_ESPADA_ALMAS) {
            Sprite_LeeConjuro(g_kain->tipo_hechizo);
        }
    }
    switch (g_hechizo) {
    case HECHIZO_STUN:
        g_kain->tipo_efecto = PROYECTIL_STUN;
        Sprite_CargaProyectil();
        break;
    case HECHIZO_SPWRACK:
        g_kain->tipo_efecto = PROYECTIL_SPWRACK;
        Sprite_CargaProyectil();
        break;
    case HECHIZO_BLDGOUT:
        g_kain->tipo_efecto = PROYECTIL_BLDGOUT;
        Sprite_CargaProyectil();
        break;
    case HECHIZO_SPDEATH:
        g_kain->tipo_efecto = PROYECTIL_SPDEATH;
        Sprite_CargaProyectil();
        break;
    case HECHIZO_ENERBOLT:
        g_kain->tipo_efecto = PROYECTIL_ENERBOLT;
        Sprite_CargaProyectil();
        break;
    case HECHIZO_SLOWCHAR:
        g_kain->tipo_efecto = PROYECTIL_SLOWCHAR;
        Sprite_CargaProyectil();
        break;
    case HECHIZO_CONTROL:
        g_kain->tipo_efecto = PROYECTIL_CONTROL;
        Sprite_CargaProyectil();
        break;
    case HECHIZO_FLAY:
        g_kain->tipo_efecto = PROYECTIL_FLAY;
        Sprite_CargaProyectil();
        break;
    case HECHIZO_IMPLODE:
        g_kain->tipo_efecto = PROYECTIL_IMPLODE;
        Sprite_CargaProyectil();
        break;
    case HECHIZO_PUTRESCE:
        g_kain->tipo_efecto = PROYECTIL_PUTRESCE;
        Sprite_CargaProyectil();
        break;
    case HECHIZO_HATE:
        g_efecto_kain->tipo = PROPIO_HATE;
        Sprite_CargaHechizo();
        break;
    case HECHIZO_LITENING:
        g_efecto_kain->tipo = PROPIO_LITENING;
        Sprite_CargaHechizo();
        break;
    case HECHIZO_RESTORE:
        g_efecto_kain->tipo = PROPIO_RESTORE;
        Sprite_CargaHechizo();
        break;
    case HECHIZO_BLSHOWER:
    case HECHIZO_ANTITOXN:
        g_efecto_kain->tipo = PROPIO_BLSHOWER;
        Sprite_CargaHechizo();
        break;
    case HECHIZO_REPEL:
        g_efecto_kain->tipo = PROPIO_REPEL;
        break;
    case HECHIZO_DEATHMIX:
        g_efecto_kain->tipo = PROPIO_DEATHMIX;
        Sprite_CargaHechizo();
        break;
    case HECHIZO_LIGHT:
        g_efecto_kain->tipo = PROPIO_LIGHT;
        Sprite_CargaHechizo();
        break;
    case HECHIZO_TELEPORT:
        g_efecto_kain->tipo = PROPIO_TELEPORT;
        Sprite_CargaHechizo();
        break;
    case HECHIZO_STOPTIME:
        g_efecto_kain->tipo = PROPIO_STOPTIME;
        Sprite_CargaHechizo();
        break;
    case HECHIZO_ENERBANK:
        g_efecto_kain->tipo = PROPIO_ENERBANK;
        Sprite_CargaHechizo();
        break;
    }
}

/* 0x8003EBB8: dibuja el objeto elegido g_hechizo en su casilla de la pantalla, de 30 x 30 en
 * (0x10A, 0x96). La paleta es la 0x39F0 si se puede usar y la 0x3A30 si no. No se puede con
 * FORMA_HACHA, FORMA_ESPADA_ALMAS ni convertido en otra cosa. De los de RAPIDA_HECHIZOS, HATE no se
 * puede en la lucha con un jefe, TELEPORT con g_sin_teleport ni LITENING con g_mapa.interior, y a
 * los demas les hace falta energia (g_hechizo_coste). De los de RAPIDA_OBJETOS tiene que quedar
 * alguno, y escribe tambien cuantos quedan (dos cifras). Al final lo copia al otro bufer. */
void Marcador_DibujaElegido(void)
{
    int n = g_hechizo;
    RECT r;

    g_bufer->draw.tpage = g_inv_paginas[9];
    PutDrawEnv(&g_bufer->draw);
    if (g_kain->forma == FORMA_HACHA || g_kain->forma == FORMA_ESPADA_ALMAS || g_kain->forma >= FORMA_LOBO
        || (g_jefe != JEFE_NINGUNO && g_hechizo_gasta == RAPIDA_HECHIZOS && n == HECHIZO_HATE)
        || (g_sin_teleport != 0 && g_hechizo_gasta == RAPIDA_HECHIZOS && n == HECHIZO_TELEPORT)
        || (g_mapa.interior != 0 && g_hechizo_gasta == RAPIDA_HECHIZOS && n == HECHIZO_LITENING)) {
        g_sprite_rapida_cifras.clut = 0x3A30;
    } else if (g_hechizo_gasta == RAPIDA_HECHIZOS) {
        if (g_kain->energia < g_hechizo_coste[n] && g_hechizo_coste[n] != 0) {
            g_sprite_rapida_cifras.clut = 0x3A30;
        } else {
            g_sprite_rapida_cifras.clut = 0x39F0;
        }
    } else {
        if (g_hechizo_cargas[n] != 0) {
            g_sprite_rapida_cifras.clut = 0x39F0;
        } else {
            g_sprite_rapida_cifras.clut = 0x3A30;
        }
    }
    g_sprite_rapida_cifras.w = 0x1E;
    g_sprite_rapida_cifras.h = 0x1E;
    g_sprite_rapida_cifras.u0 = 0;
    g_sprite_rapida_cifras.v0 = 0xAA;
    g_sprite_rapida_cifras.x0 = 0x10A;
    g_sprite_rapida_cifras.y0 = 0x96;
    DrawPrim(&g_sprite_rapida_cifras);
    if (g_hechizo_gasta == RAPIDA_OBJETOS) {
        DrawPrim(&g_marcador_modos[2]);
        g_sprite_rapida_cifras.clut = 0x37F0;
        g_sprite_rapida_cifras.w = 7;
        g_sprite_rapida_cifras.h = 9;
        g_sprite_rapida_cifras.u0 = (g_hechizo_cargas[n] / 10) * 7 + 0x3A;
        g_sprite_rapida_cifras.v0 = 0xE7;
        g_sprite_rapida_cifras.x0 = 0x11A;
        g_sprite_rapida_cifras.y0 = 0xAB;
        DrawPrim(&g_sprite_rapida_cifras);
        g_sprite_rapida_cifras.u0 = (g_hechizo_cargas[n] % 10) * 7 + 0x3A;
        g_sprite_rapida_cifras.v0 = 0xE7;
        g_sprite_rapida_cifras.x0 = 0x121;
        g_sprite_rapida_cifras.y0 = 0xAB;
        DrawPrim(&g_sprite_rapida_cifras);
        DrawSync(0);
    }
    r.x = g_bufer->draw.clip.x + 0x10A;
    r.y = g_bufer->draw.clip.y + 0x96;
    r.w = 0x1E;
    r.h = 0x1E;
    MoveImage(&r, g_bufer->disp.disp.x + 0x10A, g_bufer->disp.disp.y + 0x96);
    DrawSync(0);
    PutDrawEnv(&g_bufer->mapa.draw2);
}

/* 0x8003EF0C: dibuja el marco de la cruz de 5 objetos de
 * Inventario_DibujaRapida: 5 cuadros TILE de 0x30 x 0x30 debajo de cada uno y
 * los trozos del borde con el sprite g_sprite_rapida_letras: 7 clases de trozo
 * (medidas w y h, dibujo en u y v), cada una en sus n posiciones x e y. Con a
 * va 57 pixeles a la izquierda y 39 mas abajo, con otro dibujo; con a y b
 * oscurece antes toda la columna izquierda (dos veces). */
void Inventario_DibujaMarcoRapida(int a, int b)
{
    unsigned char x[7][8] = {
        { 102, 143, 61, 102, 143, 184, 102, 143 },
        { 68, 68, 109, 109, 109, 109, 150, 150 },
        { 102, 61, 0, 0, 0, 0, 0, 0 },
        { 102, 102, 143, 143, 0, 0, 0, 0 },
        { 143, 184, 0, 0, 0, 0, 0, 0 },
        { 61, 102, 0, 0, 0, 0, 0, 0 },
        { 143, 184, 0, 0, 0, 0, 0, 0 },
    };
    unsigned char y[7][8] = {
        { 68, 68, 109, 109, 109, 109, 150, 150 },
        { 102, 143, 61, 102, 143, 184, 102, 143 },
        { 61, 102, 0, 0, 0, 0, 0, 0 },
        { 102, 143, 102, 143, 0, 0, 0, 0 },
        { 61, 102, 0, 0, 0, 0, 0, 0 },
        { 143, 184, 0, 0, 0, 0, 0, 0 },
        { 184, 143, 0, 0, 0, 0, 0, 0 },
    };
    unsigned char n[7] = { 8, 8, 2, 4, 2, 2, 2 };
    short u[7] = { 0, 0, 0, 7, 14, 0, 14 };
    short v[7] = { 162, 197, 205, 205, 205, 212, 212 };
    unsigned char w[7] = { 7, 34, 7, 7, 7, 7, 7 };
    unsigned char h[7] = { 34, 7, 7, 7, 7, 7, 7 };
    long cx[5] = { 102, 102, 143, 102, 61 };
    long cy[5] = { 102, 61, 102, 143, 102 };
    TILE t;
    int dx = 0;
    int dy = 0;
    int dv = 0;
    short i;
    short j;

    SetTile(&t);
    t.r0 = 0;
    t.g0 = 0;
    t.b0 = 8;
    if (a != 0) {
        dx = -57;
        dv = -19;
        dy = 39;
        if (b != 0) {
            t.w = 0x7A;
            t.h = 0xF0;
            t.x0 = 0;
            t.y0 = 0;
            setSemiTrans(&t, 1);
            DrawPrim(&t);
            DrawPrim(&t);
        }
    }
    t.w = 0x30;
    t.h = 0x30;
    setSemiTrans(&t, 0);
    for (i = 0; i < 5; i++) {
        t.x0 = cx[i] - 6 + dx;
        t.y0 = cy[i] - 6 + dy;
        DrawPrim(&t);
    }
    for (i = 0; i < 7; i++) {
        g_sprite_rapida_letras.w = w[i];
        g_sprite_rapida_letras.h = h[i];
        g_sprite_rapida_letras.u0 = u[i];
        g_sprite_rapida_letras.v0 = v[i] + dv;
        for (j = 0; j < n[i]; j++) {
            g_sprite_rapida_letras.x0 = x[i][j] - 6 + dx;
            g_sprite_rapida_letras.y0 = y[i][j] - 6 + dy;
            DrawPrim(&g_sprite_rapida_letras);
        }
    }
}
