/* 0x8001F014-0x8002158C: la carga de los sprites (docs/SPRITES.md). */
#include "funciones.h"

int g_pill_posicion; /* donde empieza en PILL.BIG el archivo abierto */
int g_leido; /* posicion de lectura en el bufer */
long g_sprite_tamano; /* bytes de pixeles del ultimo sprite cargado */

/* Los trozos con los que se hace el nombre de cada sprite. Los de Kain son el de su armadura y el de
 * su arma (BLK_REG) */

/* Uno por ARMADURA_. La espectral lleva el de la de hierro */
char *g_nombre_armaduras[5] = { "BLK_", "BON_", "CHA_", "SKN_", "BLK_" };
/* Uno por FORMA_, hasta FORMA_ESPADA_ALMAS */
char *g_nombre_formas[5] = { "REG", "MAC", "AXE", "FLM", "SOL" };

/* Uno por HECHIZO_: cada uno tiene su nombre en una de las dos listas y en la otra esta vacio */
char *g_nombre_hechizos[21] = {
    "HATE",
    "", /* STUN */
    "", /* SPWRACK */
    "", /* BLDGOUT */
    "BLSHOWER",
    "", /* SPDEATH */
    "LIGHT",
    "LITENING",
    "REPEL",
    "", /* ENERBOLT */
    "", /* SLOWCHAR */
    "", /* CONTROL */
    "TELEPORT",
    "", /* FLAY */
    "DEATHMIX",
    "", /* IMPLODE */
    "", /* PUTRESCE */
    "ENERBANK",
    "RESTORE",
    "ANTITOXN",
    "STOPTIME"
};
char *g_nombre_proyectiles[21] = {
    "", /* HATE */
    "STUN",
    "SPWRACK",
    "BLDGOUT",
    "", /* BLSHOWER */
    "SPDEATH",
    "", /* LIGHT */
    "", /* LITENING */
    "", /* REPEL */
    "ENERBOLT",
    "SLOWCHAR",
    "CONTROL",
    "", /* TELEPORT */
    "FLAY",
    "", /* DEATHMIX */
    "IMPLODE",
    "PUTRESCE",
    "", /* ENERBANK */
    "", /* RESTORE */
    "", /* ANTITOXN */
    "" /* STOPTIME */
};

/* 0x8001F014: convierte la paleta del sprite cargado (g_paleta_rgb, 256 colores
 * RGB de 8 bits) a 15 bits y la sube a la fila de CLUT de rect. */
inline void Paleta_Sube(RECT *rect)
{
    unsigned short clut[256];
    int i;

    for (i = 0; i < 256; i++) {
        clut[i] = ((g_paleta_rgb[i].b >> 3) << 10) + ((g_paleta_rgb[i].g >> 3) << 5) | (g_paleta_rgb[i].r >> 3);
    }
    LoadClut((unsigned long *)clut, rect->x, rect->y);
}

/* 0x8001F0A4: convierte la paleta del sprite cargado (g_paleta_rgb, 256 colores
 * RGB) a colores de 15 bits en g_paleta_tramo. */
inline void Paleta_Convierte(void)
{
    int i;

    for (i = 0; i < 256; i++) {
        g_paleta_tramo[i] = ((g_paleta_rgb[i].b >> 3) << 10) + ((g_paleta_rgb[i].g >> 3) << 5)
            + (g_paleta_rgb[i].r >> 3);
    }
}

/* 0x8001F114: resta (dx, dy) al punto de origen (x, y) de n fichas de cuadro
 * seguidas (FichaCuadro, docs/SPRITES.md). */
inline void Sprite_RestaOrigen(FichaCuadro *f, int n, unsigned short dx, unsigned short dy)
{
    int i;

    for (i = 0; i < n; i++) {
        f[i].x -= dx;
        f[i].y -= dy;
    }
}

/* 0x8001F154: dibuja el icono n del inventario (Inventario_DibujaIconos,
 * Inventario_AnimaIconos) en su sitio (x, y), desplazado segun el cuadro a de
 * tabla y con su paleta. */
void Inventario_DibujaIcono(int n, int a, FichaCuadro *tabla)
{
    long x[3] = { 0x9B, 0xC0, 0x107 };
    long y[3] = { 0x22, 0x11, 0x20 };
    SPRT *p;

    g_sprite_icono.sprite.clut = g_sprite_icono.clut[n];
    p = &g_sprite_icono.sprite;
    g_sprite_icono.sprite.x0 = x[n] + tabla[a].x;
    g_sprite_icono.sprite.y0 = y[n] + tabla[a].y;
    PutDrawEnv(&g_bufer->draw);
    DrawPrim(p);
}

/* 0x8001F238: descomprime en g_bufer_trabajo el cuadro n (su ficha dice donde estan
 * sus pixeles), pone su ancho y su alto en el SPRT p, lo sube a la VRAM en
 * (0x340, 0) como textura de 8 bits y deja su pagina en el entorno de dibujo del
 * bufer activo. */
void Sprite_SubeCuadroSprt(SPRT *p, int n, FichaCuadro *fichas, unsigned char *pixeles)
{
    Sprite_DescomprimeCeros(pixeles + fichas[n].pos, fichas[n].ancho * fichas[n].alto);
    p->w = fichas[n].ancho;
    p->h = fichas[n].alto;
    g_bufer->draw.tpage = LoadTPage((unsigned long *)g_bufer_trabajo, COLORES_8BITS, MEZCLA_MITAD, 0x340, 0, p->w,
                                    p->h);
}

/* 0x8001F2D8: copia n bytes de g_bufer_lectura (desde la posicion g_leido) a dst y
 * avanza la posicion. */
inline void Sprite_LeeBytes(void *dst, int n)
{
    memcpy(dst, g_bufer_lectura + g_leido, n);
    g_leido += n;
}

/* 0x8001F324: copia n bytes de g_bufer_trabajo (desde la posicion g_leido) a dst y
 * avanza la posicion. */
inline void Sprite_LeeBytesGrande(void *dst, int n)
{
    memcpy(dst, g_bufer_trabajo + g_leido, n);
    g_leido += n;
}

/* 0x8001F370: abre un archivo de PILL.BIG (con prefijo GAME/) para leerlo en
 * orden: busca su posicion, prepara el bloque siguiente y deja el bufer de
 * 8 KB como vacio para que la primera lectura lo llene. */
inline void Sprite_AbreArchivo(char *name)
{
    int pos;

    pos = Pill_BuscaArchivo(name);
    g_pill_posicion = pos;
    g_pill_bloque = pos / 0x2000 + 1;
    g_pill_leido = 0x2000;
    Pill_MueveLector(pos);
    g_leido = 0;
}

/* 0x8001F3CC: espera a que acabe el dibujo, abre el archivo name de PILL.BIG
 * (como Sprite_AbreArchivo) y carga el sprite en los destinos de dest con
 * Sprite_LeeAbierto (docs/SPRITES.md). */
int Sprite_CargaArchivo(char *name, SpriteObjeto *dest, int tipo)
{
    int pos;

    DrawSync(0);
    pos = g_pill_posicion = Pill_BuscaArchivo(name);
    g_pill_bloque = pos / 0x2000 + 1;
    g_pill_leido = 0x2000;
    Pill_MueveLector(pos);
    g_leido = 0;
    return Sprite_LeeAbierto(dest->pixeles, dest->fichas, tipo);
}

/* 0x8001F464: carga en los destinos de g_forma_sprite el sprite .SHD de Kain con la forma n (de
 * FORMA_LOBO a FORMA_DISFRAZ: WLF, MST, BAT o DIS); el principio del nombre es la armadura
 * g_kain->armadura, salvo con FORMA_MURCIELAGO, que siempre es WAD2BAT.SHD. */
inline void Sprite_LeeForma(int n)
{
    char name[80];
    char *armadura[5] = { "IRON2", "BONE2", "CHAS2", "FLSH2", "IRON2" };
    char *forma[4] = { "WLF", "MST", "BAT", "DIS" };

    DrawSync(0);
    if (n != FORMA_MURCIELAGO) {
        strcpy(name, armadura[g_kain->armadura]);
    } else {
        strcpy(name, "WAD2");
    }
    strcat(name, forma[n - 5]);
    strcat(name, ".SHD");
    Sprite_AbreArchivo(name);
    Sprite_LeeAbierto(g_forma_sprite->pixeles, g_forma_sprite->fichas, -1);
}

/* 0x8001F5BC: carga el sprite de Kain (pixeles en g_bufer_pixeles, fichas en
 * g_kain_fichas) segun su forma: de 0 a 4 el nombre sale de la armadura
 * (armadura) y el arma (BLK_REG.SHA...); 5 es KAINWOLF, 6 MIST, 8 DISGUISE y 9
 * WKAIN. La 7 (murcielago) es la de Sprite_LeeForma. Tambien pone dano y defensa
 * segun la forma y la armadura. */
void Sprite_LeeKain(void)
{
    char name[80];
    short c[5] = { 0, -2, -3, -5, 0 };

    DrawSync(0);
    g_kain->dano = g_formas_dano[g_kain->forma][0];
    g_kain->defensa = c[g_kain->armadura];
    if (g_kain->forma < FORMA_LOBO) {
        strcpy(name, g_nombre_armaduras[g_kain->armadura]);
        strcat(name, g_nombre_formas[g_kain->forma]);
        strcat(name, ".SHA");
        Sprite_AbreArchivo(name);
    } else if (g_kain->forma == FORMA_LOBO) {
        Sprite_AbreArchivo("KAINWOLF.SHA");
    } else if (g_kain->forma == FORMA_NIEBLA) {
        Sprite_AbreArchivo("MIST.SHA");
    } else if (g_kain->forma == FORMA_DISFRAZ) {
        Sprite_AbreArchivo("DISGUISE.SHA");
    } else if (g_kain->forma == FORMA_PROLOGO) {
        Sprite_AbreArchivo("WKAIN.SHA");
    } else if (g_kain->forma == FORMA_MURCIELAGO) {
        Sprite_LeeForma(FORMA_MURCIELAGO);
        return;
    }
    g_kain_cuadros = Sprite_LeeAbierto(g_bufer_pixeles, g_kain_fichas, -2) - 1;
}

/* 0x8001F8A8: carga el sprite PSPELLnm.SHD (n = forma y m = armadura de Kain) en
 * g_forma_pixeles y g_forma_fichas; con a distinto de 0, ASPELLnm.SHD. */
void Sprite_LeeConjuro(int a)
{
    char name[128] = "PSPELL00.SHD";

    DrawSync(0);
    name[6] = g_kain->forma + '0';
    name[7] = g_kain->armadura + '0';
    if (a) {
        name[0] = 'A';
    }
    Sprite_AbreArchivo(name);
    Sprite_LeeAbierto(g_forma_pixeles, g_forma_fichas, -1);
}

/* 0x8001F9C4: carga GAME/VORTITEM.ALL en g_bufer_pixeles. Son cuatro grupos seguidos:
 * cuantas fichas hay, el tamano de los pixeles, la paleta, las fichas (de 0x308
 * bytes en el primero y 8 en los demas) y los pixeles. De cada uno guarda donde
 * empiezan las fichas y los pixeles y sube la paleta a la VRAM (filas 0xFC, 0xF7,
 * 0xF8 y 0xF9; Paleta_Sube). */
void Inventario_CargaIconos(void)
{
    unsigned char *p;
    long *n;
    long *tam;
    RECT rect;

    Pill_CargaArchivo("GAME/VORTITEM.ALL", g_bufer_pixeles, 0);
    n = (long *)g_bufer_pixeles;
    tam = (long *)(g_bufer_pixeles + 4);
    memcpy(g_paleta_rgb, g_bufer_pixeles + 8, sizeof(g_paleta_rgb));
    g_inv_objetos_fichas = (Imagen *)(g_bufer_pixeles + 0x308);
    g_inv_objetos_pixeles = g_bufer_pixeles + 0x308 + *n * 0x308;
    rect.x = 0x300;
    rect.y = 0xFC;
    rect.w = 0x100;
    rect.h = 1;
    Paleta_Sube(&rect);
    g_poli_objeto.clut = 0x3F30;
    p = g_inv_objetos_pixeles + *tam;
    n = (long *)p;
    tam = (long *)(p + 4);
    memcpy(g_paleta_rgb, p + 8, sizeof(g_paleta_rgb));
    g_icono_objetos_fichas = (FichaCuadro *)(p + 0x308);
    g_icono_objetos_pixeles = p + 0x308 + *n * 8;
    rect.x = 0x300;
    rect.y = 0xF7;
    rect.w = 0x100;
    rect.h = 1;
    Paleta_Sube(&rect);
    g_sprite_icono.clut[0] = 0x3DF0;
    p = g_icono_objetos_pixeles + *tam;
    p += 2;
    n = (long *)p;
    tam = (long *)(p + 4);
    memcpy(g_paleta_rgb, p + 8, sizeof(g_paleta_rgb));
    g_icono_equipo_fichas = (FichaCuadro *)(p + 0x308);
    g_icono_equipo_pixeles = p + 0x308 + *n * 8;
    rect.x = 0x300;
    rect.y = 0xF8;
    rect.w = 0x100;
    rect.h = 1;
    Paleta_Sube(&rect);
    g_sprite_icono.clut[1] = 0x3E30;
    p = g_icono_equipo_pixeles + *tam;
    n = (long *)p;
    tam = (long *)(p + 4);
    memcpy(g_paleta_rgb, p + 8, sizeof(g_paleta_rgb));
    g_icono_hechizos_fichas = (FichaCuadro *)(p + 0x308);
    g_icono_hechizos_pixeles = p + 0x308 + *n * 8;
    rect.x = 0x300;
    rect.y = 0xF9;
    rect.w = 0x100;
    rect.h = 1;
    Paleta_Sube(&rect);
    g_sprite_icono.clut[2] = 0x3E70;
}

/* 0x80020004: carga GAME/VORTOUT.ALL en g_marcador_datos, con cuatro grupos como los de
 * Inventario_CargaIconos (fichas de 8 bytes; cada grupo empieza en un multiplo de 4). Las
 * tres primeras paletas van a las filas 0xE5, 0xE4 y 0xE3 y la cuarta, a
 * g_paleta_tramo (Paleta_Convierte, Marcador_SubePaletaTramo y Marcador_GuardaPaletas).
 *  */
void Marcador_CargaPartes(void)
{
    unsigned char *p;
    long *n;
    long *tam;
    RECT rect;

    Pill_CargaArchivo("GAME/VORTOUT.ALL", g_marcador_datos, 0);
    n = (long *)g_marcador_datos;
    tam = (long *)(g_marcador_datos + 4);
    memcpy(g_paleta_rgb, g_marcador_datos + 8, sizeof(g_paleta_rgb));
    g_parte_fichas[PARTE_GOLPES] = (FichaCuadro *)(g_marcador_datos + 0x308);
    g_parte_pixeles[PARTE_GOLPES] = g_marcador_datos + 0x308 + *n * 8;
    rect.x = 0x300;
    rect.y = 0xE5;
    rect.w = 0x100;
    rect.h = 1;
    Paleta_Sube(&rect);
    g_sprite_golpes.clut = 0x3970;
    p = g_parte_pixeles[PARTE_GOLPES] + *tam;
    if (*tam & 3) {
        p += 4 - *tam % 4;
    }
    n = (long *)p;
    tam = (long *)(p + 4);
    memcpy(g_paleta_rgb, p + 8, sizeof(g_paleta_rgb));
    g_parte_fichas[PARTE_SANGRE] = (FichaCuadro *)(p + 0x308);
    g_parte_pixeles[PARTE_SANGRE] = p + 0x308 + *n * 8;
    rect.x = 0x300;
    rect.y = 0xE4;
    rect.w = 0x100;
    rect.h = 1;
    Paleta_Sube(&rect);
    g_sprite_sangre.clut = 0x3930;
    p = g_parte_pixeles[PARTE_SANGRE] + *tam;
    if (*tam & 3) {
        p += 4 - *tam % 4;
    }
    n = (long *)p;
    tam = (long *)(p + 4);
    memcpy(g_paleta_rgb, p + 8, sizeof(g_paleta_rgb));
    g_parte_fichas[PARTE_SALPICADURA] = (FichaCuadro *)(p + 0x308);
    g_parte_pixeles[PARTE_SALPICADURA] = p + 0x308 + *n * 8;
    rect.x = 0x300;
    rect.y = 0xE3;
    rect.w = 0x100;
    rect.h = 1;
    Paleta_Sube(&rect);
    g_sprite_salpicadura.clut = 0x38F0;
    p = g_parte_pixeles[PARTE_SALPICADURA] + *tam;
    if (*tam & 3) {
        p += 4 - *tam % 4;
    }
    n = (long *)p;
    tam = (long *)(p + 4);
    memcpy(g_paleta_rgb, p + 8, sizeof(g_paleta_rgb));
    g_parte_fichas[PARTE_TRAMO] = (FichaCuadro *)(p + 0x308);
    g_parte_pixeles[PARTE_TRAMO] = p + 0x308 + *n * 8;
    rect.x = 0x300;
    rect.y = 0xE1;
    rect.w = 0x100;
    rect.h = 1;
    Paleta_Convierte();
    Marcador_SubePaletaTramo();
    Marcador_GuardaPaletas();
    g_sprite_tramo.clut = 0x3870;
}

/* 0x800206B4: carga entero el sprite name (paleta en g_paleta_rgb, n fichas de 8
 * bytes en fichas y los pixeles en pixeles) leyendo primero 8 KB en g_bufer_lectura y
 * el resto directamente en su sitio, en trozos de 64 KB. */
void Sprite_CargaEntero(char *name, FichaCuadro *fichas, unsigned char *pixeles)
{
    long n;
    long d = 0;
    int resto;
    int pos;

    DrawSync(0);
    Sprite_AbreArchivo(name);
    Pill_LeeSectores(4, g_bufer_lectura, CdlModeSpeed);
    Sprite_LeeBytes(&n, 4);
    Sprite_LeeBytes(&d, 4);
    Sprite_LeeBytes(g_paleta_rgb, 0x300);
    Sprite_LeeBytes(fichas, n * sizeof(FichaCuadro));
    resto = 0x2000 - g_leido;
    if (resto >= d) {
        Sprite_LeeBytes(pixeles, d);
        resto = 0;
    } else {
        resto = d - (0x2000 - g_leido);
        Sprite_LeeBytes(pixeles, 0x2000 - g_leido);
    }
    if (resto > 0) {
        pos = 0x2000;
        pixeles += d - resto;
        Pill_MueveLector(g_pill_posicion + 0x2000);
        while (resto > 0x10000) {
            Pill_LeeSectores(0x20, pixeles, CdlModeSpeed);
            resto -= 0x10000;
            pixeles += 0x10000;
            pos += 0x10000;
            Pill_MueveLector(pos + g_pill_posicion);
        }
        if (resto) {
            Pill_LeeSectores(resto / 2048 + 1, pixeles, CdlModeSpeed);
        }
    }
}

/* 0x800208E4: carga los dibujos de las tres cartas de g_mapa.tesoros: PCARDnn.SDR y SCARDnn.SDR (nn
 * = numero de carta - 10), uno encima del otro en la VRAM, y sube sus paletas (GRUPO_CARTAS). */
void Sprite_CargaCartas(void)
{
    int i;
    char name[24];
    unsigned char pixeles[0x600];
    FichaCuadro ficha;

    for (i = 0; i < 3; i++) {
        if (g_mapa.tesoros[i] != 0xFF) {
            strcpy(name, "PCARD00.SDR");
            name[5] = (g_mapa.tesoros[i] - 10) / 10 + '0';
            name[6] = (g_mapa.tesoros[i] - 10) % 10 + '0';
            Sprite_AbreArchivo(name);
            Sprite_LeeAbierto(pixeles, &ficha, -1);
            Sprite_SubeCuadroEn(pixeles, &ficha, i * 32, 0);
            Paleta_SubeAGrupo(i + 1, 0, PALETA_NORMAL, GRUPO_CARTAS);
            strcpy(name, "SCARD00.SDR");
            name[5] = (g_mapa.tesoros[i] - 10) / 10 + '0';
            name[6] = (g_mapa.tesoros[i] - 10) % 10 + '0';
            Sprite_AbreArchivo(name);
            Sprite_LeeAbierto(pixeles, &ficha, -1);
            Sprite_SubeCuadroEn(pixeles, &ficha, i * 32, 0x30);
            Paleta_SubeAGrupo(i + 4, 0, PALETA_NORMAL, GRUPO_CARTAS);
        }
    }
}

/* 0x80020B94: como Sprite_CargaEntero, pero con fichas de 0x308 bytes y leyendo
 * primero 64 KB en g_bufer_trabajo. */
void Sprite_CargaConPaletas(char *name, Imagen *fichas, unsigned char *pixeles)
{
    long n;
    long d = 0;
    int resto;

    DrawSync(0);
    Sprite_AbreArchivo(name);
    Pill_LeeSectores(0x20, g_bufer_trabajo, CdlModeSpeed);
    Sprite_LeeBytesGrande(&n, 4);
    Sprite_LeeBytesGrande(&d, 4);
    Sprite_LeeBytesGrande(g_paleta_rgb, 0x300);
    Sprite_LeeBytesGrande(fichas, n * sizeof(Imagen));
    resto = 0x10000 - g_leido;
    if (resto >= d) {
        Sprite_LeeBytesGrande(pixeles, d);
        resto = 0;
    } else {
        resto = d - (0x10000 - g_leido);
        Sprite_LeeBytesGrande(pixeles, 0x10000 - g_leido);
    }
    if (resto > 0) {
        pixeles += d - resto;
        Pill_MueveLector(g_pill_posicion + 0x10000);
        Pill_LeeSectores((resto + 0x7FF) / 2048, pixeles, CdlModeSpeed);
    }
}

/* 0x80020D80: abre el archivo name de PILL.BIG (Sprite_AbreArchivo), lee los
 * primeros 0x80 sectores en g_bufer_trabajo y saca de ellos: el numero de cuadros n,
 * el tamano d de los pixeles, la paleta (0x300 bytes, a g_paleta_rgb) y las
 * fichas (n x 0x308 bytes, en *fichas). Si los pixeles caben en los 64 KB,
 * tambien los deja en *pixeles. */
void Sprite_LeeConPaletas(char *name, Imagen **fichas, unsigned char **pixeles)
{
    long n;
    long d = 0;

    DrawSync(0);
    Sprite_AbreArchivo(name);
    Pill_LeeSectores(0x20, g_bufer_trabajo, CdlModeSpeed);
    Sprite_LeeBytesGrande(&n, 4);
    Sprite_LeeBytesGrande(&d, 4);
    Sprite_LeeBytesGrande(g_paleta_rgb, 0x300);
    *fichas = (Imagen *)(g_bufer_trabajo + g_leido);
    g_leido += n * sizeof(Imagen);
    if (0x10000 - g_leido >= d) {
        *pixeles = g_bufer_trabajo + g_leido;
        g_leido += d;
    }
}

/* 0x80020EE4: carga el sprite del archivo ya abierto (Sprite_AbreArchivo): n fichas en
 * fichas, con el origen restado (Sprite_RestaOrigen), los pixeles en pixeles y la
 * paleta en g_paleta_rgb. Devuelve n. Si tipo no es -1, el archivo trae ademas n
 * bytes, uno por cuadro (hasta el multiplo de 4 siguiente): con -2 van a
 * g_kain_marcas (Kain), con -3 se saltan y con 0 o mas van a la fila tipo de
 * g_personajes_sprite, y guarda tambien el numero de cuadros y el tamano
 * (docs/SPRITES.md). */
int Sprite_LeeAbierto(unsigned char *pixeles, FichaCuadro *fichas, int tipo)
{
    unsigned char local[0x200];
    long n;
    long d;
    unsigned short ox;
    unsigned short oy;
    int resto;

    g_leido = 0;
    Pill_LeeSectores(4, g_bufer_lectura, CdlModeSpeed);
    Sprite_LeeBytes(&n, 4);
    Sprite_LeeBytes(&d, 4);
    g_sprite_tamano = d;
    if (tipo == -3) {
        Sprite_LeeBytes(local, n);
    } else if (tipo == -2) {
        if (n % 4) {
            Sprite_LeeBytes(g_kain_marcas, n - n % 4 + 4);
        } else {
            Sprite_LeeBytes(g_kain_marcas, n);
        }
    } else if (tipo != -1) {
        if (n % 4) {
            Sprite_LeeBytes(g_personajes_sprite[tipo].marcas, n - n % 4 + 4);
        } else {
            Sprite_LeeBytes(g_personajes_sprite[tipo].marcas, n);
        }
        g_plantillas_cuadros[tipo] = n - 1;
        g_plantillas_bytes[tipo] = d;
    }
    Sprite_LeeBytes(g_paleta_rgb, 0x300);
    Sprite_LeeBytes(&ox, 2);
    Sprite_LeeBytes(&oy, 2);
    Sprite_LeeBytes(fichas, n * sizeof(FichaCuadro));
    Sprite_RestaOrigen(fichas, n, ox, oy);
    resto = 0x2000 - g_leido;
    if (resto >= d) {
        Sprite_LeeBytes(pixeles, d);
        resto = 0;
    } else {
        resto = d - (0x2000 - g_leido);
        Sprite_LeeBytes(pixeles, 0x2000 - g_leido);
    }
    if (resto > 0) {
        pixeles += d - resto;
        Pill_MueveLector(g_pill_posicion + 0x2000);
        Pill_LeeSectores((resto >> 11) + 1, pixeles, CdlModeSpeed);
    }
    return n;
}

/* 0x800212A0: carga el sprite g_nombre_proyectiles[g_hechizo] + ".SDR" de PILL.BIG en los destinos
 * de g_proyectil_sprite y sube su paleta (GRUPO_HECHIZOS). */
void Sprite_CargaProyectil(void)
{
    char name[80];
    int pos;

    DrawSync(0);
    strcpy(name, g_nombre_proyectiles[g_hechizo]);
    strcat(name, ".SDR");
    pos = g_pill_posicion = Pill_BuscaArchivo(name);
    g_pill_bloque = pos / 0x2000 + 1;
    g_pill_leido = 0x2000;
    Pill_MueveLector(pos);
    g_leido = 0;
    Sprite_LeeAbierto(g_proyectil_sprite->pixeles, g_proyectil_sprite->fichas, -1);
    Paleta_SubeAGrupo(0, 0, PALETA_NORMAL, GRUPO_HECHIZOS);
}

/* 0x80021368: carga el sprite GLOBMISS.SDR de PILL.BIG y sube dos filas de su paleta (0x25 y 0x24
 * de GRUPO_HECHIZOS). */
void Sprite_CargaGlobmiss(void)
{
    char name[80] = "GLOBMISS.SDR";
    int pos;

    DrawSync(0);
    pos = g_pill_posicion = Pill_BuscaArchivo(name);
    g_pill_bloque = pos / 0x2000 + 1;
    g_pill_leido = 0x2000;
    Pill_MueveLector(pos);
    g_leido = 0;
    Sprite_LeeAbierto(g_globmiss_pixeles, g_globmiss_fichas, -1);
    Paleta_SubeAGrupo(0x25, 0, PALETA_NORMAL, GRUPO_HECHIZOS);
    Paleta_SubeAGrupo(0x24, 0, PALETA_TRANSPARENTE, GRUPO_HECHIZOS);
}

/* 0x80021460: carga el sprite g_nombre_hechizos[g_hechizo] + ".SDR" en los destinos de
 * g_efecto_kain y sube su paleta (GRUPO_HECHIZOS; PALETA_NORMAL en TELEPORT, LIGHT, DEATHMIX y
 * ENERBANK y PALETA_TRANSPARENTE en los demas). g_hechizo_detras queda a 1 con STOPTIME y RESTORE y
 * a 0 con los demas. */
void Sprite_CargaHechizo(void)
{
    char name[80];
    int pos;

    g_hechizo_detras = 0;
    DrawSync(0);
    strcpy(name, g_nombre_hechizos[g_hechizo]);
    strcat(name, ".SDR");
    pos = g_pill_posicion = Pill_BuscaArchivo(name);
    g_pill_bloque = pos / 0x2000 + 1;
    g_pill_leido = 0x2000;
    Pill_MueveLector(pos);
    g_leido = 0;
    Sprite_LeeAbierto(g_efecto_kain->pixeles, g_efecto_kain->fichas, -1);
    if (g_hechizo == HECHIZO_TELEPORT || g_hechizo == HECHIZO_LIGHT || g_hechizo == HECHIZO_DEATHMIX
        || g_hechizo == HECHIZO_ENERBANK) {
        Paleta_SubeAGrupo(1, 0, PALETA_NORMAL, GRUPO_HECHIZOS);
    } else {
        Paleta_SubeAGrupo(1, 0, PALETA_TRANSPARENTE, GRUPO_HECHIZOS);
    }
    if (g_hechizo == HECHIZO_STOPTIME || g_hechizo == HECHIZO_RESTORE) {
        g_hechizo_detras = 1;
    }
}
