/* 0x800197A4-0x8001AAF8: cargar los sprites de los personajes, de los efectos y de Kain, la
 * pantalla de carga y las paletas que cambian solas. */
#include "funciones.h"

/* Copia dentro de la VRAM w x h pixeles de (x_, y_) a (dx, dy). */
#define COPIA(x_, y_, w_, h_, dx, dy) \
    r.x = x_; \
    r.y = y_; \
    r.w = w_; \
    r.h = h_; \
    MoveImage(&r, dx, dy); \
    DrawSync(0)

/* 0x800197A4: g_sin_teleport = 1 si la pareja (a, b) esta en una lista fija
 * (a = 5, 44, 47 a 50, 60 o 61 con cualquier b; a = 14 con b = 0x15, 0x1F,
 * 0x29 o 0x33; a = 15 con 0x29; a = 29 con 9 o 0x16; a = 31 con 0; a = 41
 * con 0xC); si no, 0. HATE (0), LITENING (7) y
 * TELEPORT (12) no se pueden usar en todos los sitios: si el elegido es uno de
 * ellos y g_velo_cuenta = 0, lo vuelve a dibujar (Marcador_DibujaElegido). */
void Mapa_MiraTeleport(int a, int b)
{
    g_sin_teleport = 0;
    switch (a) {
    case 15:
        if (b == 0x29) {
            g_sin_teleport = 1;
        }
        break;
    case 29:
        if (b == 9 || b == 0x16) {
            g_sin_teleport = 1;
        }
        break;
    case 14:
        if (b == 0x15 || b == 0x1F || b == 0x29 || b == 0x33) {
            g_sin_teleport = 1;
        }
        break;
    case 41:
        if (b == 0xC) {
            g_sin_teleport = 1;
        }
        break;
    case 31:
        if (b != 0) {
            break;
        }
    case 5:
    case 44:
    case 47:
    case 48:
    case 49:
    case 50:
    case 60:
    case 61:
        g_sin_teleport = 1;
        break;
    }
    if ((g_hechizo == HECHIZO_TELEPORT || g_hechizo == HECHIZO_LITENING || g_hechizo == HECHIZO_HATE)
        && g_velo_cuenta == 0) {
        Marcador_DibujaElegido();
    }
}

/* 0x800198B0: pone a 0xFF los 10 bytes de g_personajes_cargados. */
void Sprite_OlvidaPersonajes(void)
{
    int i;

    for (i = 0; i < 10; i++) {
        g_personajes_cargados[i] = 0xFF;
    }
}

/* 0x800198D8: carga los sprites de las 10 plantillas g_mapa.personajes (0xFF =
 * ninguna) uno tras otro desde g_sprites_libre: solo vuelve a cargar
 * (Sprite_CargaPersonaje) desde la primera que cambio respecto a
 * g_personajes_cargados; para las demas recupera g_personajes_cuantas de
 * g_personajes_hasta. Guarda los tamanos (redondeados a 4) en
 * g_personajes_tamano, copia la lista en g_personajes_cargados y pone espera =
 * 1 en los objetos de g_mapa.objetos y en las plantillas g_mapa.plantillas. */
void Sprite_CargaPersonajes(void)
{
    int i;
    int cargar;
    int v;
    int j;
    int k;

    cargar = 0;
    g_personajes_cuantas = 0;
    for (i = 0; i < 10; i++) {
        g_personajes_pixeles[i] = g_sprites_libre;
        v = g_mapa.personajes[i];
        if (v != 0xFF) {
            if (g_personajes_cargados[i] != v || cargar) {
                cargar = 1;
                Sprite_CargaPersonaje(v, i);
                if (g_sprite_tamano & 3) {
                    g_sprite_tamano += 4 - g_sprite_tamano % 4;
                }
                g_personajes_tamano[i] = g_sprite_tamano;
                g_personajes_hasta[i] = g_personajes_cuantas;
            } else {
                g_personajes_cuantas = g_personajes_hasta[i];
            }
            g_sprites_libre += g_personajes_tamano[i];
        } else {
            cargar = 1;
        }
    }
    memcpy(g_personajes_cargados, g_mapa.personajes, sizeof(g_personajes_cargados));
    for (j = 0; j < 32; j++) {
        g_mapa.objetos[j].espera = 1;
    }
    for (k = 0; k < 10; k++) {
        g_mapa.plantillas[k].espera = 1;
    }
}

/* 0x80019AB8: para cada uno de los 8 valores n de g_mapa.luces_dibujos mayores que
 * 0: con n == 0x30 lo apunta en g_luz_humo; si no, carga "EFF000nn.SDR" (Sprite_AbreArchivo y
 * Sprite_LeeAbierto) en dst (que empieza en g_sprites_libre), guarda dst en g_luces_pixeles[i],
 * llama a Paleta_SubeAGrupo (GRUPO_LUCES, con PALETA_TRANSPARENTE si activo[n]) y avanza dst
 * g_sprite_tamano bytes redondeados a 4. */
void Sprite_CargaEfectos(void)
{
    char nombre[80] = "EFF00000.SDR";
    unsigned char activo[51] = {
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1,
    };
    int i;
    int n;
    unsigned char *dst;

    dst = g_sprites_libre;
    g_luz_humo = -1;
    for (i = 0; i < 8; i++) {
        n = g_mapa.luces_dibujos[i];
        if (n > 0) {
            if (n != 0x30) {
                nombre[6] = n / 10 + '0';
                nombre[7] = n % 10 + '0';
                Sprite_AbreArchivo(nombre);
                Sprite_LeeAbierto(dst, g_luces_fichas[i], -1);
                g_luces_pixeles[i] = dst;
                if (activo[n]) {
                    Paleta_SubeAGrupo(i, 0, PALETA_TRANSPARENTE, GRUPO_LUCES);
                } else {
                    Paleta_SubeAGrupo(i, 0, PALETA_NORMAL, GRUPO_LUCES);
                }
                if (g_sprite_tamano & 3) {
                    g_sprite_tamano += 4 - g_sprite_tamano % 4;
                }
                dst += g_sprite_tamano;
            } else {
                g_luz_humo = i;
            }
        }
    }
}

/* 0x80019D34: pasa a la seccion vecina (dx, dy) del mapa actual. Las secciones
 * de un mapa forman una cuadricula de 10 de ancho (docs/MAPAS.md); g_num_mapa
 * es el mapa actual, g_seccion la seccion actual y Mapa_CargaSeccion carga la zona.
 * Kain_EntraEnVecina recibe el mismo (dx, dy). */
void Mapa_PasaAVecina(int dx, int dy)
{
    int col;
    int fila;

    col = g_seccion % 10;
    fila = g_seccion / 10;
    col += dx;
    fila += dy;
    Kain_EntraEnVecina(dx, dy);
    Mapa_CargaSeccion(g_num_mapa, fila * 10 + col, CARGA_NORMAL, CANCION_SI_CAMBIA);
}

/* 0x80019DC4: carga el sprite CHARnnnn.SHA (n del 0 al 999) del objeto n en el
 * bloque fila de g_personajes_sprite: pixeles en g_personajes_pixeles[fila] y
 * fichas a partir de la g_personajes_cuantas de g_personajes_fichas
 * (g_personajes_cuantas avanza lo que devuelve Sprite_CargaArchivo). Despues
 * sube su paleta (Paleta_SubeAGrupo) y llama a Objeto_CalculaCuadros. */
void Sprite_CargaPersonaje(int n, int fila)
{
    char nombre[13] = "CHAR0000.SHA";
    SpriteObjeto *d;
    int u;

    nombre[5] = (n % 1000) / 100 + '0';
    d = &g_personajes_sprite[fila];
    nombre[6] = (n % 100) / 10 + '0';
    u = n % 10;
    nombre[7] = u + '0';
    d->fichas = &g_personajes_fichas[g_personajes_cuantas];
    d->pixeles = g_personajes_pixeles[fila];
    g_personajes_cuantas += Sprite_CargaArchivo(nombre, d, fila);
    Paleta_SubeAGrupo(fila, n, PALETA_NORMAL, GRUPO_PERSONAJES);
    Objeto_CalculaCuadros(n, fila);
}

/* 0x80019FA0: carga el sprite de Kain (Sprite_LeeKain) y sube su paleta: con ARMADURA_ESPECTRAL,
 * PALETA_ESPECTRAL y g_armadura_brillo = 16; si no, PALETA_TRANSPARENTE solo con FORMA_NIEBLA, y
 * g_armadura_brillo = 0. Despues llama a Kain_CalculaCuadros. */
void Sprite_CargaKain(void)
{
    Sprite_LeeKain();
    if (g_kain->armadura == ARMADURA_ESPECTRAL) {
        Paleta_SubeAGrupo(-1, 0, PALETA_ESPECTRAL, GRUPO_KAIN);
        g_armadura_brillo = 16;
    } else {
        Paleta_SubeAGrupo(-1, 0, g_kain->forma == FORMA_NIEBLA, GRUPO_KAIN);
        g_armadura_brillo = 0;
    }
    Kain_CalculaCuadros();
}

/* 0x8001A028: carga el sprite n (Sprite_LeeForma) y sube su paleta (GRUPO_KAIN, con PALETA_NIEBLA
 * si n es FORMA_NIEBLA). */
void Sprite_CargaForma(int n)
{
    Sprite_LeeForma(n);
    if (n == FORMA_NIEBLA) {
        Paleta_SubeAGrupo(-1, 0, PALETA_NIEBLA, GRUPO_KAIN);
    } else {
        Paleta_SubeAGrupo(-1, 0, PALETA_NORMAL, GRUPO_KAIN);
    }
}

/* 0x8001A078: copia una imagen de 32x16 de la VRAM a los dos buferes (el que se
 * dibuja y el que se ve). `n` elige la posicion dentro de una rejilla de dos
 * columnas: el origen sale de la fila (0x200, 0xF0) si n < 2 y de (0x240, 0xF0)
 * si no, y el destino es (x + 30, y) mas 32 por columna y 16 por fila. */
void Pantalla_PoneTrozoCarga(int x, int y, int n)
{
    RECT r;

    if (n < 2) {
        r.x = (n % 2) * 32 + 0x200;
        r.y = 0xF0;
        r.w = 0x20;
        r.h = 0x10;
    } else {
        r.x = (n % 2) * 32 + 0x240;
        r.y = 0xF0;
        r.w = 0x20;
        r.h = 0x10;
    }
    MoveImage(&r, g_bufer->draw.clip.x + 30 + x + (n % 2) * 32,
              g_bufer->draw.clip.y + y + (n / 2) * 16);
    DrawSync(0);
    MoveImage(&r, g_bufer->disp.disp.x + 30 + x + (n % 2) * 32,
              g_bufer->disp.disp.y + y + (n / 2) * 16);
    DrawSync(0);
}

/* 0x8001A198: borra en negro una franja de 240 x 32 en (0, 8), escribe el texto s con la fuente de
 * depuracion (FntPrint y FntFlush en el canal g_fuente_depuracion) y copia esa zona a la pantalla
 * visible. Si espera no es 0, espera a que se pulse el cuadrado (PADRleft) (con espera = 2, tambien
 * a que se suelte antes y despues). */
void Depura_MuestraTexto(char *s, int espera)
{
    RECT r;
    TILE t;

    SetTile(&t);
    t.x0 = 0;
    t.y0 = 8;
    t.w = 0xF0;
    t.h = 0x20;
    t.r0 = 0;
    t.g0 = 0;
    t.b0 = 0;
    DrawPrim(&t);
    r.x = g_bufer->draw.clip.x + 8;
    r.y = g_bufer->draw.clip.y + 0x14;
    r.w = 0xF0;
    r.h = 0x20;
    FntPrint(g_fuente_depuracion, s);
    FntFlush(g_fuente_depuracion);
    DrawSync(0);
    MoveImage(&r, g_bufer->disp.disp.x + 8, g_bufer->disp.disp.y + 0x14);
    DrawSync(0);
    if (espera != 0) {
        if (espera == 2) {
            do {
                Mando_Lee();
            } while (g_botones & PADRleft);
        }
        do {
            Mando_Lee();
        } while (!(g_botones & PADRleft));
        if (espera == 2) {
            do {
                Mando_Lee();
            } while (g_botones & PADRleft);
        }
    }
}

/* 0x8001A308: busca en g_mapa.objetos la primera fuente (PERSONAJE_FUENTE). Si su bit esta puesto
 * en la tabla de bits g_objetos_quitados, la pasa a OBJETO_FUERA (QUITADO_NADA) y oscurece la
 * paleta (Paleta_SecaFuente). */
void Mapa_SecaFuente(void)
{
    Objeto *o;
    int i;
    int tipo;
    unsigned short n;

    o = g_mapa.objetos;
    for (i = 0; i < 0x20; i++, o++) {
        tipo = PERSONAJE_FUENTE;
        if (o->tipo == tipo) {
            n = o->bit;
            if ((g_objetos_quitados[n >> 3] >> (n & 7)) & 1) {
                o->estado = OBJETO_FUERA;
                o->quitado = QUITADO_NADA;
                Paleta_SecaFuente();
            }
            i = 0x20;
        }
    }
}

/* 0x8001A3A0: lee de VRAM la paleta de 256 colores de (0x300, 0xC8 +
 * g_hueco_fuente), pasa a gris oscuro los colores 0xEB a 0xFE (el rojo / 4 en los
 * tres canales) y la vuelve a cargar. */
void Paleta_SecaFuente(void)
{
    RECT r;
    unsigned short *p;
    int i;
    int c;

    r.x = 0x300;
    r.w = 0x100;
    r.h = 1;
    r.y = g_hueco_fuente + 0xC8;
    StoreImage(&r, (unsigned long *)g_paleta_trabajo);
    DrawSync(0);
    p = &g_paleta_trabajo[0xEB];
    for (i = 0xEB; i < 0xFF; i++) {
        c = (*p & 0x1F) >> 2;
        *p = (c << 10) | (c << 5) | c;
        p++;
    }
    LoadImage(&r, (unsigned long *)g_paleta_trabajo);
    DrawSync(0);
}

/* 0x8001A454: como Paleta_SecaFuente pero solo con el color 0xF2 de la paleta (y
 * el 0xEB si g_fuente_secando es menor que 31): lo pasa a gris oscuro (el rojo / 4
 * en los tres canales) y vuelve a cargar la paleta. */
void Paleta_SecaPoco(void)
{
    RECT r;
    int c;

    r.x = 0x300;
    r.w = 0x100;
    r.h = 1;
    r.y = g_hueco_fuente + 0xC8;
    StoreImage(&r, (unsigned long *)g_paleta_trabajo);
    DrawSync(0);
    c = (g_paleta_trabajo[0xF2] & 0x1F) >> 2;
    g_paleta_trabajo[0xF2] = (c << 10) | (c << 5) | c;
    if (g_fuente_secando < 0x1F) {
        c = (g_paleta_trabajo[0xEB] & 0x1F) >> 2;
        g_paleta_trabajo[0xEB] = (c << 10) | (c << 5) | c;
    }
    LoadImage(&r, (unsigned long *)g_paleta_trabajo);
    DrawSync(0);
}

/* 0x8001A538: hace latir el color 0xFE de la paleta de (0x300, 0xDF): sube
 * g_rojo_late (de 6 a 0x39) y pone en el rojo ese valor, que sube hasta 0x1F y
 * vuelve a bajar. Lee la paleta de la VRAM y la vuelve a cargar. */
void Paleta_LateRojo(void)
{
    RECT r;
    unsigned short *p;
    unsigned int rojo;
    unsigned int verde;
    unsigned int azul;
    unsigned int c;

    g_rojo_late++;
    if (g_rojo_late >= 0x3A) {
        g_rojo_late = 6;
    }
    r.x = 0x300;
    r.y = 0xDF;
    r.w = 0x100;
    r.h = 1;
    StoreImage(&r, (unsigned long *)g_paleta_trabajo);
    DrawSync(0);
    p = &g_paleta_trabajo[0xFE];
    c = *p;
    azul = (c >> 10) & 0x1F;
    verde = (c >> 5) & 0x1F;
    rojo = g_rojo_late >= 0x20 ? 0x3F - g_rojo_late : g_rojo_late;
    *p = (azul << 10) | (verde << 5) | rojo;
    LoadImage(&r, (unsigned long *)g_paleta_trabajo);
    DrawSync(0);
}

/* 0x8001A624: gira un puesto los colores 1002 a 1022 de la fila de paleta 220
 * de la VRAM: copia 20 colores un puesto a la derecha y el ultimo al principio. */
void Paleta_GiraFila220(void)
{
    RECT rect;

    rect.x = 0x3EA;
    rect.y = 0xDC;
    rect.w = 0x14;
    rect.h = 1;
    MoveImage(&rect, 0x3EB, 0xDC);
    DrawSync(0);
    rect.x = 0x3FE;
    rect.y = 0xDC;
    rect.w = 1;
    rect.h = 1;
    MoveImage(&rect, 0x3EA, 0xDC);
    DrawSync(0);
}

/* 0x8001A6B0: gira un pixel las filas de paleta 0xFA y 0xFB de la VRAM (copia
 * los 14 de 0xF0 a 0xF1 y el 0xFE a 0xF0) y dibuja con cada una el POLY_FT4
 * g_poli_carga (64 x 16 desde (0x80, 0x68) y (0x80, 0x78), paginas 0x200 y
 * 0x240). Despues llama a Pantalla_CambiaBufer2 y Pantalla_CopiaVisible. */
void Pantalla_AnimaCarga(void)
{
    RECT r;

    r.x = 0xF0;
    r.y = 0xFA;
    r.w = 14;
    r.h = 1;
    MoveImage(&r, 0xF1, 0xFA);
    DrawSync(0);
    r.x = 0xFE;
    r.y = 0xFA;
    r.w = 1;
    r.h = 1;
    MoveImage(&r, 0xF0, 0xFA);
    DrawSync(0);
    g_poli_carga.tpage = GetTPage(COLORES_8BITS, MEZCLA_MITAD, 0x200, 0);
    g_poli_carga.clut = 0x3E80;
    g_poli_carga.x0 = 0x80;
    g_poli_carga.y0 = 0x68;
    g_poli_carga.x1 = 0xC0;
    g_poli_carga.y1 = 0x68;
    g_poli_carga.x2 = 0x80;
    g_poli_carga.y2 = 0x78;
    g_poli_carga.x3 = 0xC0;
    g_poli_carga.y3 = 0x78;
    DrawPrim(&g_poli_carga);
    r.x = 0xF0;
    r.y = 0xFB;
    r.w = 14;
    r.h = 1;
    MoveImage(&r, 0xF1, 0xFB);
    DrawSync(0);
    r.x = 0xFE;
    r.y = 0xFB;
    r.w = 1;
    r.h = 1;
    MoveImage(&r, 0xF0, 0xFB);
    DrawSync(0);
    g_poli_carga.tpage = GetTPage(COLORES_8BITS, MEZCLA_MITAD, 0x240, 0);
    g_poli_carga.clut = 0x3EC0;
    g_poli_carga.x0 = 0x80;
    g_poli_carga.y0 = 0x78;
    g_poli_carga.x1 = 0xC0;
    g_poli_carga.y1 = 0x78;
    g_poli_carga.x2 = 0x80;
    g_poli_carga.y2 = 0x88;
    g_poli_carga.x3 = 0xC0;
    g_poli_carga.y3 = 0x88;
    DrawPrim(&g_poli_carga);
    Pantalla_CambiaBufer2();
    Pantalla_CopiaVisible();
}

/* 0x8001A8D4: rota una posicion un tramo de colores de la paleta n (fila 0xC8 +
 * n de la VRAM; tramos en g_mapa.giros[n]). Con atras, el tramo que va del segundo
 * limite al primero; sin atras, del primero al color 0xFE. El color que sale por
 * el final vuelve a entrar por el principio. */
void Paleta_GiraTramo(int n, int atras)
{
    RECT r;
    int a;
    int b;

    a = g_mapa.giros[n][0];
    b = g_mapa.giros[n][1];
    if (atras) {
        COPIA(b + 0x300, n + 0xC8, a - b - 1, 1, b + 0x301, n + 0xC8);
        COPIA(a + 0x2FF, n + 0xC8, 1, 1, b + 0x300, n + 0xC8);
    } else {
        COPIA(a + 0x300, n + 0xC8, 0xFE - a, 1, a + 0x301, n + 0xC8);
        COPIA(0x3FE, n + 0xC8, 1, 1, a + 0x300, n + 0xC8);
    }
}

/* 0x8001A9E8: carga LOADING0.TIM y LOADING1.TIM (Imagen_Carga) en la VRAM
 * (x 0x200 y 0x240, 64 x 256, paletas en la fila 0xFA y 0xFB) y prepara el
 * POLY_FT4 g_poli_carga con la zona de textura (0, 0xF0)-(0x40, 0xFF). */
void Pantalla_PreparaCarga(void)
{
    ImagenTIM *buf = &g_imagen_tim;

    Imagen_Carga(buf, "LOADING0.TIM", COLORES_8BITS, MEZCLA_MITAD, 0x200, 0, 0x40, 0x100, 0, 0xFA);
    Imagen_Carga(buf, "LOADING1.TIM", COLORES_8BITS, MEZCLA_MITAD, 0x240, 0, 0x40, 0x100, 0, 0xFB);
    Poligono_IniciaFT4(&g_poli_carga, 1, 1);
    g_poli_carga.v0 = 0xF0;
    g_poli_carga.v1 = 0xF0;
    g_poli_carga.u0 = 0;
    g_poli_carga.u1 = 0x40;
    g_poli_carga.u2 = 0;
    g_poli_carga.v2 = 0xFF;
    g_poli_carga.u3 = 0x40;
    g_poli_carga.v3 = 0xFF;
}
