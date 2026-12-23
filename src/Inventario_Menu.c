/* 0x8001B8C0-0x8001D170: el menu del inventario. */
#include "funciones.h"

signed char g_inventario_voz = 0; /* vueltas que faltan para que la voz describa lo elegido, -1 si ya no hay nada que
                                   * decir */

/* Los iconos: que cuadro toca en cada paso al aparecer, mientras estan y al irse
 * (Inventario_PreparaIconos) */
unsigned char g_icono0_entra[72] = {
    0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13,
    14, 14, 15, 15, 16, 16, 17, 17, 18, 18, 19, 19, 20, 20, 21, 21, 22, 22, 23, 23, 24, 24, 25,
    25, 26, 26, 27, 27, 28, 28, 29, 29, 30, 30, 31, 31, 32, 32, 33, 33, 34, 34, 35, 35
};

unsigned char g_icono0_queda[40] = {
    36, 36, 37, 37, 38, 38, 39, 39, 40, 40, 41, 41, 42, 42, 43, 43, 44, 44, 45, 45, 46, 46, 47,
    47, 48, 48, 49, 49, 50, 50, 51, 51, 0, 0, 0, 0, 0, 0, 0, 0
};

unsigned char g_icono0_sale[72] = {
    52, 52, 53, 53, 54, 54, 55, 55, 56, 56, 57, 57, 58, 58, 59, 59, 60, 60, 61, 61, 62, 62, 63,
    63, 64, 64, 65, 65, 66, 66, 67, 67, 68, 68, 69, 69, 70, 70, 71, 71, 72, 72, 73, 73, 74, 74,
    75, 75, 76, 76, 77, 77, 78, 78, 79, 79, 80, 80, 81, 81, 82, 82, 83, 83, 84, 84, 85, 85, 86,
    86, 87, 87
};

unsigned char g_icono1_entra[72] = {
    0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13,
    14, 14, 15, 15, 16, 16, 17, 17, 18, 18, 19, 19, 20, 20, 21, 21, 22, 22, 23, 23, 24, 24, 25,
    25, 26, 26, 27, 27, 28, 28, 29, 29, 30, 30, 31, 31, 32, 32, 33, 33, 34, 34, 35, 35
};

unsigned char g_icono1_queda[40] = {
    36, 36, 37, 37, 38, 38, 39, 39, 40, 40, 41, 41, 42, 42, 43, 43, 44, 44, 45, 45, 46, 46, 47,
    47, 48, 48, 49, 49, 50, 50, 51, 51, 0, 0, 0, 0, 0, 0, 0, 0
};

unsigned char g_icono1_sale[66] = {
    52, 52, 53, 53, 54, 54, 55, 55, 56, 56, 57, 57, 58, 58, 59, 59, 60, 60, 61, 61, 62, 62, 63,
    63, 64, 64, 65, 65, 66, 66, 67, 67, 68, 68, 69, 69, 70, 70, 71, 71, 72, 72, 73, 73, 74, 74,
    75, 75, 76, 76, 77, 77, 78, 78, 79, 79, 80, 80, 81, 81, 82, 82, 83, 83, 84, 84
};

unsigned char g_icono2_entra[102] = {
    0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13,
    14, 14, 15, 15, 16, 16, 17, 17, 18, 18, 19, 19, 20, 20, 21, 21, 22, 22, 23, 23, 24, 24, 25,
    25, 26, 26, 27, 27, 28, 28, 29, 29, 30, 30, 31, 31, 32, 32, 33, 33, 34, 34, 35, 35, 36, 36,
    37, 37, 38, 38, 39, 39, 40, 40, 41, 41, 42, 42, 43, 43, 44, 44, 45, 45, 46, 46, 47, 47, 48,
    48, 49, 49, 50, 50
};

unsigned char g_icono2_queda[90] = {
    50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
    50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50,
    50, 50, 50, 50, 51, 51, 51, 52, 52, 52, 53, 53, 53, 54, 54, 54, 55, 55, 55, 56, 56, 56, 57,
    57, 57, 58, 58, 58, 59, 59, 59, 60, 60, 60, 50, 50, 50, 50, 50, 50, 50, 50, 50, 50
};

unsigned char g_icono2_sale[102] = {
    50, 50, 49, 49, 48, 48, 47, 47, 46, 46, 45, 45, 44, 44, 43, 43, 42, 42, 41, 41, 40, 40, 39,
    39, 38, 38, 37, 37, 36, 36, 35, 35, 34, 34, 33, 33, 32, 32, 31, 31, 30, 30, 29, 29, 28, 28,
    27, 27, 26, 26, 25, 25, 24, 24, 23, 23, 22, 22, 21, 21, 20, 20, 19, 19, 18, 18, 17, 17, 16,
    16, 15, 15, 14, 14, 13, 13, 12, 12, 11, 11, 10, 10, 9, 9, 8, 8, 7, 7, 6, 6, 5, 5, 4, 4, 3, 3,
    2, 2, 1, 1, 0, 0
};

/* 0x8001B8C0: el inventario, de principio a fin. Prepara las imagenes y dibuja el fondo; despues,
 * en cada vuelta, izquierda y derecha (o L1 y R1) cambian de icono (g_inventario_icono) y abajo (o
 * X) abre su lista: Inventario_AbreLista para ICONO_OBJETOS y ICONO_HECHIZOS y
 * Inventario_AbreEquipo para ICONO_EQUIPO. Con START sale: recarga el arma si cambio, POWERUP.TIM,
 * el mapa, los sprites de Kain y la musica. */
void Inventario_Abre(void)
{
    if (g_audio_activo != 0) {
        Audio_Pausa();
    }
    g_inv_fondo.pixeles = (unsigned long *)g_inv_fondo_pixeles;
    g_inv_piezas.pixeles = (unsigned long *)g_inv_piezas_pixeles;
    g_inventario_fondos = 0;
    g_inventario_kain = 0;
    g_iconos_mueven[ICONO_OBJETOS] = g_iconos_mueven[ICONO_EQUIPO] = g_iconos_mueven[ICONO_HECHIZOS] = 0;
    Marcador_DibujaFranja();
    PutDrawEnv(&g_bufer->draw);
    PutDispEnv(&g_bufer->disp);
    g_carga_animada = 1;
    Inventario_CargaImagenes();
    Inventario_ReparteIconos();
    Inventario_DibujaKain(1);
    g_carga_animada = 0;
    do {
        Mando_Lee();
        if (PULSADO(PADLleft) || PULSADO(PADL1)) {
            Sonido_TocaLatido();
            if (g_inventario_icono == ICONO_OBJETOS) {
                g_inventario_icono = ICONO_HECHIZOS;
            } else {
                g_inventario_icono--;
            }
        } else if (PULSADO(PADLright) || PULSADO(PADR1)) {
            Sonido_TocaLatido();
            if (g_inventario_icono == ICONO_HECHIZOS) {
                g_inventario_icono = ICONO_OBJETOS;
            } else {
                g_inventario_icono++;
            }
        } else if (PULSADO(PADLdown) || PULSADO(PADRdown)) {
            Sonido_TocaLatido();
            if (g_inventario_fondos < 2) {
                Inventario_RefrescaPantalla();
                Inventario_RefrescaPantalla();
            }
            if (g_iconos_mueven[g_inventario_icono] == 0) {
                g_iconos[g_inventario_icono].paso = 0;
                g_iconos[g_inventario_icono].sec = 0;
                g_iconos[g_inventario_icono].fija[1] = 1;
                g_iconos_mueven[g_inventario_icono] = 1;
            } else if (g_iconos[g_inventario_icono].sec == 2) {
                g_iconos[g_inventario_icono].sec = 0;
                g_iconos[g_inventario_icono].fija[1] = 1;
                g_iconos[g_inventario_icono].paso = g_iconos[g_inventario_icono].largo[2]
                    - g_iconos[g_inventario_icono].paso;
            } else if (g_iconos[g_inventario_icono].sec < 2) {
                g_iconos[g_inventario_icono].fija[1] = 1;
            }
            g_inventario_voz = 0x3C;
            switch (g_inventario_icono) {
            case ICONO_OBJETOS:
                Inventario_AbreLista(g_iconos_lista[ICONO_OBJETOS], g_inventario.num_objetos);
                break;
            case ICONO_EQUIPO:
                Inventario_AbreEquipo(g_iconos_lista[ICONO_EQUIPO]);
                break;
            case ICONO_HECHIZOS:
                Inventario_AbreLista(g_iconos_lista[ICONO_HECHIZOS], g_inventario.num_hechizos);
                break;
            }
        }
        if (!PULSADO(PADstart)) {
            Inventario_RefrescaPantalla();
        }
    } while (!PULSADO(PADstart));
    g_carga_animada = 1;
    g_vuelve_de = VUELVE_INVENTARIO;
    if (g_inventario_kain != 0) {
        Marcador_DibujaRetrato();
    }
    if (g_jefe != JEFE_NUPRAPTOR && g_jefe != JEFE_MALEK) {
        Imagen_Carga(&g_imagen_tim, "POWERUP.TIM", COLORES_8BITS, MEZCLA_MITAD, 0x3C0, 0, 0x80, 0xC8, 0x300, 0xD3);
    }
    Pantalla_PreparaFondos();
    Mapa_CargaSeccion(g_num_mapa, g_seccion, CARGA_TEXTURAS, CANCION_SI_CAMBIA);
    Marcador_CargaImagenes(MARCADOR_TODO);
    if (g_hechizo >= 0) {
        Marcador_DibujaElegido();
    }
    g_carga_animada = 1;
    Sprite_CargaKain();
    if (g_kain->forma != FORMA_HACHA && g_kain->forma != FORMA_ESPADA_ALMAS && g_kain->forma < FORMA_LOBO) {
        Sprite_LeeConjuro(g_kain->tipo_hechizo);
    }
    if (g_audio_activo != 0) {
        Audio_Reanuda();
    }
    g_carga_animada = 0;
    Sonido_ApagaTodo();
}

/* 0x8001BEC0: deja el inventario con las dos cosas del principio (0x20 y 0x25, el arma y
 * la armadura), borra lo que recuerda de sus tres listas y llama a
 * Inventario_PreparaIconos. */
void Inventario_Vacia(void)
{
    memset(g_inventario.objetos, 0xFF, 19);
    memset(g_inventario.equipo, 0xFF, 10);
    memset(g_inventario.hechizos, 0xFF, 13);
    g_inventario.num_objetos = 0;
    g_inventario.num_hechizos = 0;
    g_inventario.equipo[0] = EQUIPO_ESPADA;
    g_inventario.equipo[1] = EQUIPO_ARMADURA_HIERRO;
    g_inventario.num_equipo = 2;
    g_iconos_mueven[ICONO_OBJETOS] = g_iconos_mueven[ICONO_EQUIPO] = g_iconos_mueven[ICONO_HECHIZOS] = 0;
    g_rapidas_hay[RAPIDA_HECHIZOS] = g_rapidas_hay[RAPIDA_OBJETOS] = g_rapidas_hay[RAPIDA_FORMAS] = 0;
    g_lista_primera[LISTA_HECHIZOS] = g_lista_primera[LISTA_OBJETOS] = g_lista_primera[LISTA_EQUIPO] = 0;
    g_lista_cursor[LISTA_HECHIZOS] = g_lista_cursor[LISTA_OBJETOS] = g_lista_cursor[LISTA_EQUIPO] = 0;
    g_lista_elegido[LISTA_HECHIZOS] = g_lista_elegido[LISTA_OBJETOS] = g_lista_elegido[LISTA_EQUIPO] = 0;
    g_inventario_icono = ICONO_OBJETOS;
    g_inventario_kain = 0;
    Inventario_PreparaIconos();
}

/* 0x8001BFD8: calcula las 10 paginas de textura que usan los menus (g_inv_paginas)
 * con GetTPage y prepara con ellas las 10 primitivas DR_MODE de g_inv_modos. */
void Inventario_CalculaPaginas(void)
{
    long colores[10] = { COLORES_16BITS, COLORES_8BITS, COLORES_8BITS, COLORES_16BITS, COLORES_8BITS, COLORES_16BITS,
                         COLORES_16BITS, COLORES_8BITS, COLORES_16BITS, COLORES_8BITS };
    long x[10] = { 320, 512, 640, 832, 832, 704, 640, 704, 896, 768 };
    long y[10] = { 256, 256, 256, 256, 0, 256, 256, 256, 0, 0 };
    int i;

    for (i = 0; i < 10; i++) {
        g_inv_paginas[i] = GetTPage(colores[i], MEZCLA_MITAD, x[i], y[i]);
    }
    for (i = 0; i < 10; i++) {
        SetDrawMode(&g_inv_modos[i], 0, 0, g_inv_paginas[i], 0);
    }
}

/* 0x8001C16C: carga GAME/VORTTIM.ALL en g_bufer_pixeles y sube a la VRAM sus cuatro
 * imagenes: dos directamente, en (0x7A, 0x100) y (0x140, 0x100), y dos con
 * paleta por Imagen_Sube. */
void Inventario_CargaImagenes(void)
{
    Pill_CargaArchivo("GAME/VORTTIM.ALL", g_bufer_pixeles, 0);
    g_inv_fondo.rect.x = 0x7A;
    g_inv_fondo.rect.y = 0x100;
    g_inv_fondo.rect.w = 0xC6;
    g_inv_fondo.rect.h = 0xF0;
    g_inv_piezas.rect.x = 0x140;
    g_inv_piezas.rect.y = 0x100;
    g_inv_piezas.rect.w = 0xA0;
    g_inv_piezas.rect.h = 0xC8;
    g_inv_fondo.pixeles = (unsigned long *)(g_bufer_pixeles + 0x14);
    LoadImage(&g_inv_fondo.rect, g_inv_fondo.pixeles);
    DrawSync(0);
    g_inv_piezas.pixeles = (unsigned long *)(g_bufer_pixeles + 0x17368);
    LoadImage(&g_inv_piezas.rect, g_inv_piezas.pixeles);
    DrawSync(0);
    g_imagen_tim.paleta = (unsigned long *)(g_bufer_pixeles + 0x26D7C);
    g_imagen_tim.pixeles = (unsigned long *)(g_bufer_pixeles + 0x26F88);
    Imagen_Sube(&g_imagen_tim, COLORES_8BITS, 0x200, 0x100, 0xC4, 0xBE, 0x300, 0xFD);
    g_imagen_tim.paleta = (unsigned long *)(g_bufer_pixeles + 0x30114);
    g_imagen_tim.pixeles = (unsigned long *)(g_bufer_pixeles + 0x30320);
    Imagen_Sube(&g_imagen_tim, COLORES_8BITS, 0x280, 0x100, 0xC4, 0xBE, 0x300, 0xFB);
}

/* 0x8001C308: sube a la VRAM la imagen TIM tim como pagina de textura en (x, y), w x h, con los
 * colores que dice mode. Con COLORES_8BITS, antes hace semitransparente el color 0x1041 de su
 * paleta y la sube a (cx, cy). */
void Imagen_Sube(ImagenTIM *tim, int mode, int x, int y, int w, int h, int cx, int cy)
{
    short *clut;
    int i;

    if (mode == COLORES_8BITS) {
        clut = (short *)tim->paleta;
        for (i = 0; i < 256; i++, clut++) {
            if (*clut == 0x1041) {
                *clut |= 0x8000;
            }
        }
        LoadClut(tim->paleta, cx, cy);
    }
    LoadTPage(tim->pixeles, mode, MEZCLA_MITAD, x, y, w, h);
}

/* 0x8001C3DC: prepara las tres secuencias de cuadros de g_iconos. */
void Inventario_PreparaIconos(void)
{
    g_iconos[ICONO_OBJETOS].seq[0] = g_icono0_entra;
    g_iconos[ICONO_OBJETOS].seq[1] = g_icono0_queda;
    g_iconos[ICONO_OBJETOS].seq[2] = g_icono0_sale;
    g_iconos[ICONO_OBJETOS].largo[0] = 0x47;
    g_iconos[ICONO_OBJETOS].largo[1] = 0x1F;
    g_iconos[ICONO_OBJETOS].largo[2] = 0x47;
    g_iconos[ICONO_OBJETOS].fija[0] = 0;
    g_iconos[ICONO_OBJETOS].fija[1] = 1;
    g_iconos[ICONO_OBJETOS].fija[2] = 0;
    g_iconos[ICONO_EQUIPO].seq[0] = g_icono1_entra;
    g_iconos[ICONO_EQUIPO].seq[1] = g_icono1_queda;
    g_iconos[ICONO_EQUIPO].seq[2] = g_icono1_sale;
    g_iconos[ICONO_EQUIPO].largo[0] = 0x47;
    g_iconos[ICONO_EQUIPO].largo[1] = 0x1F;
    g_iconos[ICONO_EQUIPO].largo[2] = 0x41;
    g_iconos[ICONO_EQUIPO].fija[0] = 0;
    g_iconos[ICONO_EQUIPO].fija[1] = 1;
    g_iconos[ICONO_EQUIPO].fija[2] = 0;
    g_iconos[ICONO_HECHIZOS].seq[0] = g_icono2_entra;
    g_iconos[ICONO_HECHIZOS].seq[1] = g_icono2_queda;
    g_iconos[ICONO_HECHIZOS].seq[2] = g_icono2_sale;
    g_iconos[ICONO_HECHIZOS].largo[0] = 0x65;
    g_iconos[ICONO_HECHIZOS].largo[1] = 0x59;
    g_iconos[ICONO_HECHIZOS].largo[2] = 0x65;
    g_iconos[ICONO_HECHIZOS].fija[0] = 0;
    g_iconos[ICONO_HECHIZOS].fija[1] = 1;
    g_iconos[ICONO_HECHIZOS].fija[2] = 0;
}

/* 0x8001C51C: carga los iconos (Inventario_CargaIconos), apunta sus fichas y pixeles en
 * dos tablas y prepara las primitivas. */
void Inventario_ReparteIconos(void)
{
    Inventario_CargaIconos();
    g_iconos_fichas[ICONO_OBJETOS] = g_icono_objetos_fichas;
    g_iconos_fichas[ICONO_EQUIPO] = g_icono_equipo_fichas;
    g_iconos_fichas[ICONO_HECHIZOS] = g_icono_hechizos_fichas;
    g_iconos_pixeles[ICONO_OBJETOS] = g_icono_objetos_pixeles;
    g_iconos_pixeles[ICONO_EQUIPO] = g_icono_equipo_pixeles;
    g_iconos_pixeles[ICONO_HECHIZOS] = g_icono_hechizos_pixeles;
    Inventario_PreparaPrimitivas(g_icono_hechizos_fichas, g_icono_objetos_pixeles, g_icono_equipo_pixeles,
                                 g_icono_hechizos_pixeles);
}

/* 0x8001C5A4: prepara las primitivas de los menus (Poligono_IniciaSprt para los
 * sprites: semitransparencia, sombreado, u, v, x, y, ancho y alto). No usa sus
 * argumentos. */
void Inventario_PreparaPrimitivas(FichaCuadro *fichas, unsigned char *pixeles0, unsigned char *pixeles1,
                                  unsigned char *pixeles2)
{
    Poligono_IniciaSprt(&g_sprites_iconos[0], 0, 1, 0, 0x7C, 0x9B, 0x3B, 0x12, 0x12);
    Poligono_IniciaSprt(&g_sprites_iconos[1], 0, 1, 0x36, 0x7C, 0xD0, 0x33, 0x14, 0x45);
    Poligono_IniciaSprt(&g_sprites_iconos[2], 0, 1, 0x12, 0x7C, 0x104, 0x3E, 0x24, 0xF);
    Poligono_IniciaSprt(&g_sprite_icono.sprite, 0, 1, 0, 0, 0, 0, 0, 0);
    Poligono_IniciaSprt(&g_sprite_marco, 0, 1, 0x4B, 0x7C, 0, 0, 0x24, 0x24);
    Poligono_IniciaSprt(&g_sprite_flechas, 0, 1, 0, 0, 0, 0, 0x12, 0x24);
    Poligono_IniciaSprt(&g_sprite_cifras, 0, 1, 0, 0, 0, 0, 7, 8);
    Poligono_IniciaFT4(&g_poli_objeto, 0, 1);
    g_sprite_cifras.clut = 0x3F70;
    g_poli_objeto.tpage = g_inv_paginas[4];
    Poligono_IniciaSprt(&g_sprite_fondo_equipo, 0, 1, 0, 0x5F, 0x7C, 0x87, 0xC3, 0x5E);
    g_sprite_fondo_equipo.clut = 0x3EF0;
    Poligono_IniciaSprt(&g_sprite_fondo_lista, 0, 1, 0, 0x5E, 0x7C, 0x87, 0xC0, 0x5D);
    g_sprite_fondo_lista.clut = 0x3F70;
    Poligono_IniciaSprt(&g_sprite_pieza, 0, 1, 0, 0x5E, 0, 0, 0x18, 0x14);
    g_sprite_pieza.clut = 0x3F70;
    Poligono_IniciaFT4(&g_poli_ficha, 0, 1);
    g_poli_ficha.u0 = 0;
    g_poli_ficha.v0 = 0;
    g_poli_ficha.u1 = 0xC0;
    g_poli_ficha.v1 = 0;
    g_poli_ficha.u2 = 0;
    g_poli_ficha.v2 = 0x5D;
    g_poli_ficha.u3 = 0xC0;
    g_poli_ficha.v3 = 0x5D;
    g_poli_ficha.tpage = g_inv_paginas[3];
}

/* 0x8001C8A4: la lista del icono n (ICONO_OBJETOS o ICONO_HECHIZOS), con total objetos. Con
 * izquierda y derecha se mueve (Inventario_MueveCursor); con X pone el objeto elegido en la ruleta
 * (Inventario_EligeHueco) si no estaba ya, y con el circulo lo abre (Inventario_AbreFicha). Al
 * parar 60 vueltas sobre uno, la voz lo describe (Sonido_TocaInv). Sale con arriba, el cuadrado o
 * START. */
void Inventario_AbreLista(int n, int total)
{
    int cursor;
    int primera;
    int pintar;
    int k;
    int i;
    int esta;

    pintar = 2;
    k = 2;
    cursor = g_lista_cursor[n];
    primera = g_lista_primera[n];
    do {
        Mando_Lee();
        if (g_inventario_voz >= 0) {
            g_inventario_voz--;
        }
        if (total != 0) {
            if (PULSADO(PADLleft) || PULSADO(PADL1)) {
                pintar = 2;
                Sonido_TocaLatido();
                Audio_Detiene();
                Inventario_MueveCursor(&cursor, &primera, total - 1, 1);
            } else if (PULSADO(PADLright) || PULSADO(PADR1)) {
                pintar = 2;
                Sonido_TocaLatido();
                Audio_Detiene();
                Inventario_MueveCursor(&cursor, &primera, total - 1, 2);
            } else if (PULSADO(PADRdown)) {
                esta = 0;
                for (i = 1; i < 5; i++) {
                    if (g_rapidas[n][i] == g_lista_elegido[n]) {
                        esta = 1;
                    }
                }
                if (esta == 0 && g_lista_elegido[n] < 0x15) {
                    pintar = 2;
                    Inventario_EligeHueco(g_lista_cursor[n], n, total);
                }
            } else if (PULSADO(PADRright)) {
                pintar = 2;
                Inventario_AbreFicha(g_lista_elegido[n]);
            }
            if (g_inventario_voz == 0) {
                Sonido_ApagaTodo();
                Audio_Detiene();
                Sonido_TocaInv(g_lista_elegido[n]);
            }
            if (pintar != 0) {
                g_inventario_voz = 0x3C;
                g_lista_cursor[n] = cursor;
                g_lista_primera[n] = primera;
                pintar--;
                g_bufer->draw.tpage = g_inv_paginas[1];
                PutDrawEnv(&g_bufer->draw);
                DrawPrim(&g_sprite_fondo_lista);
                Inventario_DibujaLista(n, g_lista_primera[n], total, g_lista_cursor[n]);
                DrawPrim(&g_inv_modos[0]);
                Inventario_DibujaMarcoRapida(1, k);
                Inventario_DibujaHuecos(-1, n);
                if (k != 0) {
                    k--;
                }
            }
        } else {
            g_bufer->draw.tpage = g_inv_paginas[1];
            PutDrawEnv(&g_bufer->draw);
            DrawPrim(&g_sprite_fondo_lista);
        }
        if (!PULSADO(PADstart)) {
            Inventario_RefrescaPantalla();
        }
    } while (!PULSADO(PADLup) && !PULSADO(PADRleft) && !PULSADO(PADstart));
    Audio_Detiene();
    g_iconos[g_inventario_icono].fija[1] = 0;
    g_inventario_fondos = 0;
}

/* 0x8001CD20: lo mismo para la lista de ICONO_EQUIPO (n), que tiene g_inventario.num_equipo
 * entradas: con X se pone la entrada elegida, una armadura (desde EQUIPO_ARMADURA_HIERRO) o un arma
 * (desde EQUIPO_ESPADA; pasa a ser su forma), y g_inventario_kain a 3 pide volver a dibujar a Kain.
 * Con el circulo suena su descripcion larga (Voz_PoneDes). */
void Inventario_AbreEquipo(int n)
{
    int cursor;
    int primera;
    int pintar;
    int fondo;
    unsigned char *p;

    cursor = g_lista_cursor[n];
    fondo = 2;
    primera = g_lista_primera[n];
    pintar = 2;
    do {
        Mando_Lee();
        if (g_inventario_voz >= 0) {
            g_inventario_voz--;
        }
        if (fondo != 0) {
            fondo--;
            DrawPrim(&g_inv_modos[2]);
            DrawPrim(&g_sprite_fondo_equipo);
        }
        if (g_inventario.num_equipo != 0) {
            if (PULSADO(PADLleft) || PULSADO(PADL1)) {
                pintar = 2;
                Sonido_TocaLatido();
                Audio_Detiene();
                Inventario_MueveCursor(&cursor, &primera, g_inventario.num_equipo - 1, 1);
            } else if (PULSADO(PADLright) || PULSADO(PADR1)) {
                pintar = 2;
                Sonido_TocaLatido();
                Audio_Detiene();
                Inventario_MueveCursor(&cursor, &primera, g_inventario.num_equipo - 1, 2);
            } else if (PULSADO(PADRdown)) {
                unsigned char *lista = g_inventario.equipo;

                p = &lista[g_lista_cursor[n] + g_lista_primera[n]];
                if (*p >= EQUIPO_ARMADURA_HIERRO) {
                    g_kain->armadura = *p - EQUIPO_ARMADURA_HIERRO;
                } else {
                    g_kain->forma = *p - EQUIPO_ESPADA;
                    g_equipo_forma = g_kain->forma;
                }
                g_inventario_kain = 3;
            } else if (PULSADO(PADRright)) {
                Sonido_ApagaTodo();
                Voz_PoneDes(g_lista_elegido[n]);
                g_inventario_voz = -1;
            }
            if (g_inventario_voz == 0) {
                Sonido_ApagaTodo();
                Audio_Detiene();
                Sonido_TocaInv(g_lista_elegido[n]);
            }
            if (pintar != 0) {
                g_inventario_voz = 0x3C;
                g_lista_cursor[n] = cursor;
                pintar--;
                g_lista_primera[n] = primera;
                Inventario_DibujaLista(n, g_lista_primera[n], g_inventario.num_equipo, g_lista_cursor[n]);
            }
        }
        if (!PULSADO(PADstart)) {
            Inventario_RefrescaPantalla();
        }
        if (g_audio_activo != 0) {
            Audio_Rellena();
        }
    } while (!PULSADO(PADLup) && !PULSADO(PADRleft) && !PULSADO(PADstart));
    Audio_Detiene();
    g_iconos[g_inventario_icono].fija[1] = 0;
    g_inventario_fondos = 0;
}
