#ifndef VARIABLES_H
#define VARIABLES_H

#include "tipos.h"
#include "psyq.h"
#include "constantes.h"

/* Variables globales del juego que usan varios archivos, y sus tipos. Las que se
 * llaman D_XXXXXXXX (su direccion) no tienen nombre todavia: no se sabe que son.
 * Lo que va detras de cada variable es su explicacion de config/nombres.txt, sin
 * acentos: se cambia alli y se copia aqui con `python3 tools/nombres.py comenta`. */

/* Tablas de bits (1 bit por elemento) que se ponen a cero juntas
 * (Juego_BorraHechos y Juego_BorraPartida) */
extern unsigned char g_avisos_dichos[]; /* un bit por aviso que ya se ha dicho */
extern unsigned char g_reglas_puestas[]; /* un bit por regla que esta aplicada */
extern unsigned char g_senales[]; /* senales del mapa, un bit cada una */
extern unsigned char g_objetos_quitados[]; /* un bit por personaje que ya no esta */
extern unsigned char g_recogidas_hechas[]; /* un bit por objeto del suelo ya recogido */
extern unsigned char g_zonas_abiertas[]; /* un bit por zona que ya se ha abierto */
extern unsigned char g_casillas_hechas[]; /* un bit por casilla especial que ya ha hablado */

extern u8 g_formas_gastan; /* las formas que gastan energia, un bit cada una (GASTA_, Kain_GastaEnergia) */
extern s16 g_light; /* lo que le queda al hechizo LIGHT */
extern u8 g_beguile; /* 1 mientras dura BEGUILE, los enemigos no persiguen a Kain */

extern s32 g_fuera_seccion; /* ultima seccion del mapa 1 en la que estuvo Kain, para ensenarlo en el plano desde los
                             * otros mapas */
extern s32 g_num_mapa; /* numero del mapa actual */
extern s32 g_seccion; /* seccion actual del mapa, en una cuadricula de 10 de ancho */
extern unsigned char g_fuera_x; /* ultima casilla de Kain en el mapa 1, en x */
extern unsigned char g_fuera_y; /* ultima casilla de Kain en el mapa 1, en y */

extern s32 g_camara_antes_x; /* esquina de la camara en la vuelta anterior, en x, en pixeles x 65536 */
extern s32 g_camara_antes_y; /* esquina de la camara en la vuelta anterior, en y, en pixeles x 65536 */
extern s32 g_camara_antes_px; /* esquina de la camara en la vuelta anterior, en x, en pixeles */
extern s32 g_camara_antes_py; /* esquina de la camara en la vuelta anterior, en y, en pixeles */
extern s32 g_camara_x; /* esquina de la camara en el mapa, en x, en pixeles x 65536 */
extern s32 g_camara_y; /* esquina de la camara en el mapa, en y, en pixeles x 65536 */
extern s32 g_camara_px; /* esquina de la camara en el mapa, en x, en pixeles */
extern s32 g_camara_py; /* esquina de la camara en el mapa, en y, en pixeles */

extern s32 g_fuente_depuracion; /* canal de la fuente de depuracion */

extern s16 g_barra_energia; /* altura que debe tener la barra de energia */
extern s16 g_barra_energia_hecha; /* altura de la barra de energia que se ve */
extern unsigned char g_energia_sube; /* 1 si la barra de energia ha crecido y 0 si ha bajado */
extern s16 g_marcador_cambios; /* un bit por cada parte del marcador que hay que volver a dibujar (CAMBIO_) */

extern s32 g_contador1_lineas; /* lineas de pantalla que tardo la vuelta anterior, segun el contador 1 */

/* Un color de las paletas que traen los sprites (docs/SPRITES.md). */
typedef struct {
    unsigned char r, g, b;
} ColorRGB;
extern ColorRGB g_paleta_rgb[256]; /* paleta del ultimo sprite cargado, 256 colores RGB */

extern s8 g_malek_empujones; /* veces que Kain ha empujado a Malek en esta tanda, que cae a la tercera */
extern s8 g_malek_caidas; /* caidas de Malek mas una, y en el barrido el paso de su animacion */
extern s16 g_malek_repite; /* ataques seguidos de Malek, y en el barrido hasta donde llega */
extern u8 g_malek_espera; /* cuadros que faltan para el ataque o el paso siguiente de Malek */
extern u8 g_malek_fase; /* fase de la lucha contra Malek, de 0 a 4 y 100 en el barrido */
extern s32 g_malek_y; /* altura del barrido de Malek */

/* Lo que dibuja el mapa en uno de los buferes (Mapa_DibujaBajas y Mapa_DibujaAltas). */
typedef struct {
    DRAWENV draw2;       /* +0x0000: su entorno de dibujo, de 240 x 240 (Pantalla_PreparaBloque) */
    DR_ENV env2;         /* +0x005C: draw2 en primitiva, al final de ot0 */
    DRAWENV draw3;       /* +0x009C: otro igual */
    DR_ENV env3;         /* +0x00F8: draw3 en primitiva, al final de ot2 */
    short x;             /* +0x0138: donde empieza el mapa en pantalla */
    short y;
    POLY_GT4 suelo[200]; /* +0x013C: casillas del suelo */
    POLY_GT4 altas[200]; /* +0x29DC: las que reparte g_poligono_libre */
    TILE fondo;          /* +0x527C: detras del mapa, si se ve alguna casilla sin suelo */
    TILE negras[200];    /* +0x528C: casillas negras */
    unsigned char pad5F0C[0xC]; /* no lo usa nadie */
} EntornoMapa;

/* Bufer de dibujo (hay dos: doble bufer). 0x7894 bytes. */
typedef struct {
    DRAWENV draw;                /* 0x0000 */
    DISPENV disp;                /* 0x005C */
    unsigned long ot0[0x204];    /* 0x0070: tablas de ordenacion */
    unsigned long ot1[0x204];    /* 0x0880 */
    unsigned long ot2[0x204];    /* 0x1090 */
    unsigned long ot_uno[30];    /* 0x18A0: 30 tablas de una entrada */
    BLKFILL fondo;               /* 0x1918: rectangulo (Pantalla_DibujaFondos) */
    SPRT sprite;                 /* 0x1928: sprite (Pantalla_DibujaFondos) */
    u8 pad193C[0x40];            /* 0x193C: no lo usa nadie; es lo que ocupa un DR_ENV */
    EntornoMapa mapa;            /* 0x197C */
} BuferDibujo;

extern BuferDibujo g_buferes[2]; /* los dos buferes de dibujo */
extern BuferDibujo *g_bufer; /* el bufer de dibujo activo */
/* Copia el trozo r de la VRAM a (X, Y) del bufer en el que se dibuja o del que se ve. */
#define COPIA_AL_BUFER(r, X, Y) \
    { \
        int x_ = X; \
        int y_ = Y; \
        MoveImage(r, g_bufer->draw.clip.x + x_, g_bufer->draw.clip.y + y_); \
    }
#define COPIA_A_LA_PANTALLA(r, X, Y) \
    { \
        int x_ = X; \
        int y_ = Y; \
        MoveImage(r, g_bufer->disp.disp.x + x_, g_bufer->disp.disp.y + y_); \
    }

extern u8 g_barra_energia_max_hecha; /* tramos de la barra de energia que se ven */

/* Volumenes del audio (Audio_CalculaVolumenes): ajuste de opciones x 0xA3 */
extern s8 g_ajustes[2]; /* los dos volumenes elegidos en las opciones (VOLUMEN_), de 0 a 100 */
extern s32 g_volumen_voz; /* volumen de las voces y de los efectos */
extern s32 g_volumen_musica; /* volumen de la musica */
extern u8 g_voces_ultima; /* donde se mete la siguiente voz */
extern u8 g_voces_primera; /* la proxima voz que se dira */

/* Estado del audio que se lee del CD mientras suena (Audio_Empieza y siguientes) */
extern s32 g_audio_tipo; /* que suena en streaming (AUDIO_), la musica o una voz */
extern s32 g_audio_paso; /* paso de la carga del audio */
extern s32 g_audio_peticion; /* la peticion de lectura del audio */
extern s32 g_audio_pide; /* 1 si hay que rellenar medio bufer */
extern s32 g_audio_carga; /* 1 mientras quedan datos por cargar */
extern s32 g_audio_activo; /* 1 desde que empieza el primer audio en streaming */
extern s32 g_audio_terminado; /* 1 cuando el audio ha terminado o se ha detenido */
extern s32 g_audio_parado; /* 1 si la voz de la SPU esta apagada */
extern s32 g_voz_en_marcha; /* numero de la voz que suena, 0 con una cancion. Nadie lo lee */
extern s32 g_audio_queda; /* bytes que quedan por leer de la cancion o la voz */
extern s32 g_audio_pausa; /* vueltas que faltan para dar por acabada la cancion o la voz (Audio_Atiende) */

extern unsigned char g_poli_globmiss_datos[0x30]; /* a lo que apunta g_poli_globmiss */
extern void *g_poli_globmiss; /* poligono de los dibujos de GLOBMISS que van sobre Kain, REPEL y el cuerpo que espera */

extern u8 g_sangre_empieza; /* 1 si la vida ha subido y tiene que gotear sangre (Marcador_PoneVida) */

extern u8 g_rastro_copias; /* cuantas copias tiene el rastro de Kain, 0 si no deja */
extern u8 g_rastro_guardadas; /* copias que tenia el rastro antes del destello, para volver a ponerlas */
extern u8 g_destello; /* cuadros que le quedan al destello de Kain, de 0x60 a 0 (Kain_Destella) */

extern s8 g_veneno; /* lo que le queda al veneno, quita 10 de vida cada 240 vueltas. -1 mientras se va */
extern u8 g_sangre_normal; /* 1 si las paletas de la sangre ya estan en su rojo normal */
extern u8 g_veneno_baja; /* 1 mientras el veneno baja de la barra de vida (Kain_BajaVeneno) */

extern s16 g_barra_vida; /* altura que debe tener la barra de vida */
extern s16 g_barra_vida_hecha; /* altura de la barra de vida que se ve */
extern u8 g_vida_sube; /* 1 si la barra de vida ha crecido y 0 si ha bajado */
extern u8 g_sangre_llega; /* 1 cuando la gota llega a la barra de vida, que entonces sube */

/* Sprites del marcador (Marcador_PreparaSprites) y de las listas rapidas
 * (Inventario_PreparaRapida). */
extern SPRT g_sprite_barra; /* sprite con el que se dibujan las barras y las cifras del marcador */
extern SPRT g_sprite_golpes; /* sprite de los golpes de Kain en el marcador */
extern SPRT g_sprite_sangre; /* sprite de la sangre que gotea en el marcador */
extern SPRT g_sprite_salpicadura; /* sprite de la salpicadura en la barra de vida */
extern SPRT g_sprite_tramo; /* sprite del tramo nuevo de la barra de energia */
extern SPRT g_sprite_fondo; /* sprite con el que se vuelve a poner el fondo del marcador */
extern SPRT D_801E2260; /* solo se prepara (Marcador_PreparaSprites) */
extern SPRT g_sprite_pie_energia; /* sprite del pie de la barra de energia */
extern SPRT g_sprite_rapida_cifras; /* sprite de las cifras de las listas rapidas */
extern SPRT g_sprite_rapida_objeto; /* sprite de los dibujos de las listas rapidas */
extern SPRT g_sprite_rapida_letras; /* sprite de los marcos y letras de las listas rapidas */
extern SPRT g_sprite_mvp; /* sprite de la imagen MVP.TIM (Pantalla_MuestraMVP) */

extern u8 g_vista_x; /* primera columna de casillas de la vista */
extern u8 g_vista_y; /* primera fila de casillas de la vista */
extern s32 g_casillas_vista; /* casillas que caben a lo ancho de la vista, mas una */

extern u8 g_jefe; /* contra quien es la lucha del mapa 5 que esta en marcha (JEFE_) */

/* Los poligonos de los menus de la partida (Partida_PreparaPoligonos). */
extern POLY_FT4 g_poli_aviso; /* poligono de los avisos de la tarjeta (Partida_DibujaAviso) */
extern POLY_FT4 g_poli_lista; /* poligono de las entradas de la lista de partidas, y de la letra pequena */
extern POLY_FT4 g_poli_cartel; /* poligono de los carteles de guardar y cargar (Partida_DibujaCartel) */

extern s32 g_tarjeta1; /* estado de la tarjeta de memoria de la ranura 1 (TARJETA_, Tarjeta_PideEstado) */
extern s32 g_tarjeta2; /* estado de la tarjeta de memoria de la ranura 2 (TARJETA_) */

extern s32 D_800A7C70; /* lo devuelve y lo pone a 0 func_80059E00, que no llama nadie */

/* Peticion de lectura de PILL.BIG (0x1C bytes; la rellena Pill_PideLectura). */
typedef struct {
    CdlLOC pos;  /* posicion en el CD; la usa CdControlB al reintentar */
    unsigned char *destino; /* donde se escribe lo leido */
    s32 sectores;
    volatile s32 estado; /* como va (PETICION_); lo cambia tambien el aviso del CD, Pill_AvisoOrden */
    s32 *fin;    /* ultima palabra del destino: vale 0xADE00EDA hasta que llega la lectura */
    s32 tamano;  /* tamano en bytes del archivo pedido (Pill_PideArchivo) */
    void (*aviso)(int tamano); /* funcion a la que se llama al terminar, o 0 */
} PeticionCD;

extern PeticionCD g_peticiones[16]; /* las 16 peticiones de lectura del CD */
extern s32 g_peticion; /* la peticion que se atiende */
extern s32 g_peticion_nueva; /* la peticion que usara la proxima lectura */
extern s32 g_cd_resultado; /* resultado de la ultima lectura (Pill_LeeSectores) */

extern u8 g_mortanius_quedan; /* personajes que pueden llamar todavia los ayudantes de Mortanius, 10 al empezar */
extern u8 g_mortanius_fase; /* 1 cuando los dos ayudantes de Mortanius han caido y lucha solo */
extern u8 g_mortanius_vivos; /* esqueletos que quedan en pie en la lucha contra Mortanius */
extern u8 g_mortanius_turno; /* a cual de los dos ayudantes de Mortanius le toca llamar */
extern u8 g_mortanius_primeros; /* ayudantes de Mortanius que faltan por salir, 2 al empezar */
extern u8 g_mortanius_copia_espera; /* cuadros que faltan para que Mortanius saque otra copia suya */
extern u8 g_mortanius_caido; /* cuadros que faltan para que Mortanius se levante */
extern u8 g_mortanius_vidas; /* veces que Mortanius puede levantarse todavia, 2 al empezar */

extern s32 g_apaga_volumen; /* volumen que va bajando mientras la musica se apaga, 0 si no */
extern s32 g_apaga_paso; /* lo que baja g_apaga_volumen en cada vuelta */

extern TILE g_tiles_cuerpo[0x300]; /* primitivas TILE de las particulas de los cuerpos, 0x300 */
extern TILE g_tiles_sangre[0x200]; /* primitivas TILE de las gotas de sangre, 0x200 */

extern s32 g_huecos_x[8]; /* sitio en la VRAM de cada hueco de texturas, en x */
extern s32 g_huecos_y[8]; /* sitio en la VRAM de cada hueco de texturas, en y */
extern s32 g_huecos_modo[8]; /* mezcla de cada hueco de texturas al ser semitransparente (MEZCLA_) */
extern u16 g_huecos_pagina[8]; /* pagina de textura de cada hueco (Mapa_CalculaPaginas) */

extern u8 g_personajes_cargados[10]; /* tipo de personaje de cada plantilla que ya esta cargado */

extern u8 g_barra_vida_max_hecha; /* altura del tope de la barra de vida que se ve */

extern u8 g_sistemas_libres[4]; /* 1 en los sistemas de particulas libres */

extern u8 g_ocupacion[][80]; /* quien esta en cada casilla, 0 nadie, NUMERO_KAIN o el numero de un personaje */

extern s32 g_escala; /* escala de la vista, 4096 es el tamano normal */

/* Los bufers del audio que se lee del CD mientras suena (Audio_Prepara). */
extern s32 *g_audio_bufer; /* puntero a g_audio_trozo, el trozo recien leido */
extern s32 g_audio_trozo[0x1A00]; /* el trozo de 0x6800 bytes que se lee del CD y se sube a la SPU */
extern unsigned long g_spu_audio; /* sitio en la SPU del audio en streaming, dos mitades de 0x6800 bytes */
extern s32 g_spu_audio2; /* sitio en la SPU de la segunda mitad del audio en streaming */
extern s32 g_audio_spu; /* copia de g_spu_audio que usa Audio_Rellena */
extern s32 g_audio_spu2; /* copia de g_spu_audio2. Nadie la lee */

extern u8 g_bando1_tipos[8]; /* tipos de personaje que son del bando 1 */

extern s32 g_concept_intacto; /* 1 si CONCEPT.TIM no esta cambiado (Imagen_CompruebaConcept). Si lo esta, Kain no
                               * pasa de FORMA_PROLOGO a FORMA_ESPADA */

extern short g_paleta_tramo[256]; /* colores del tramo nuevo, que usa tambien la recogida que sube la energia maxima */

extern u8 g_direccion_signos[11]; /* direccion (DIR_) segun el signo de cada diferencia, que se da como suma de los
                                   * LADO_ (Objeto_DaDireccion) */

extern u8 g_tramo_energia; /* tramo de la barra de energia que se anima al subir la maxima, de 5 en 5 */

extern u8 g_lzss_ventana[4096]; /* los ultimos 4096 bytes descomprimidos (Lzss_Descomprime) */

/* Lectura seguida de PILL.BIG (docs/PILL_BIG.md). */
extern s32 g_pill_leido; /* posicion en el bufer de lectura de 8 KB */
extern s32 g_pill_bloque; /* siguiente bloque de 8 KB por leer */

/* Videos (docs/VIDEO.md). */
extern char *g_videos_vuelo_nombre[8]; /* nombre en el disco del video de la llegada a cada sitio, por DESTINO_ */
extern char *g_videos_extra_nombre[4]; /* nombre en el disco de cada video extra, por EXTRA_ */
extern char *g_videos_nombre[18]; /* nombre en el disco de cada video de la historia, por VIDEO_ */
extern long g_videos_vuelo_cuadros[8]; /* cuantos cuadros tiene el video de la llegada a cada sitio, por DESTINO_ */
extern long g_videos_cuadros[18]; /* cuantos cuadros tiene cada video de la historia, por VIDEO_ */
extern long g_videos_extra_cuadros[4]; /* cuantos cuadros tiene cada video extra, por EXTRA_ */

extern unsigned long g_efectos_spu[]; /* direccion en la SPU de cada efecto de sonido */

/* Bufers de los que copian Sprite_LeeBytesGrande y Sprite_LeeBytes (desde la posicion
 * g_leido). Al de trabajo se descomprimen ademas los sprites. */
extern unsigned char g_bufer_trabajo[0x10800]; /* bufer grande para leer y descomprimir, 33 sectores del CD */
extern unsigned char g_bufer_lectura[0x2000]; /* bufer de lectura de 8 KB */

/* Deja n bytes con el valor v (0 o -1) desde destino: byte a byte hasta alinear a 4,
 * luego de 4 en 4 y el resto byte a byte. Es una macro porque el original repite el
 * codigo en el sitio (dos veces en Sprite_SubeCuadro) y calcula destino antes que n. */
#define RELLENA(destino, v, n) { \
    unsigned char *p = destino; \
    unsigned char *q; \
    int quedan = n; \
    int sueltos = (long)p & 3; \
    int palabras; \
    int resto; \
    int j; \
    \
    if (sueltos != 0) { \
        sueltos = 4 - sueltos; \
        quedan -= sueltos; \
        q = p; \
        while (sueltos--) { \
            *q++ = v; \
        } \
        p = q; \
    } \
    palabras = quedan >> 2; \
    for (j = 0; j < palabras; j++) { \
        *(long *)p = v; \
        p += 4; \
    } \
    resto = quedan & 3; \
    if (resto != 0) { \
        q = p; \
        while (resto--) { \
            *q++ = v; \
        } \
    } \
}

extern unsigned char g_bufer_medida[]; /* zona que borran Depura_MideMemset y Depura_MideBorra para medir el tiempo */

extern char g_spu_reparto[]; /* tabla con la que la biblioteca reparte la memoria de la SPU (SpuInitMalloc) */
extern short g_volumen_distancia; /* lo que baja el volumen de un efecto por cada casilla que esta lejos de Kain */

/* Imagen TIM leida de PILL.BIG por Imagen_Lee (solo los campos conocidos). */
typedef struct {
    unsigned long mode;     /* +0x00: flags de la cabecera TIM (bit 3: con paleta) */
    RECT rect;              /* +0x04: zona de la VRAM de los pixeles */
    RECT rect_paleta;       /* +0x0C: y de su paleta */
    unsigned long *pixeles; /* +0x14: bufer de los pixeles */
    unsigned long *paleta;  /* +0x18: bufer de la paleta */
} ImagenTIM;
extern ImagenTIM g_imagen_tim; /* donde se cargan las demas imagenes TIM (Imagen_Carga, Marcador_CargaImagenes) */

extern ImagenTIM g_imagen_inicio; /* imagen TIM de la pantalla de inicio */
extern unsigned char g_bufer_pixeles[]; /* bufer grande para los pixeles de las imagenes */

extern ImagenTIM g_imagen_pantalla; /* imagen TIM de las pantallas fijas */
extern DISPENV g_pantalla_24; /* entorno de pantalla de 24 bits por pixel, el de las imagenes fijas */

extern long g_pill_tamano; /* tamano del ultimo archivo leido */

/* Entrada del indice de PILL.BIG (docs/PILL_BIG.md). */
typedef struct {
    unsigned long hash;     /* hash del nombre (Pill_HashNombre) */
    long tamano;            /* tamano en bytes */
    long posicion;          /* posicion en bytes dentro de PILL.BIG */
} EntradaPill;

extern EntradaPill g_pill_indice[]; /* indice de PILL.BIG */
extern long g_pill_entradas; /* cuantos archivos hay en PILL.BIG */
extern unsigned char g_carga_animada; /* si no es 0, las lecturas de PILL.BIG ensenan la animacion de carga
                                       * (Pantalla_AnimaCarga) */

/* Lo que tiene Kain (45 bytes; Inventario_Vacia). 0xFF, sitio libre. */
typedef struct {
    unsigned char objetos[19];
    unsigned char equipo[10];   /* armas y armaduras (Inventario_DaEquipo) */
    unsigned char hechizos[13];
    unsigned char num_objetos;  /* cuantos hay de cada clase */
    unsigned char num_equipo;
    unsigned char num_hechizos;
} Inventario;
extern Inventario g_inventario; /* lo que tiene Kain, 19 objetos, 10 armas y armaduras, 13 hechizos y cuantos hay de
                                 * cada clase */
extern unsigned char g_rapidas_hay[3]; /* 1 en las listas rapidas que no estan vacias */
extern unsigned char g_iconos_mueven[3]; /* 1 en los iconos del inventario que se estan animando */
extern unsigned char g_lista_primera[3]; /* primera entrada que se ve de cada lista del inventario */
extern unsigned char g_lista_cursor[3]; /* sitio del cursor en cada lista del inventario */
extern unsigned char g_lista_elegido[3]; /* lo elegido en cada lista del inventario */
extern unsigned char g_inventario_icono; /* el icono elegido en el inventario (ICONO_), que abre su lista */
extern unsigned char g_inventario_kain; /* 3 si hay que dibujar a Kain con el equipo nuevo, 2 para copiarlo al otro
                                         * bufer y 1 cuando ya esta */

extern unsigned char g_icono0_entra[72]; /* cuadros del icono de los objetos al aparecer (Inventario_PreparaIconos) */
extern unsigned char g_icono0_queda[40]; /* cuadros del icono de los objetos mientras esta */
extern unsigned char g_icono0_sale[72]; /* cuadros del icono de los objetos al irse */
extern unsigned char g_icono1_entra[72]; /* cuadros del icono del equipo al aparecer */
extern unsigned char g_icono1_queda[40]; /* cuadros del icono del equipo mientras esta */
extern unsigned char g_icono1_sale[66]; /* cuadros del icono del equipo al irse */
extern unsigned char g_icono2_entra[102]; /* cuadros del icono de los hechizos al aparecer */
extern unsigned char g_icono2_queda[90]; /* cuadros del icono de los hechizos mientras esta */
extern unsigned char g_icono2_sale[102]; /* cuadros del icono de los hechizos al irse */

/* Ficha de un cuadro de sprite (8 bytes; docs/SPRITES.md). */
typedef struct {
    unsigned long pos;   /* posicion del cuadro dentro de los pixeles */
    unsigned char ancho;
    unsigned char alto;
    signed char x;
    signed char y;
} FichaCuadro;

/* Fichas y pixeles de los tres iconos del inventario (Inventario_CargaIconos): objetos,
 * equipo y hechizos; y las mismas direcciones en dos tablas (Inventario_ReparteIconos).
 *  */
extern FichaCuadro *g_icono_objetos_fichas; /* fichas del icono de los objetos */
extern FichaCuadro *g_icono_equipo_fichas; /* fichas del icono de las armas y armaduras */
extern FichaCuadro *g_icono_hechizos_fichas; /* fichas del icono de los hechizos */
extern unsigned char *g_icono_objetos_pixeles; /* pixeles del icono de los objetos */
extern unsigned char *g_icono_equipo_pixeles; /* pixeles del icono de las armas y armaduras */
extern unsigned char *g_icono_hechizos_pixeles; /* pixeles del icono de los hechizos */
extern FichaCuadro *g_iconos_fichas[3]; /* fichas de cada icono */
extern unsigned char *g_iconos_pixeles[3]; /* pixeles de cada icono */

extern unsigned char g_cuerpo_tipo; /* tipo del personaje cuyo cuerpo lleva Kain */

extern char g_partida_nombre1[32]; /* nombre del archivo de la partida en la ranura 1 */
extern char g_partida_nombre2[32]; /* nombre del archivo de la partida en la ranura 2 */
extern unsigned char g_ranura; /* ranura de la tarjeta, 1 o 2 */
extern unsigned char *g_partida; /* el bloque de 8 KB de la partida guardada */

/* Cabecera de una partida en la tarjeta de memoria (0x100 bytes). */
typedef struct {
    char magia[2];             /* +0x00: "SC" */
    unsigned char icono;       /* +0x02: 0x11, un solo dibujo */
    unsigned char bloques;     /* +0x03: bloques de 0x2000 bytes que ocupa */
    unsigned short titulo[32]; /* +0x04: en Shift-JIS, con los dos bytes al reves */
    unsigned char libre[28];   /* +0x44 */
    unsigned short paleta[16]; /* +0x60: colores del icono */
    unsigned long dibujo[32];  /* +0x80: 16 x 16 puntos de 4 bits */
} CabeceraTarjeta;

extern CabeceraTarjeta g_tarjeta_cabecera; /* cabecera de las partidas en la tarjeta, con el titulo y el icono
                                            * (Partida_Copia) */
extern unsigned char g_partida_solo_cabecera; /* si no es 0, Partida_Lee solo lee la cabecera, para la lista de
                                               * archivos */

/* Punto de la ruta de un personaje, en casillas (Objeto_Avanza). Con MODO_ZONA
 * y MODO_ELZEVIR, los dos primeros son las esquinas de su zona y el cuarto el
 * sitio al que vuelve; con MODO_VA_Y_VIENE, el tercero y el cuarto cuentan los
 * golpes que da en cada uno de los dos primeros: x, cuantos; y, los que faltan. */
typedef struct {
    unsigned char x;
    unsigned char y;
    unsigned char pad2[2];
} PuntoRuta;

/* Un personaje o un objeto de la seccion: enemigos, gente, fuentes, trampas... Los
 * unkXX son los campos que aun no se sabe que son. */
typedef struct {
    PuntoRuta ruta[4];         /* +0x00: por donde anda, segun modo */
    long px;                   /* +0x10: x en pixeles << 16 (Objeto_CentraEnCasilla) */
    long py;                   /* +0x14: y en pixeles << 16 */
    unsigned long banderas;    /* +0x18: como es y lo que le pasa, en bits (BANDERA_) */
    unsigned short bit;        /* +0x1C: el suyo en g_objetos_quitados; 0 o 0xFFFF, ninguno */
    short espera_cuenta;       /* +0x1E: vueltas que faltan para el paso siguiente */
    short espera;              /* +0x20: vueltas entre dos pasos de la animacion */
    short cuadro;              /* +0x22: cuadro del sprite (Objeto_TocaCuadroKain) */
    short vida;                /* +0x24: a 0 muere (Objeto_QuitaVida) */
    unsigned short aparece_ritmo;      /* +0x26: se suma a traslado_brillo (Objeto_DibujaAparece) */
    short unk28;               /* +0x28: de la tabla g_proyectiles_datos (Malek_PoneProyectil) */
    short disparo_acel_x;               /* +0x2A */
    short disparo_acel_y;               /* +0x2C */
    short disparo_velocidad;               /* +0x2E */
    short disparo_duracion;               /* +0x30 */
    unsigned char pad32[0x2];
    short velocidad_guardada;               /* +0x34: guarda velocidad_caza mientras le cae una columna
                                             * (Hechizo_MueveRayos) */
    short velocidad;           /* +0x36: la de ahora */
    short velocidad_paseo;     /* +0x38: la que lleva sin nadie a quien seguir */
    short velocidad_caza;      /* +0x3A: la que lleva al seguir a alguien */
    short destino_x;           /* +0x3C: punto al que va, en pixeles (Objeto_DaPaso) */
    short destino_y;           /* +0x3E */
    short reposa;               /* +0x40: valor inicial de reposa_cuenta (Objeto_EmpiezaAtaque) */
    short reposa_cuenta;               /* +0x42 */
    short mecha;               /* +0x44 */
    short unk46;               /* +0x46 */
    short insiste;               /* +0x48: valor inicial de insiste_cuenta */
    short insiste_cuenta;               /* +0x4A */
    unsigned short aparece_dura;      /* +0x4C: valor inicial de traslado_cuenta (Objeto_Reaparece) */
    short desvanece_dura;               /* +0x4E (Objeto_DibujaDesvanece) */
    short lento;               /* +0x50: vueltas que le quedan de ir lento (Objeto_AvanzaTodos) */
    short tipo;                /* +0x52: que personaje u objeto es, el numero de su CHARnnnn.SHA (PERSONAJE_); de 0x6B
                                * a 0x70, otro efecto en Sonido_TocaTorch */
    short prepara;               /* +0x54: valor inicial de prepara_cuenta (Objeto_EmpiezaAtaque) */
    short prepara_cuenta;               /* +0x56: cuenta */
    short traslado_cuenta;               /* +0x58 */
    unsigned short desvanece_ritmo;      /* +0x5A: se resta a traslado_brillo (Objeto_DibujaDesvanece) */
    short empuje;              /* +0x5C: pasos que le quedan del empujon */
    short senal;               /* +0x5E: -1 al crear (Objeto_CreaDePlantilla) */
    unsigned short traslado_brillo;      /* +0x60 */
    unsigned short voz_fin;    /* +0x62: la que dice al desaparecer; 0 y 0xFFFF, ninguna; 10000, el video VIDEO_ACT13 */
    unsigned char se_mueve;       /* +0x64: 1 en Kain_EmpiezaSacrificio */
    unsigned char pad65[0x1];
    unsigned char dir_anim;    /* +0x66: direccion con la que se elige la animacion (DIR_; Objeto_Anima); al caer,
                                * DIR_ABAJO */
    unsigned char anim;        /* +0x67: su animacion (ANIM_) */
    signed char fuerza;        /* +0x68: dano de su primer ataque (Kain_RecibeGolpe) */
    signed char fuerza2;       /* +0x69: dano del segundo (Efecto_LanzaObjeto) */
    unsigned char ataque_dato;       /* +0x6A: (Objeto_PuedeCrear) */
    unsigned char ataque2_dato;       /* +0x6B */
    unsigned char ataque_banderas; /* +0x6C: lo que hace ademas el primer ataque, en bits (PEGA_; Kain_RecibeGolpe) */
    unsigned char pad6D;
    unsigned char alcance;     /* +0x6E: casillas a las que llega el primer ataque (Objeto_EligeAtaque) */
    unsigned char alcance2;    /* +0x6F: y el segundo */
    unsigned char ataque;      /* +0x70: clase del primer ataque (ATAQUE_) */
    unsigned char ataque2;     /* +0x71: y del segundo */
    unsigned char tesoro;      /* +0x72: el objeto que deja al desaparecer; 0, ninguno */
    unsigned char modo;        /* +0x73: como se mueve (MODO_) */
    unsigned char sangre;       /* +0x74: la que tiene (SANGRE_) */
    unsigned char realce;       /* +0x75 */
    unsigned char clase;       /* +0x76: que clase de personaje es (CLASE_) */
    unsigned char punto;       /* +0x77: zona de su ruta a la que va, 0 a 3 (4 bytes cada una, desde +0x00) */
    unsigned char dir;         /* +0x78: hacia donde mira (DIR_) */
    unsigned char efecto;       /* +0x79: lo que le pasa a su cuerpo (CUERPO_) */
    unsigned char parpadeo;       /* +0x7A */
    unsigned char quitado;       /* +0x7B: que queda de el al desaparecer (QUITADO_) */
    unsigned char dir_golpe;       /* +0x7C: hacia donde va el golpe que recibe (DIR_) */
    unsigned char desvanece;       /* +0x7D */
    unsigned char paso;        /* +0x7E: paso de la animacion */
    unsigned char ataque2_prob;       /* +0x7F: probabilidad (Objeto_EligeGolpe) */
    unsigned char ha_saltado;       /* +0x80: 1 en Objeto_SaltaAlAzar */
    unsigned char dir_empuje;  /* +0x81: hacia donde lo empujan (Malek_AtiendeGolpe) */
    unsigned char cuadro_golpeado;       /* +0x82 */
    unsigned char numero;      /* +0x83: su numero + 1, que deja en su casilla de g_ocupacion */
    unsigned char preparado;       /* +0x84: 1 cuando empieza la cuenta +0x56 (Objeto_EmpiezaAtaque) */
    unsigned char disparo_persigue;       /* +0x85 */
    unsigned char levanta;       /* +0x86: 1 en Elzevir_LevantaMuerto */
    unsigned char plantilla;   /* +0x87: su entrada de g_mapa.plantillas y de g_personajes_sprite; paleta 0xF0 +
                                * plantilla */
    unsigned char pad88[0x2];
    unsigned char disparo_banderas;       /* +0x8A: pasa a unkC del proyectil de Kain (Kain_EntraEnObjeto) */
    unsigned char unk8B;       /* +0x8B */
    unsigned char disparo_busca;       /* +0x8C */
    unsigned char rumbos;       /* +0x8D: direcciones que puede usar (Objeto_DaPaso) */
    unsigned char modo_guardado;       /* +0x8E: al que vuelve al pasarse la paralisis (Hechizo_ParalizaObjeto) */
    signed char sistema;         /* +0x8F: -1 en Particula_QuitaTodas */
    unsigned char plantilla_crea;       /* +0x90: 4 en Mortanius_LlamaMas */
    unsigned char pad91[0x1];
    unsigned char estado;      /* +0x92: lo que hace (OBJETO_; Objeto_Avanza) */
    unsigned char creados;     /* +0x93: los que ha creado y siguen (Objeto_CreaCopia) */
    unsigned char creador;     /* +0x94: numero del que lo creo; 0, ninguno */
    unsigned char fase;        /* +0x95: por donde va su salto de un sitio a otro (FASE_) */
    unsigned char x;           /* +0x96: casilla x (32 pixeles) */
    unsigned char y;           /* +0x97: casilla y */
    unsigned char vision;      /* +0x98: casillas a las que ve a Kain; 0, sigue siempre su ruta */
    unsigned char con_destino; /* +0x99: 1 si sigue a alguien */
    unsigned char aturdido;       /* +0x9A */
    unsigned char golpe_minimo;       /* +0x9B: golpe de la serie de Kain desde el que le afecta (Kain_GolpeaObjeto) */
    unsigned short voz;        /* +0x9C: la que dice si es el mas cercano a Kain (Kain_OyeCercano); 0xFFFF, ninguna */
    unsigned char bando;       /* +0x9E: se puede seguir (Objeto_PersigueSenalado) */
    unsigned char cuadro_nuevo;       /* +0x9F: 1 en Objeto_EmpiezaAtaque */
    unsigned char ataque2_banderas; /* +0xA0: y el segundo */
    unsigned char padA1[3];
} Objeto; /* 0xA4 bytes */

/* Kain, el jugador (0xB8 bytes; g_kain apunta a g_kain_datos). Los padXX no los usa
 * nadie. */
typedef struct {
    short vida;                  /* +0x00: a 0 muere (Kain_CompruebaVida) */
    short vida_max;              /* +0x02: tope de la vida, hasta 400 */
    short defensa;               /* +0x04: se resta al dano que recibe (Kain_RecibeGolpe) */
    short energia;               /* +0x06: la que gastan los hechizos y las formas (Hechizo_Usa, Kain_GastaEnergia) */
    short energia_max;           /* +0x08: tope de la energia, hasta 400 */
    short dano;                  /* +0x0A: fuerza de sus golpes; 15 al empezar (Kain_PoneValoresIniciales) */
    long velocidad;              /* +0x0C: la de ahora: 0x21C; 0x438 o 0x1A4 en algunas formas (Kain_CambiaForma) */
    long px;                     /* +0x10: x en pixeles << 16 (casilla << 21; Kain_PoneEnPunto) */
    long py;                     /* +0x14: y en pixeles << 16 */
    unsigned char x;             /* +0x18: casilla x (32 pixeles) */
    unsigned char y;             /* +0x19: casilla y */
    short pantalla_x;            /* +0x1A: posicion en la pantalla (Particula_LlevaAKain) */
    short pantalla_y;            /* +0x1C */
    short paso;                  /* +0x1E: paso de la animacion */
    short cuadro;                /* +0x20: cuadro del sprite (Kain_SueltaParticulas) */
    unsigned char pad22[6];
    long dir;                    /* +0x28: hacia donde mira (DIR_; fila de g_paso_x y g_paso_y) */
    long anim;                   /* +0x2C: direccion con la que se elige la animacion (DIR_; fila de g_hachas_cuadros,
                                  * Kain_AnimaHachas) */
    long dirMando;               /* +0x30: ultima direccion pedida (DIR_; Kain_Mueve) */
    long repite;                 /* +0x34: pasos seguidos con la misma direccion, hasta 41 (Kain_Mueve) */
    POLY_GT4 prim;               /* +0x38: su poligono (tpage en +0x52; Kain_DibujaParpadeo) */
    unsigned char *pixeles;      /* +0x6C: pixeles de los cuadros (Particula_PreparaDeSprite) */
    FichaCuadro *fichas;         /* +0x70: fichas de los cuadros */
    Objeto *agarrado;            /* +0x74: el que agarra (Kain_Agarra) */
    unsigned char estado;        /* +0x78: lo que hace (KAIN_) */
    signed char dano_extra;      /* +0x79: se suma a dano: 1 de noche */
    unsigned char golpe;         /* +0x7A: golpe de la serie (columna de g_formas_dano) */
    unsigned char tipo_hechizo;  /* +0x7B: que hace el elegido (CONJURO_) */
    unsigned char forma;         /* +0x7C: su arma o en que esta convertido (FORMA_) */
    unsigned char accion;        /* +0x7D: su animacion, columna de g_kain_pasos (ACCION_) */
    unsigned char pad7E;
    unsigned char casilla_hecha; /* +0x7F: 1 mientras sigue en una casilla que ya actuo (Casilla_Activa) */
    unsigned char proyectiles;   /* +0x80: los suyos que siguen en marcha (Efecto_LanzaKain) */
    unsigned char dir_empuje;    /* +0x81: hacia donde lo empujan (DIR_) */
    unsigned char tropiezos;     /* +0x82: pasos seguidos contra algo que no lo deja pasar; con 11, empuja
                                  * (Kain_DaPaso) */
    unsigned char pad83[2];
    unsigned char casilla;       /* +0x85: tipo del suelo que pisa (CASILLA_; Kain_PisaSuelo) */
    unsigned char armadura;      /* +0x86: la que lleva (ARMADURA_) */
    unsigned char espera_normal; /* +0x87: valor normal de espera */
    short espera;                /* +0x88: vueltas entre dos pasos de la animacion */
    short lento;                 /* +0x8A: vueltas que le quedan de ir lento */
    short espera_cuenta;         /* +0x8C: vueltas que faltan para el paso siguiente */
    unsigned char pad8E;
    unsigned char salto;         /* +0x8F: casillas que salta, 3 o 4; 0 si no salta (Kain_PreparaSalto) */
    unsigned char entra_casilla; /* +0x90: 1 si acaba de entrar en la casilla: le toca sufrir su suelo
                                  * (Kain_SufreSuelo) */
    unsigned char casilla_antes; /* +0x91: el tipo del suelo del que viene (Kain_PruebaCasilla) */
    unsigned char dano_suelo;    /* +0x92: vida que le quita el suelo que pisa (Kain_SufreSuelo) */
    unsigned char cuerpo_lanza;  /* +0x93: 1 si el cuerpo que posee lanza algo al atacar (Kain_EntraEnObjeto) */
    short empuje;                /* +0x94: pasos que le quedan del empujon */
    unsigned char tipo_efecto;   /* +0x96: el proyectil que lanza (PROYECTIL_): el de su hechizo (Hechizo_Elige) o, de
                                  * 12 a 37, el del cuerpo que posee (Efecto_LanzaPoseido) */
    unsigned char resbala;       /* +0x97: 1 en CASILLA_RESBALA (Kain_PisaSuelo); no lo lee nadie */
    short teleport;              /* +0x98: el viaje de una casilla con destello (TELEPORT_; Casilla_Activa) */
    short ya_lanzo;              /* +0x9A: 1 si el cuerpo que posee ya lanzo lo suyo en este ataque */
    long velocidad_normal;       /* +0x9C: valor normal de velocidad */
    short muertes;               /* +0xA0: "SLAYINGS" en los resultados (Creditos_RellenaDatos) */
    short mutilaciones;          /* +0xA2: "MUTILATIONS" */
    short secretos;              /* +0xA4: "SECRETS", de 100 */
    unsigned char padA6[2];
    long cuartos_jugados;        /* +0xA8: cuartos de hora del reloj del juego que lleva (Juego_Ejecuta); no lo lee
                                  * nadie */
    long suelo_x;                /* +0xAC: lo que le empuja el suelo en x (Kain_PisaSuelo) */
    long suelo_y;                /* +0xB0: y en y */
    unsigned char nivel;         /* +0xB4: el que piden algunas zonas para moverlas (Zona_Busca) */
    unsigned char regeneracion;  /* +0xB5: Kain_GastaEnergia le devuelve regeneracion + 1 de energia */
    unsigned char resiste_lluvia; /* +0xB6: 1 al beber de la fuente de la seccion 7 (Particula_AtiendeObjeto): no lo
                                   * hiere la lluvia */
    unsigned char resiste_nieve; /* +0xB7: 1 con el de la seccion 6: ni la nieve */
} Kain;
extern Kain *g_kain; /* puntero a Kain, el jugador */

/* Entrada de la tabla g_efectos (0x5C bytes): lo que lanzan Kain y los personajes. Los
 * jefes ponen ahi tambien sus filas y sus corros, y PUTRESCE su mancha, que usan
 * algunos campos para otra cosa: ANGULO, BRILLO y CUENTA. */
typedef struct {
    POLY_FT4 prim;               /* +0x00: su poligono (Efecto_PreparaTodos) */
    unsigned char *pixeles;      /* +0x28: pixeles de su sprite (Efecto_Dibuja) */
    FichaCuadro *fichas;         /* +0x2C: fichas de los cuadros de su sprite */
    short cuadro;                /* +0x30: cuadro del sprite; -1, ninguno */
    unsigned char paso;          /* +0x32: paso de la animacion (Efecto_Anima) */
    unsigned char estado;        /* +0x33: lo que hace (EFECTO_; en los de Nupraptor, FILA_ y CORRO_NUPRAPTOR_; en
                                  * los de DeJoule, CORRO_DEJOULE_) */
    long px;                     /* +0x34: x en pixeles << 16 (casilla << 21) */
    long py;                     /* +0x38: y en pixeles << 16 */
    short velocidad;             /* +0x3C: tope de vel_x y vel_y (Efecto_BuscaObjetivo) */
    short acel_x;                /* +0x3E: lo que cambia vel_x en cada paso para ir a su objetivo */
    short acel_y;                /* +0x40: y vel_y */
    short duracion;              /* +0x42: pasos que le quedan (Efecto_Avanza) */
    short vel_x;                 /* +0x44: paso en x, en 1/256 de pixel (Efecto_Avanza) */
    short vel_y;                 /* +0x46: y en y */
    unsigned char dir;           /* +0x48: direccion de avance (DIR_; Efecto_GolpeaAlSalir) */
    unsigned char dir_anim;      /* +0x49: direccion con la que se elige el dibujo (DIR_) */
    unsigned char avisado;       /* +0x4A: 1 si esa fila ya ha pedido la siguiente (Nupraptor_MueveFila) */
    unsigned char persigue;      /* +0x4B: si no es 0, busca un objetivo (Efecto_BuscaObjetivo) */
    short lento;                 /* +0x4C: vueltas que le quedan de ir lento */
    short espera_cuenta;         /* +0x4E: vueltas que faltan para el paso siguiente */
    short espera;                /* +0x50: vueltas entre dos pasos de la animacion */
    short fuerza;                /* +0x52: vida que quita (Kain_RecibeEfecto) */
    unsigned char espera_normal; /* +0x54: valor normal de espera */
    unsigned char tipo;          /* +0x55: que proyectil es (PROYECTIL_) */
    unsigned char tipo_lanzador; /* +0x56: el tipo del objeto que lo lanza (PERSONAJE_; Efecto_LanzaObjeto) */
    unsigned char lanzador;      /* +0x57: numero del objeto que lo lanza, o uno de los NUMERO_ */
    unsigned char objetivo;      /* +0x58: numero del objeto al que va, o NUMERO_KAIN; 0, ninguno */
    unsigned char busca;         /* +0x59: lado del cuadrado de casillas en el que busca objetivo */
    unsigned char banderas;      /* +0x5A: lo que hace ademas de herir, en bits (PEGA_) */
    unsigned char pad5B;
} Efecto;

extern Efecto g_proyectil_sprite_datos; /* a lo que apunta g_proyectil_sprite */
extern Efecto *g_proyectil_sprite; /* adonde van los pixeles y las fichas del sprite de los proyectiles de Kain */

#define ANGULO(e) ((e)->velocidad) /* en grados: donde esta en su corro */
#define BRILLO(e) ((e)->fuerza)    /* < 0, apareciendo; 0, entero; > 0, lo que le queda para irse */
#define CUENTA(e) ((e)->persigue)  /* espera de una fila; en los corros, su dibujo anterior */

/* Particula de un sistema (20 bytes; Particula_MueveSangre). */
typedef struct {
    short vx;  /* +0x00 */
    short vy;  /* +0x02 */
    short vz;  /* +0x04: altura; resta 0x15F por paso */
    short pad6;
    long x;    /* +0x08: << 8 */
    long y;    /* +0x0C */
    long z;    /* +0x10: altura << 8 */
} Particula;

/* Sistema de particulas (src/Particula_Sangre.c). Tiene dos grupos en part: las ini
 * primeras, que salen de los pixeles del sprite, y las max siguientes, que
 * pone Particula_PreparaSangre. */
typedef struct {
    unsigned char tipo;  /* +0x00: lo que le pasa al cuerpo (CUERPO_); en Kain, CUERPO_REVIENTA o CUERPO_ENTERO */
    unsigned char num;   /* +0x01: su numero (Objeto_RecibeAtaque) */
    short max;           /* +0x02: particulas del segundo grupo */
    short pasos;         /* +0x04: los que le quedan (Particula_Avanza) */
    short ini;           /* +0x06: particulas del primer grupo */
    short cuenta;        /* +0x08: pasos dados */
    short tope;          /* +0x0A: con cuenta en este numero se acaba (Particula_LlevaAKain) */
    short ritmo;         /* +0x0C: particulas por paso (CUERPO_SANGRA y CUERPO_SANGRA_A_KAIN) */
    short dibujadas;     /* +0x0E: particulas que siguen a la vista; con 0 tambien se acaba */
    Particula part[768]; /* +0x10 */
    long color[768];     /* +0x3C10: color de las ini primeras */
    long color2[512];    /* +0x4810: color de las max siguientes */
} SistemaParticulas; /* 0x5010 bytes */
extern SistemaParticulas g_sistemas[4]; /* los cuatro sistemas de particulas de los cuerpos que se deshacen */
extern short g_sistema_kain; /* sistema de particulas de Kain, -1 ninguno */

/* Trozos en que se rompe un personaje con CUERPO_TROZOS (src/Particula_Sangre.c). */
typedef struct {
    POLY_FT4 prim;
    Particula part[6];
    short giro[6];   /* +0xA0: grados que gira en cada paso */
    short angulo[6]; /* +0xAC: en grados */
} Trozos; /* 0xB8 bytes */
extern Trozos g_trozos[4]; /* los seis trozos en los que se parte un cuerpo, para cada sistema de particulas */
extern Efecto g_efectos[]; /* proyectiles y efectos en marcha */

extern unsigned char g_kain_sujeto; /* si no es 0, Kain no puede dar pasos, porque un personaje lo tiene sujeto o
                                     * acaba de chocar */
extern unsigned char g_beguile_hay; /* 1 si Kain tiene BEGUILE, que ocupa el sitio del disfraz */

extern signed char g_enerbank_y; /* sitio de la luz de ENERBANK sobre Kain, en y */
extern signed char g_enerbank_x; /* sitio de la luz de ENERBANK sobre Kain, en x, de 0 a 18 */
extern signed char g_enerbank_paso; /* hacia donde se mueve la luz de ENERBANK, 2 o -2 */
extern unsigned char g_enerbank_espera; /* cuadros que faltan para que se mueva la luz de ENERBANK */
extern short g_enerbank; /* lo que le queda a ENERBANK, los hechizos no gastan energia */
extern short g_energia_max_mostrada; /* energia maxima que ya tiene en cuenta el marcador */
extern unsigned char g_barra_energia_max; /* tramos que debe tener la barra de energia */
extern unsigned char g_mando_bloqueado; /* si no es 0, los botones no mueven a Kain */

/* Lo que se dibuja sobre Kain cuando usa un hechizo que actua sobre el (0x44 bytes;
 * Hechizo_EmpiezaPropio y Hechizo_AnimaPropio). */
typedef struct {
    POLY_FT4 prim;                   /* +0x00: su poligono (Hechizo_AnimaPropio) */
    unsigned char *pixeles;          /* +0x28: pixeles de su sprite */
    FichaCuadro *fichas;             /* +0x2C: fichas de los cuadros */
    signed char cuadro;              /* +0x30: cuadro del sprite; -1, ninguno */
    unsigned char paso;              /* +0x31: paso de la animacion (Hechizo_AnimaPropio) */
    unsigned char estado;            /* +0x32: si esta en marcha (MARCHA_) */
    unsigned char tipo;              /* +0x33: el del hechizo (PROPIO_; fila de g_propio_cuadros, Hechizo_Elige) */
    long px;                         /* +0x34: copia de la x de Kain (Hechizo_EmpiezaPropio) */
    long py;                         /* +0x38 */
    short lento;                     /* +0x3C: vueltas que le quedan de ir lento */
    short espera_cuenta;             /* +0x3E: vueltas que faltan para el paso siguiente */
    short espera;                    /* +0x40: vueltas entre dos pasos; al empezar, la de Kain */
    unsigned char espera_normal;     /* +0x42: valor normal de espera */
    unsigned char pad43;
} EfectoKain;
extern EfectoKain g_efecto_kain_datos; /* a lo que apunta g_efecto_kain */
extern EfectoKain *g_efecto_kain; /* la animacion del hechizo que actua sobre Kain */
extern unsigned char *g_propio_pixeles; /* memoria para los pixeles del sprite del hechizo que va con Kain */
extern FichaCuadro *g_propio_fichas; /* memoria para las fichas del sprite del hechizo que va con Kain */
extern short g_energia_mostrada; /* energia que ya tiene en cuenta el marcador */

/* Datos de una imagen que sube Inventario_SubeImagen (solo se conocen estos campos). */
typedef struct {
    ColorRGB paleta[256];
    long pos;              /* +0x300: posicion de los pixeles */
    unsigned char ancho;   /* +0x304 */
    unsigned char alto;    /* +0x305 */
} Imagen;

extern short g_vida_max_mostrada; /* vida maxima que ya tiene en cuenta el marcador */
extern unsigned char g_barra_vida_max; /* altura que debe tener el tope de la barra de vida */

extern unsigned char g_nupraptor_fase; /* cuantas filas o corros ha lanzado Nupraptor, y con 4 o mas ya son corros */

extern unsigned char g_moebius_quedan; /* personajes que quedan en la lucha contra Moebius */
extern unsigned char g_letras_ancho[184]; /* anchos de las letras de ! a Z, dos juegos de 58 y uno de 68, que llega a
                                           * la ~ (Creditos_MideTexto) */
extern Imagen *g_rapida_fichas; /* fichas, con su paleta, de los dibujos de las listas rapidas (STATOBJS.SDP y
                                 * ST_ITEMS.SDP) */
extern unsigned char *g_rapida_pixeles; /* pixeles de los dibujos de las listas rapidas (STATOBJS.SDP y ST_ITEMS.SDP) */

/* Entrada de la tabla g_mapa.recogidas (12 bytes; Recogida_QuitaHechas). */
typedef struct {
    unsigned short bit;   /* +0x00: numero de bit en g_recogidas_hechas */
    unsigned char estado; /* +0x02: lo que da (RECOGIDA_) */
    unsigned char x;      /* +0x03: casilla */
    unsigned char y;      /* +0x04 */
    unsigned char salto;  /* +0x05: 0 si aun no ha salido; paso de su salto (5 bits) y hacia donde salta (3 bits,
                           * el mismo numero que lado; Recogida_DibujaObjeto) */
    short senal;          /* +0x06: la que se pone al recogerlo; -1, ninguna */
    unsigned char lado;   /* +0x08: 1 a 3: sale de una zona hacia ese lado (Zona_Activa); 0, no salta */
    unsigned char oculta; /* +0x09: 1 mientras lo tiene un objeto (Objeto_Desaparece) */
    unsigned char padA[2];
} Recogida;

extern unsigned char g_cuerpo_espera; /* 1 mientras Kain mueve a otro y su cuerpo espera */
extern short g_repel; /* lo que le queda a REPEL, los golpes no le quitan vida y los proyectiles rebotan */
extern unsigned char g_videos_en_salir; /* 1 con el cursor en la salida del menu de videos (Opciones_DibujaSalir) */

/* Entrada de la tabla g_mapa.luces (0x14 bytes, 64 entradas; Luz_BuscaApagada). */
typedef struct {
    unsigned char x;      /* +0x00: casilla de su dibujo (Luz_Dibuja) */
    unsigned char y;      /* +0x01 */
    unsigned char luz_x;  /* +0x02: casilla que ilumina (Luz_Ilumina) */
    unsigned char luz_y;  /* +0x03 */
    signed char clase;    /* +0x04: su dibujo (entrada de g_mapa.luces_dibujos); menos que 0, fin de la lista */
    unsigned char alto;   /* +0x05: medidas de lo que ilumina, en casillas */
    unsigned char ancho;  /* +0x06 */
    unsigned char parpadeo; /* +0x07: cada cuanto ilumina (PARPADEO_; Luz_CuentaParpadeo) */
    unsigned char modo;   /* +0x08: como ilumina, en bits (ALUMBRA_; Luz_Ilumina) */
    unsigned char rojo;   /* +0x09: su color */
    unsigned char verde;  /* +0x0A */
    unsigned char azul;   /* +0x0B */
    short senal;          /* +0x0C: la que la enciende y la apaga; -1, ninguna (Luz_CambiaGrupo) */
    unsigned char estado; /* +0x0E: si esta encendida, en bits (LUZ_) */
    unsigned char cuenta; /* +0x0F: la del parpadeo; ilumina cuando es 0 */
    short espera;         /* +0x10: vueltas hasta encenderse sola: las que estan junto a una encendida (Luz_Enciende) */
    unsigned char de_noche; /* +0x12: si no es 0, de dia no se dibuja (Escena_ApuntaLuces) */
    unsigned char pad13;
} Luz;

/* Casilla especial del mapa (16 bytes; Casilla_Activa dice que hace cada tipo). */
typedef struct {
    unsigned short voz;   /* +0x00: en ESPECIAL_VOZ y ESPECIAL_IMAGEN, su voz (0xFFFE, ninguna); en las de viaje, el
                           * mapa (DestinoMapa) */
    unsigned short regla; /* +0x02: en ESPECIAL_REGLA, entrada de g_mapa.reglas; en ESPECIAL_VOZ y ESPECIAL_IMAGEN, va
                           * a g_imagen_vp */
    unsigned char seccion; /* +0x04: en las de viaje (DestinoMapa) */
    unsigned char fila;   /* +0x05: en ESPECIAL_REGLA, casilla del mapa que cambia */
    unsigned char col;    /* +0x06 */
    unsigned char tipo;   /* +0x07: lo que hace (ESPECIAL_) */
    unsigned short bit;   /* +0x08: en ESPECIAL_VOZ y ESPECIAL_IMAGEN, su bit en g_casillas_hechas */
    unsigned char sin_icono; /* +0x0A: tipos 3 y 7: si no es 0, no se ve en el suelo (Mapa_DibujaBajas) */
    unsigned char padB[2];
    unsigned char nivel;  /* +0x0D: tipo 3, si no es 0, para Plano_DescubreSecciones */
    unsigned char hecho;  /* +0x0E: 1 si Kain ya paso (Casilla_ApuntaHecha, Casilla_MarcaHechas) */
    unsigned char padF;
} CasillaEspecial;

/* Regla de una casilla ESPECIAL_REGLA (12 bytes; Regla_Aplica). */
typedef struct {
    short id;                /* +0x00 */
    unsigned short valor[2]; /* +0x02: dibujo de la casilla, sin REGLA_PUESTA y con ella */
    unsigned char estado;    /* +0x06: como esta, en bits (REGLA_) */
    unsigned char flags;     /* +0x07: cuando se aplica, en bits (ACTIVA_) */
    unsigned short bit;      /* +0x08: bit de g_reglas_puestas */
    unsigned char quita_tipo; /* +0x0A: los objetos de este tipo desaparecen (Objeto_QuitaTipo); 0xFF, ninguno */
    unsigned char padB;
} Regla;

extern unsigned char g_videos_todos; /* 1 para poder ver todos los videos */
extern long g_parpadeo; /* vueltas que Kain parpadea despues de levantarse, sin recibir golpes */
extern unsigned short g_pagina_efectos; /* pagina (0x340, 0) de 8 bits, la de los efectos */

extern long g_partida_sitio; /* por donde va la copia de los datos de la partida (Partida_Copia) */
extern POLY_FT4 g_poli_rayo; /* poligono de los rayos de LITENING (Hechizo_MueveRayos) */
extern POLY_FT4 g_poli_enerbank; /* poligono de la luz de ENERBANK que da vueltas sobre Kain */

extern unsigned char g_armadura_brillo; /* brillo que sube y baja en Kain con ARMADURA_ESPECTRAL, 0 si no la lleva
                                         * (Luz_PoneEnSprite) */
extern signed char g_teleport_cuenta; /* cuadros que quedan de TELEPORT, -1 si no se esta usando */
extern unsigned short g_pagina_objetos_suma; /* pagina (0x3C0, 0) de 8 bits que suma los colores, la de POWERUP.TIM */
extern unsigned short g_pagina_jefe_suma; /* pagina (0x380, 0) de 8 bits que suma los colores, la de NUPPIES.TIM y
                                           * MALEKS.TIM */
extern unsigned char g_luz_parpadeo_turno; /* alterna 0 y 1 en Luz_CuentaParpadeo */

extern Objeto *g_hueco; /* sitio libre que ha encontrado Objeto_BuscaHueco en g_objetos */
extern unsigned char g_hueco_numero; /* numero del sitio libre que ha encontrado Objeto_BuscaHueco, contando desde 1 */
extern unsigned short g_pagina_objetos; /* pagina (0x3C0, 0) de 8 bits, la de POWERUP.TIM */
extern unsigned short g_pagina_jefe; /* pagina (0x380, 0) de 8 bits, la de NUPPIES.TIM y MALEKS.TIM */

extern unsigned char g_aparece; /* brillo de Kain mientras aparece, de 0 a 128 (Kain_DibujaAparece) */

extern signed char g_hechizo; /* hechizo u objeto elegido (HECHIZO_) */
extern unsigned char g_hechizo_coste[]; /* energia que cuesta cada hechizo */
extern unsigned char g_hechizo_cargas[]; /* cargas que quedan de cada objeto que se usa */
extern long g_resultados[7]; /* los siete valores de la pantalla de resultados (RESULTADO_) */
extern unsigned char g_kain_marcas[]; /* marca de cada cuadro de Kain, 1 en los que llega el golpe (docs/SPRITES.md) */

/* Las plantillas de cada bando de una batalla (Batalla_Prepara) y cuantas son. */
extern unsigned char g_bando1[4]; /* plantillas del bando 1 */
extern long g_bando1_cuantas; /* cuantas plantillas tiene el bando 1 */
extern unsigned char g_bando0[8]; /* plantillas del bando 0 */
extern long g_bando0_cuantas; /* cuantas plantillas tiene el bando 0 */

/* Los demas poligonos y modos de dibujo que prepara Juego_PreparaPoligonos: */
extern POLY_FT4 g_poli_luz; /* poligono de los dibujos de las luces */
extern POLY_FT4 g_poli_carta; /* poligono de las recogidas que son una carta que gira */
extern POLY_FT4 g_poli_energia_max; /* poligono de la recogida que sube la energia maxima */
extern POLY_FT4 g_poli_vida_max; /* poligono de la recogida que sube la vida maxima */
extern POLY_FT4 g_poli_energia; /* poligono de la recogida que da energia */
extern POLY_FT4 g_poli_vida; /* poligono de la recogida que da vida */
extern POLY_F4 g_poli_carta_sombra; /* poligono de la sombra de las recogidas que son una carta que gira */
extern POLY_F4 g_poli_energia_max_fondo; /* poligono del plano que va debajo de la recogida que sube la energia
                                          * maxima */
extern POLY_F4 g_poli_vida_max_fondo; /* poligono del plano que va debajo de la recogida que sube la vida maxima */
extern POLY_FT4 g_poli_humo; /* poligono de las particulas de humo */
extern DR_MODE g_modo_efectos; /* modo de dibujo con la pagina de los efectos, que solo se prepara */
extern DR_MODE g_modo_tiempo; /* modo de dibujo que Particula_MueveTiempo pone delante de sus particulas */
extern unsigned short g_pagina_personajes; /* pagina (0x340, 0) de 4 bits sin sumar, la de Kain y los personajes */

/* Copia del sprite de Kain para su rastro (0x3C bytes; Kain_DibujaRastro). */
typedef struct {
    POLY_FT4 prim;  /* +0x00 */
    FichaCuadro *f; /* +0x28: ficha del cuadro */
    void *pix;      /* +0x2C: para Sprite_SubeCuadro */
    long px;        /* +0x30 */
    long py;        /* +0x34 */
    short giro;     /* +0x38: 1 si Kain miraba a la izquierda (Kain_DibujaRastro) */
    short pad3A;
} Rastro;
extern Rastro g_rastro[]; /* las copias de Kain que quedan detras al moverse deprisa (Kain_DibujaRastro) */

/* Sprite de los proyectiles de Kain (Kain_CambiaForma). */
typedef struct {
    unsigned char *pixeles;
    FichaCuadro *fichas;
} DestinoSHD;
extern DestinoSHD g_forma_sprite_datos; /* a lo que apunta g_forma_sprite, los pixeles y las fichas del sprite de la
                                         * forma */
extern DestinoSHD *g_forma_sprite; /* adonde van los pixeles y las fichas del sprite de la forma de Kain
                                    * (Sprite_LeeForma) */
extern unsigned char g_forma_pixeles_datos[0x8B60]; /* a lo que apunta g_forma_pixeles */
extern unsigned char *g_forma_pixeles; /* memoria para los pixeles del sprite de la forma */
extern FichaCuadro g_forma_fichas[]; /* memoria para las fichas del sprite de la forma */
extern FichaCuadro g_kain_fichas[]; /* fichas del sprite de Kain */
extern unsigned char *g_globmiss_pixeles; /* pixeles de GLOBMISS, los dibujos sueltos que siempre estan cargados */
extern FichaCuadro *g_globmiss_fichas; /* fichas de GLOBMISS, los dibujos sueltos que siempre estan cargados */

/* Copia de Kain (Kain_EntraEnObjeto la guarda; Kain_VuelveASuCuerpo la restaura). */
extern unsigned char g_cuerpo_mapa; /* mapa en el que espera el cuerpo de Kain */
extern unsigned char g_cuerpo_seccion; /* seccion en la que espera el cuerpo de Kain */
extern long g_cuerpo_px; /* donde espera el cuerpo de Kain, x en pixeles por 65536 */
extern long g_cuerpo_py; /* donde espera el cuerpo de Kain, y en pixeles por 65536 */
extern unsigned short g_cuerpo_vida; /* vida de Kain al dejar su cuerpo */
extern short g_cuerpo_velocidad; /* velocidad de Kain al dejar su cuerpo */
extern unsigned char g_cuerpo_forma; /* forma de Kain al dejar su cuerpo */
extern unsigned char g_cuerpo_espera_paso; /* el campo espera de Kain al dejar su cuerpo */
extern unsigned char g_cuerpo_lento; /* el campo lento de Kain al dejar su cuerpo */
extern unsigned char g_cuerpo_espera_cuenta; /* el campo espera_cuenta de Kain al dejar su cuerpo */
extern unsigned char g_cuerpo_tipo_efecto; /* lo que valia tipo_efecto de Kain antes de entrar en el cuerpo, para
                                            * volver a ponerlo */

extern unsigned char g_hechizo_propio[]; /* que hace cada hechizo, CONJURO_PROPIO los que actuan sobre Kain y
                                          * CONJURO_LANZA los que se lanzan */
extern short g_rayos_cuenta; /* vueltas que quedan de los rayos de LITENING */
extern unsigned char g_imagen_visible; /* la imagen que hay en pantalla por cerrar (IMAGEN_), si hay alguna */

extern long g_paginas_4bits[4]; /* pagina de textura (0x340, 0) de 4 bits con cada tipo de mezcla
                                 * (Juego_PreparaPoligonos) */
extern long g_paginas_8bits[4]; /* pagina de textura (0x340, 0) de 8 bits con cada tipo de mezcla
                                 * (Juego_PreparaPoligonos) */

/* Destino de un cambio de mapa (Kain_Viaja; solo se conocen estos campos). */
typedef struct {
    unsigned short mapa;   /* +0x00 */
    unsigned char pad2[2];
    unsigned char seccion; /* +0x04 */
    unsigned char x;       /* +0x05 */
    unsigned char y;       /* +0x06 */
} DestinoMapa;

extern signed char g_hora; /* hora del juego, en cuartos desde el mediodia */
extern unsigned char g_tramo_dia; /* el tramo del dia (TRAMO_, Reloj_PoneTramo) */
extern unsigned char g_luna; /* fase de la luna, de 0 a 7 (LUNA_LLENA) */
extern long g_dia_luna; /* cuenta los mediodias y da la fase de la luna. Empieza en LUNA_LLENA */

extern s32 g_vista_px; /* lo que se resta a una x del mapa para dibujar */
extern s32 g_vista_py; /* lo que se resta a una y del mapa para dibujar */

extern unsigned short g_paleta_trabajo[256]; /* paleta que se cambia en memoria y se vuelve a subir a la VRAM
                                              * (Paleta_SecaFuente) */
extern unsigned char g_hueco_fuente; /* hueco de texturas con la fuente de sangre, cuya paleta se seca */

/* Dibujo del hechizo BEGUILE (Hechizo_PreparaBeguile, Hechizo_DibujaBeguile). */
typedef struct {
    short cuadro;  /* +0x00: cuadro de la animacion, 0 a 76 (Hechizo_DibujaBeguile) */
    short pad2;
    POLY_GT4 prim; /* +0x04 */
    unsigned char *pixeles; /* +0x38: los de su sprite */
    FichaCuadro *fichas;    /* +0x3C: y sus fichas */
} Beguile;
extern Beguile g_beguile_sprite; /* a lo que apunta g_beguile_datos */
extern Beguile *g_beguile_datos; /* sprite, poligono y paso de la animacion de BEGUILE */
extern unsigned char g_beguile_pixeles_datos[0x1000]; /* a lo que apunta g_beguile_pixeles */
extern unsigned char *g_beguile_pixeles; /* memoria para los pixeles de la animacion de BEGUILE */
extern FichaCuadro g_beguile_fichas_datos[]; /* a lo que apunta g_beguile_fichas */
extern FichaCuadro *g_beguile_fichas; /* memoria para las fichas de la animacion de BEGUILE */

extern unsigned short g_hachas_cuadros[5][104]; /* cuadro de cada paso del giro de las hachas, por direccion */
extern long g_botones_antes; /* botones de la vuelta anterior */
extern long g_botones; /* botones pulsados */
/* Boton recien pulsado: esta en g_botones y no estaba en g_botones_antes. */
#define PULSADO(b) ((g_botones & (b)) && !(g_botones_antes & (b)))

/* Copias de trozos de la VRAM que guarda Marcador_GuardaPaletas. */
extern unsigned short g_paleta_vida[]; /* colores de la barra de vida, para tenirlos de verde y volver a ponerlos */
extern unsigned short g_paleta_salpicadura[]; /* colores de la salpicadura */
extern unsigned short g_paleta_sangre[]; /* colores de la sangre que gotea */

extern Imagen *g_videos_fichas; /* fichas, con su paleta, de las imagenes del menu de videos (VIDEOS.SDP) */
extern signed char g_opcion_video; /* video elegido en el menu de videos */
extern unsigned char *g_videos_pixeles; /* pixeles de las imagenes del menu de videos (VIDEOS.SDP) */
extern SPRT g_sprite_video; /* sprite de las imagenes del menu de videos */

extern signed char g_plano_zona; /* imagen del plano que se prepara, de 0 a 2 y da la vuelta (Plano_PreparaZona) */

extern unsigned char g_sangre_ancho; /* ancho del cuadro de la sangre que gotea */
extern unsigned char g_sangre_alto; /* alto del cuadro de la sangre que gotea */
extern unsigned char g_sangre_x; /* sitio de la sangre que gotea, en x */
extern unsigned char g_sangre_y; /* sitio de la sangre que gotea, en y */

extern unsigned char g_nupraptor_pide_fila; /* 1 si Nupraptor tiene que lanzar otra fila */
extern short g_vueltas; /* vueltas del juego, de 0 a 3600 */
extern short g_nupraptor_turno; /* vuelta en la que Nupraptor lanza el corro siguiente */
extern unsigned char g_nupraptor_muerto; /* 1 cuando Nupraptor ha caido */

extern long g_botones_elegidos[4]; /* los cuatro botones del menu de botones (BOTON_) */
extern long g_botones_dibujo[4]; /* dibujo del boton puesto a cada accion, fila de la imagen (Opciones_DibujaBotones) */
extern signed char g_opcion_boton; /* fila elegida en el menu de botones (BOTON_) */
extern signed char g_opcion_boton_dibujada; /* fila que se ve elegida en el menu de botones, -1 hay que dibujar otra
                                             * vez */

/* Partes del marcador que se animan (Marcador_AnimaPartes): los golpes seguidos, la
 * sangre que cae, su salpicadura y, desde PARTE_TRAMO, los ocho tramos de la barra de
 * energia, que comparten sprite y secuencia. */
enum { PARTE_GOLPES, PARTE_SANGRE, PARTE_SALPICADURA, PARTE_TRAMO };
extern unsigned char g_parte_anima[12]; /* 1 mientras se anima cada parte del marcador, los golpes, la sangre, la
                                         * salpicadura y los tramos */
extern unsigned char g_parte_paso[11]; /* paso de la animacion de cada parte */
extern unsigned char g_parte_fin[11]; /* ultimo paso de la animacion de cada parte */
extern unsigned char g_parte_dibujado[11]; /* paso de cada parte que ya esta subido a la VRAM */
extern unsigned char g_parte_lista_golpes[10]; /* orden de los cuadros de los golpes en el marcador (g_parte_orden) */
extern unsigned char g_parte_lista_sangre[34]; /* orden de los cuadros de la sangre del marcador */
extern unsigned char g_parte_lista_salpicadura[20]; /* orden de los cuadros de la salpicadura del marcador */
extern unsigned char g_parte_lista_tramos[8][13]; /* orden de los cuadros de cada tramo nuevo de la barra de energia */
extern SPRT *g_parte_sprite[4]; /* sprite de cada clase de parte del marcador */
extern unsigned char *g_parte_orden[4]; /* lista con el orden de los cuadros de cada clase de parte */
extern FichaCuadro *g_parte_fichas[4]; /* fichas de cada clase de parte, dentro de VORTOUT.ALL */
extern unsigned char *g_parte_pixeles[4]; /* pixeles de cada clase de parte, dentro de VORTOUT.ALL */
extern unsigned char g_golpes_vaiven; /* alterna 0 y 1 para que los golpes del marcador se animen una vuelta si y
                                       * otra no */

extern DR_MODE g_marcador_modos[3]; /* modos de dibujo de las tres primeras paginas del marcador */
extern unsigned short g_marcador_paginas[6]; /* paginas de textura del marcador (Marcador_CalculaPaginas) */

extern short g_veneno_tinte; /* cuanto verde lleva la barra de vida por el veneno, de 0 a 200 */
extern short g_barra_veneno; /* alto del veneno que se ve en la barra de vida, -1 para borrarlo */

/* Entrada de la tabla g_mapa.relojes (0x18 bytes, 100 entradas; Senal_AcabaRelojes):
 * temporizadores que cambian una casilla (Senal_AvanzaRelojes). */
typedef struct {
    short bit;            /* +0x00: numero de bit en g_senales; -1 libre */
    short fila;           /* +0x02: casilla que cambia */
    short col;            /* +0x04 */
    unsigned short valor[2]; /* +0x06: valor del mapa en cada estado */
    unsigned char marca[2];  /* +0x0A: valor de g_mapa.tipos en cada estado */
    short tiempo;         /* +0x0C: vueltas hasta el siguiente cambio */
    short espera_inicio;  /* +0x0E: las que espera al ponerse en marcha (Senal_Cambia) */
    short espera_en1;     /* +0x10: las que pasa en el estado 1 (Senal_AvanzaRelojes) */
    short espera_en0;     /* +0x12: y en el 0; sin ninguna de las tres, cambia al momento */
    unsigned char repite; /* +0x14: si es 0, solo cambia una vez */
    unsigned char activo; /* +0x15 */
    unsigned char estado; /* +0x16 */
    unsigned char cuenta; /* +0x17 */
} Reloj;

/* Entrada de la tabla g_murcielagos (0x14 bytes, 6 entradas; Kain_PreparaMurcielagos). */
typedef struct {
    long x;               /* +0x00: de g_murcielagos_sitio */
    long y;               /* +0x04 */
    long tam;             /* +0x08: tanto por ciento de su tamano (60 al empezar; Poligono_AgrandaGT4) */
    unsigned char dir;    /* +0x0C: hacia donde vuela (DIR_) */
    unsigned char rumbo;  /* +0x0D: la direccion de la que se desvia al azar */
    unsigned char cuadro; /* +0x0E: el que se dibuja */
    unsigned char aleteo; /* +0x0F: paso del aleteo, de 0 a 7 (g_murcielagos_aleteo) */
    short velocidad;      /* +0x10: al azar, de 3 a 5 */
    unsigned char pad12[2];
} Murcielago;
extern Murcielago g_murcielagos[6]; /* los seis murcielagos en los que se deshace Kain para volar */
extern signed char g_murcielagos_sitio[6][2]; /* sitio al que vuelve cada murcielago, x e y respecto a Kain */
extern unsigned char g_murcielagos_vuelven; /* 1 cuando los murcielagos ya se juntan en el sitio de Kain para
                                             * rehacerlo */

extern unsigned char g_fuente_secando; /* turnos que quedan de secar la fuente de sangre (Paleta_SecaPoco) */

extern Objeto *g_unspoken_objeto; /* Unspoken, el ultimo jefe */

/* La luz de cada casilla, en tres mapas de 81 por fila (Luz_RellenaCuadrado). */
extern unsigned char g_luz_azul[][81]; /* azul de la luz de cada casilla */
extern unsigned char g_luz_verde[][81]; /* verde de la luz de cada casilla */
extern unsigned char g_luz_roja[][81]; /* rojo de la luz de cada casilla */

/* Entrada de la tabla g_mapa.zonas (0x1C bytes, 255 entradas; Zona_AbreHechas). */
typedef struct {
    short x;              /* +0x00: donde se dibuja, en pixeles; 0, fin de la lista */
    short y;              /* +0x02: avanza de pixel en pixel si la empujan (Zona_Empuja) */
    short valor[3];       /* +0x04: su dibujo en cada estado */
    short aguante;        /* +0x0A: golpe que aguanta antes de abrirse (Zona_Golpea) */
    unsigned char nivel;  /* +0x0C: 0xFF = siempre; si no, Kain->nivel debe llegar (Zona_Busca) */
    unsigned char delante; /* +0x0D: si no es 0, se activa con Kain delante (Zona_BuscaDelante) */
    unsigned char paso;   /* +0x0E: 0 no esta; 1 normal; al salir volando, paso del vuelo (Zona_Dibuja) */
    unsigned char recogidas[3]; /* +0x0F: lo que suelta (entradas de g_mapa.recogidas; 0xFF, nada) */
    unsigned char estado; /* +0x12: como esta (ZONA_; Zona_AbreHechas) */
    unsigned char formas; /* +0x13: formas de Kain que la rompen, un bit cada una; con solo el de FORMA_HACHA sale
                           * volando */
    short bit;            /* +0x14: numero de bit en g_zonas_abiertas */
    unsigned char vuela;  /* +0x16: hacia que lado sale volando (VUELA_) */
    unsigned char fila;   /* +0x17: las casillas que ocupa en g_mapa.tipos */
    unsigned char col;    /* +0x18 */
    unsigned char alto;   /* +0x19 */
    unsigned char ancho;  /* +0x1A */
    unsigned char empuja; /* +0x1B: mientras la empujan, hacia donde (3 bits) y cuantos pasos lleva (5 bits) */
} Zona;

extern unsigned char g_rapidas[3][5]; /* las tres listas rapidas, de cinco sitios, hechizos, objetos y formas */
extern signed char g_rapidas_elegida[]; /* el sitio elegido de cada lista rapida */

extern unsigned char g_suelo_dibujado; /* 1 cuando Mapa_DibujaBajas ya ha dibujado el suelo de esta vuelta */
extern POLY_GT4 *g_poligono_libre; /* siguiente POLY_GT4 libre del bufer activo */

extern unsigned char g_rojo_late; /* brillo del color 0xFE, que late de 6 a 57 (Paleta_LateRojo) */

extern unsigned char g_dejoule_corros; /* corros de fuegos que ha lanzado DeJoule */
extern unsigned char g_dejoule_muerta; /* 1 cuando ha caido DeJoule, que esta en el centro del corro */
extern unsigned char g_dejoule_golpes; /* golpes que le faltan a DeJoule para caer, 2 al empezar */

extern unsigned char g_batalla_modo; /* que batalla es, de 0 a 2 (Batalla_Empieza) */

/* Sprite de los iconos del inventario y la CLUT de cada uno (Inventario_DibujaIcono). */
typedef struct {
    SPRT sprite;            /* +0x00 */
    unsigned short clut[3]; /* +0x14 */
} SpriteIconos;
extern SpriteIconos g_sprite_icono; /* sprite de los iconos que se animan, seguido de sus tres paletas */
extern SPRT g_sprites_iconos[3]; /* sprites de los tres iconos quietos */

/* Primitivas de los menus: las prepara Inventario_PreparaPrimitivas, salvo las
 * de pagina de textura, que son de Inventario_CalculaPaginas. */
extern unsigned short g_inv_paginas[10]; /* paginas de textura del inventario */
extern DR_MODE g_inv_modos[10]; /* modos de dibujo de las paginas de textura del inventario */
extern SPRT g_sprite_marco; /* sprite del marco de cada hueco de la lista rapida */
extern SPRT g_sprite_cifras; /* sprite de las cifras del inventario */
extern SPRT g_sprite_fondo_equipo; /* sprite del fondo de la lista de armas y armaduras */
extern SPRT g_sprite_fondo_lista; /* sprite del fondo de las listas de objetos y de hechizos */
extern SPRT g_sprite_pieza; /* sprite de las piezas del borde del inventario */
extern POLY_FT4 g_poli_objeto; /* poligono de los dibujos de lo que se puede llevar */
extern POLY_FT4 g_poli_ficha; /* poligono de la ficha que describe lo elegido */
extern ImagenTIM g_inv_fondo; /* imagen del fondo del inventario y su sitio en la VRAM */
extern ImagenTIM g_inv_piezas; /* imagen con las piezas sueltas del inventario y su sitio en la VRAM */
extern unsigned char g_inventario_fondos; /* en cuantos de los dos buferes se ha puesto ya el fondo del inventario */

/* Punteros a los buferes grandes (Juego_ReparteBuferes). */
extern unsigned char *g_inv_fondo_pixeles; /* memoria para los pixeles del fondo del inventario */
extern unsigned char *g_inv_piezas_pixeles; /* memoria para los pixeles de las piezas sueltas del inventario */
extern Imagen *g_inv_objetos_fichas; /* fichas, con su paleta, de los dibujos de lo que se puede llevar */
extern unsigned char *g_inv_objetos_pixeles; /* pixeles de los dibujos de lo que se puede llevar */
extern unsigned char *g_inv_kain_pixeles; /* memoria para la imagen de Kain en el inventario */
extern unsigned char *D_800A83A0; /* solo se prepara (Juego_ReparteBuferes) */

extern unsigned char g_marcador_reloj; /* 1 si hay que volver a dibujar el reloj del marcador */

extern unsigned char g_vida_max_lineas; /* lineas de la barra de vida maxima que hay que volver a dibujar */

extern long g_avance_x[9]; /* lo que se avanza en x en cada direccion, 256 en recto y 181 en diagonal, para
                            * multiplicar por la velocidad (Kain_DaPaso, Objeto_DaPaso) */
extern long g_avance_y[9]; /* lo que se avanza en y en cada direccion, 256 en recto y 181 en diagonal, para
                            * multiplicar por la velocidad */

extern SPRT g_sprite_flechas; /* sprite de las flechas que dicen que la lista sigue */

extern unsigned char g_final; /* el final que toca (FINAL_), VICTORY1 tras conseguir el objeto 59 y VICTORY2 con
                               * otros desde el 58. Llevan a VIDEO_ACT18 y a VIDEO_ACT17 */

extern unsigned short g_paletas_mezcla[8]; /* paletas con el bit de semitransparencia puesto
                                            * (Paleta_CopiaSemitransparentes). Nadie las lee */

extern unsigned short g_voces[16]; /* cola circular de 16 voces por decir */

extern short g_hate; /* lo que le queda al hechizo HATE, los enemigos se atacan entre ellos */

extern long g_paso_x[9]; /* paso en x de cada una de las 8 direcciones */
extern long g_paso_y[9]; /* paso en y de cada una de las 8 direcciones */

extern unsigned char g_moebius_voces; /* frases que se han dicho ya al acercarse a Moebius */
extern signed char g_moebius_etapa; /* etapa de la lucha contra Moebius, de -2 a 2 */

/* Elemento de la lista de cosas a dibujar g_escena (8 bytes; Escena_ArmaLista). */
typedef struct {
    short id;       /* +0x00: que es (ELEMENTO_) */
    short banderas; /* +0x02: que hay que dibujar, en bits (ESCENA_) */
    short x;        /* +0x04: en pixeles */
    short y;        /* +0x06: en pixeles, relativa a g_vista_py */
} ElementoEscena;
extern ElementoEscena *g_escena_libre; /* siguiente sitio libre de g_escena */
extern ElementoEscena g_escena[]; /* lo que se dibuja en esta vuelta, de atras adelante segun su y */

extern POLY_FT4 g_poli_texto; /* poligono del sprite TEXT.SDR (Sprite_CargaTexto, que no llama nadie) */

extern unsigned char g_forma_antes; /* forma de Kain antes de cambiar */

extern Objeto *g_mortanius_ayudantes[2]; /* los dos ayudantes de Mortanius */

extern unsigned char g_unspoken_sacude; /* 1 mientras la vista se acerca y se aleja por el golpe de Unspoken
                                         * (Unspoken_SacudeVista) */
extern unsigned char g_unspoken_sacude_cuenta; /* cuadros que faltan para el paso siguiente de Unspoken_SacudeVista */
extern unsigned char g_unspoken_sacude_paso; /* paso en el que va Unspoken_SacudeVista, 0 o 1 */
extern unsigned char g_unspoken_fase; /* 1 con Unspoken a la vista y 0 escondido */
extern unsigned char g_unspoken_visible; /* cuadros que faltan para que Unspoken se esconda */
extern unsigned char g_unspoken_escondido; /* cuadros que faltan para que Unspoken salga junto a Kain */
extern unsigned char g_unspoken_muerto; /* 1 cuando Unspoken ha caido */
extern short g_unspoken_escala; /* escala de la vista antes del golpe de Unspoken, para volver a ella */

extern char g_archivos[300]; /* nombres de los archivos de la tarjeta */
extern unsigned char g_archivos_estado[15]; /* de quien es cada archivo de la tarjeta (ARCHIVO_) */
extern unsigned char g_archivos_bloque[16]; /* primer bloque de cada archivo de la tarjeta */
extern unsigned char g_num_archivos; /* cuantos archivos hay en la tarjeta */

extern Objeto *g_mortanius_objeto; /* Mortanius */

/* Paleta de 8 colores (Plano_SubePaleta). */
typedef struct {
    unsigned short c[8];
} Paleta8;
extern Paleta8 g_plano_paleta; /* paleta del plano (Plano_SubePaleta) */

extern unsigned char g_personajes_pasos[][9]; /* de cada plantilla, los pasos que dura cada cuadro de sus nueve
                                               * animaciones */
extern unsigned char g_elzevir_ayudantes; /* ayudantes que le quedan a Elzevir, cuatro al empezar. El que arde se
                                           * descuenta hasta que saca otro */

extern s32 g_audio_empezando; /* 1 hasta que se llena la primera mitad y la voz 21 empieza a sonar */
extern s32 g_audio_alterna; /* alterna 0 y 1 cada vez que se llena una mitad. Nadie lo lee */
extern s32 g_audio_mitad; /* mitad del audio que toca llenar, 0 o 1, de 0x6800 bytes cada una */

extern unsigned char g_elzevir_cuenta; /* cuadros que faltan para apagar la senal 0x26D (Elzevir_AvanzaAyudante) */

extern unsigned char g_marcador_pinta; /* cuadros que faltan por redibujar el marcador, uno por bufer */
extern unsigned char g_sangre_verde; /* 1 si la sangre que gotea es verde, la que envenena */

extern unsigned char g_malek_numero; /* sitio de Malek en g_objetos */

extern short g_vida_mostrada; /* vida de Kain que ya tiene en cuenta el marcador */
extern unsigned char g_barra_vida_tope; /* hasta donde puede llegar la barra de vida */
extern unsigned char g_sangre_negra; /* 1 si la sangre que gotea es negra, la que hiere a Kain */

/* Bloque de sprite de una plantilla de objeto (0x23C bytes; Sprite_CargaPersonaje lo
 * llena y Objeto_Dibuja lo dibuja). */
typedef struct {
    POLY_GT4 prim;        /* +0x00: su poligono (Objeto_DibujaSaltoAzar) */
    unsigned char *pixeles; /* +0x34 */
    FichaCuadro *fichas;  /* +0x38: fichas de sus cuadros */
    unsigned char marcas[0x200]; /* +0x3C: por cuadro; no es 0 en los que hace su efecto (Objeto_Avanza) */
} SpriteObjeto;
extern SpriteObjeto g_personajes_sprite[]; /* sprite de cada plantilla de la seccion, sus fichas y sus pixeles */

/* Animaciones de los personajes: cada plantilla tiene 9 numeros, uno por animacion
 * (Objeto_CalculaCuadros). */
extern unsigned char g_tipos_animaciones[200][9]; /* de cada tipo de personaje, el numero de sus nueve animaciones en
                                                   * g_animaciones */
extern unsigned char g_animaciones[18][100]; /* de cada animacion de los personajes, cuantos cuadros tiene (filas 0 a
                                              * 8) y cuantos pasos dura cada uno (filas 9 a 17) */

extern unsigned char g_kain_pasos[10]; /* pasos que dura cada cuadro de las animaciones de Kain */
extern short g_kain_primero[5][10]; /* primer cuadro de cada direccion y animacion de Kain */

extern short g_proyectil_desde[38][5][2]; /* a cuantos pixeles de quien lo lanza sale cada proyectil, x e y, por
                                           * clase y direccion */
extern short g_proyectil22_desde[5][8][2]; /* a cuantos pixeles de quien lo lanza sale el proyectil 0x22, por
                                            * direccion de quien lo lanza y del proyectil */

extern unsigned char g_nupraptor_grupo; /* grupo de proyectiles que lanza ahora Nupraptor */

extern long g_ondas_cuadro; /* cuadro de las ondas del agua, de 0 a 3 (Kain_DibujaOndas) */
extern POLY_FT4 g_poli_ondas; /* poligono de las ondas del agua */

extern unsigned char g_vida_max_color; /* color que late en la recogida que sube la vida maxima */
extern unsigned char g_vida_max_sube; /* 1 si sube el color que late en la recogida de la vida maxima y 0 si baja */
extern signed char g_vida_max_y; /* altura a la que flota la recogida que sube la vida maxima */
extern signed char g_vida_max_paso; /* hacia donde flota la recogida que sube la vida maxima, 2 o -2 */
extern unsigned char g_vida_max_espera; /* cuadros que faltan para que se mueva la recogida que sube la vida maxima */

extern unsigned char g_partida_cargada; /* 1 si se acaba de cargar una partida */

extern short g_letras_sjis[0x5F]; /* los 95 caracteres ASCII, en dos bytes Shift-JIS (Partida_LeeNombre) */
extern unsigned char g_partidas_nombre[][34]; /* titulo de cada partida guardada */

/* Animacion de uno de los tres iconos (0x18 bytes; Inventario_AnimaIconos). */
typedef struct {
    unsigned char paso;     /* +0x00: posicion en la secuencia actual */
    unsigned char pad1[3];
    unsigned char *seq[3];  /* +0x04: tres secuencias de cuadros */
    unsigned char largo[3]; /* +0x10: ultimo paso de cada secuencia */
    unsigned char fija[3];  /* +0x13: si no es 0, la secuencia se repite */
    unsigned char sec;      /* +0x16: secuencia actual */
    unsigned char pad17;
} AnimIcono;
extern AnimIcono g_iconos[3]; /* animacion de los tres iconos del inventario */

/* Valores iniciales de la partida (Kain_PoneValoresIniciales). */
extern short g_vista_alto; /* alto del trozo de mapa que se ve, en pixeles del mapa (Mapa_DibujaBajas). Nadie lo lee */
extern signed char g_destino; /* destino del vuelo elegido en el plano (DESTINO_), y DESTINO_NINGUNO es quedarse */
extern unsigned char g_marca_kain_cuenta; /* cuadros del parpadeo de la marca de Kain en el plano */
extern short g_plano_kain_x; /* sitio de Kain en el plano, en x */
extern short g_plano_kain_y; /* sitio de Kain en el plano, en y */
extern unsigned char g_tiempo_cantidad; /* cuanto llueve o nieva, de 40 a 100. Particula_EmpiezaTiempo lo cambia
                                         * enseguida por otro numero al azar */
extern unsigned char g_tormenta_cuenta; /* cuenta de la tormenta, de 50 a 9 mientras llega y de 8 a 0 cuando se va */
extern unsigned char g_tormenta_dura; /* cuartos de hora que le quedan a la tormenta (Reloj_Avanza) */
extern unsigned char g_tormenta; /* 1 si hay tormenta */
extern unsigned char g_tormenta_luz; /* luz de la tormenta */

extern short g_personajes_primero[][5][9]; /* de cada plantilla, el primer cuadro de cada animacion y direccion */
extern unsigned char *g_personajes_orden[][9]; /* de cada plantilla, la lista con el orden de los cuadros de cada
                                                * animacion */

/* Datos de un disparo del abanico (14 bytes; Malek_PoneProyectil los pasa a los campos
 * disparo_ del objeto). */
typedef struct {
    unsigned short velocidad;
    unsigned short acel_x;
    unsigned short acel_y;
    unsigned short duracion;
    unsigned char busca;
    unsigned char persigue;
    unsigned char unkA;     /* pasa a unk8B del objeto, que no lee nadie */
    unsigned char dano;
    unsigned short unkC;    /* pasa a unk28, que tampoco */
} Disparo;
extern Disparo g_proyectiles_datos[]; /* datos de los dos disparos del abanico, alcance, velocidad y dano
                                       * (Malek_PoneProyectil) */

/* Los ayudantes de Moebius en una de sus etapas y la zona en la que salen (10 bytes;
 * Moebius_PreparaAyudantes y Moebius_LlamaAyudantes). */
typedef struct {
    unsigned char quedan;  /* +0x00: cuantos faltan por aparecer (Moebius_LlamaAyudantes) */
    unsigned char tipo[3]; /* +0x01: plantilla_crea del objeto que los llama */
    unsigned char x[3];    /* +0x04: casilla de cada uno */
    unsigned char y[3];    /* +0x07 */
} Ayudantes;
extern Ayudantes g_moebius_ayudantes[3]; /* los ayudantes que llama Moebius en cada una de sus tres ultimas etapas */
extern unsigned char g_moebius_habla; /* 1 si Moebius puede decir otra frase al llamar ayudantes */
extern Objeto *g_moebius_final; /* Moebius cuando vuelve a salir en la ultima seccion, vencido el falso Kain, y su
                                 * caida acaba la lucha */

/* Una chispa: velocidad y posicion respecto al origen. */
typedef struct {
    short vx;
    short vy;
    short vz;           /* +0x04: baja 0x15F en cada cuadro (gravedad) */
    short unk6;
    long x;             /* +0x08: << 8 */
    long y;             /* +0x0C: << 8 */
    long z;             /* +0x10: altura, << 11 al dibujar */
} Chispa;

/* Las 20 chispas que prepara Efecto_PreparaChispas. */
typedef struct {
    short unk0;
    short cuadro;       /* +0x02 */
    short fin;          /* +0x04 */
    short activo;       /* +0x06 */
    long x;             /* +0x08: origen (<< 16) */
    long y;             /* +0x0C */
    Chispa c[20];       /* +0x10 */
    long color[20];     /* +0x1A0 */
} Chispas;

extern Chispas g_chispas; /* las chispas (Efecto_PreparaChispas) */

/* Datos del proyectil de cada hechizo de Kain (16 bytes; Efecto_LanzaKain): pasan a los
 * campos del mismo nombre de su Efecto. El 10 es el del personaje que posee. */
typedef struct {
    short velocidad;         /* +0x00 */
    short acel_x;            /* +0x02 */
    short acel_y;            /* +0x04 */
    unsigned short duracion; /* +0x06 */
    unsigned short dano;     /* +0x08: vida que quita (Hechizo_AlcanzaObjeto) */
    unsigned char persigue;  /* +0x0A */
    unsigned char busca;     /* +0x0B */
    unsigned char banderas;  /* +0x0C */
    unsigned char padD[3];
} Hechizo;
extern Hechizo g_hechizo_datos[]; /* alcance, dano y espera de los hechizos que se lanzan */

/* Particula de 12 bytes que sube y crece (Kain_DibujaHumo, Particula_DibujaHumo; solo se
 * conocen estos campos). */
typedef struct {
    long x;
    long y;
    unsigned char tam;  /* 0: libre; se apaga al pasar de 32 */
    unsigned char paso;
    unsigned char padA[2];
} Humo;
extern Humo g_humo[][12]; /* las particulas de humo de cada luz. La fila 0 es tambien la del humo de Kain */

extern POLY_FT4 g_poli_llama; /* poligono de las llamas, 6 cuadros de 12 x 36 */

/* Dibujos sueltos de cada pagina de texturas (Escena_ApuntaZonas, Plano_DibujaZona). */
typedef struct {
    unsigned char u, v; /* sitio en la pagina */
    unsigned char w, h; /* medidas */
    unsigned char pad4[4];
} DibujoSuelto;

/* Un rayo de LITENING (0x84 bytes): los prepara Hechizo_PreparaRayos, y
 * Objeto_DibujaRealce aclara al personaje al que le toca. */
typedef struct {
    short id;               /* +0x00: objeto (0x7FFF: ninguno) */
    unsigned char con_objeto; /* +0x02: 1 si cae sobre un objeto */
    unsigned char pausa;    /* +0x03: al azar, de 10 a 30; se suma en g_rayos_cuenta */
    long x;                 /* +0x04: casilla << 21 */
    long y[20];             /* +0x08: altura de cada punto */
    unsigned char forma[20]; /* +0x58: al azar, de 0 a 2; 3 en el ultimo */
    unsigned char lado[20]; /* +0x6C: al azar, 0 o 1 */
    unsigned char activa;   /* +0x80 */
    unsigned char puntos;   /* +0x81: cuantos de sus 20 puntos se dibujan (Hechizo_MueveRayos) */
    unsigned char paso;     /* +0x82: con 40, se acaba */
    unsigned char pad83;
} Rayo;
extern Rayo g_rayos[]; /* los 8 rayos del hechizo LITENING */

/* Condicion sobre un bit de g_senales (Senal_CompruebaFinal). */
typedef struct {
    short bit; /* -1: ninguna */
    unsigned char valor;
    unsigned char pad3;
} Condicion;

/* Todo lo que viene en el archivo .CMP de una seccion (docs/MAPAS.md), que
 * Mapa_CargaSeccion descomprime en g_mapa de una vez (0xF860 bytes). */
typedef struct {
    short texturas[8];               /* 0x800B86A8: numero de GRPnnnnn.CTM de cada pagina (-1, ninguno) */
    unsigned char giros[8][8];       /* 0x800B86B8: tramos de colores de cada paleta que rotan (Paleta_GiraTramo) */
    unsigned char personajes[10];    /* 0x800B86F8: tipo de cada plantilla, el de su sprite (0xFF, ninguno) */
    Objeto plantillas[10];           /* 0x800B8704: de aqui se copian los que aparecen (Objeto_CreaDePlantilla) */
    Objeto objetos[32];              /* 0x800B8D6C: los personajes y objetos de la seccion */
    DibujoSuelto hojas[8][32];       /* 0x800BA1EC: los dibujos sueltos de cada pagina de texturas */
    Reloj relojes[100];    /* 0x800BA9EC: casillas que cambian solas (Senal_AvanzaRelojes) */
    Regla reglas[20];                /* 0x800BB34C: casillas que cambian el mapa, puertas y resortes */
    Condicion condiciones[8]; /* 0x800BB43C: lo que tiene que cumplirse (Senal_CompruebaFinal) */
    short senal_final;               /* 0x800BB45C: senal que se pone entonces (-1, ninguna) */
    short pad2DB6;                   /* 0x800BB45E: no lo usa nadie */
    Zona zonas[255];                 /* 0x800BB460: dibujos que cambian con lo que pasa (Zona_Dibuja) */
    short suelo[80][80];             /* 0x800BD044: textura del suelo de cada casilla (-1, ninguna) */
    short dibujos[80][80];           /* 0x800C0244: lo que va encima (-1, nada) */
    unsigned char tipos[80][80];     /* 0x800C3444: tipo de cada casilla (CASILLA_; Kain_PruebaCasilla,
                                      * Kain_PisaSuelo) */
    CasillaEspecial especiales[255]; /* 0x800C4D44 */
    unsigned char especial[80][80];  /* 0x800C5D34: la especial de cada casilla (0xFF, ninguna) */
    unsigned char tesoros[4];        /* 0x800C7634: objetos que dan las recogidas RECOGIDA_TESORO y siguientes */
    Recogida recogidas[50];          /* 0x800C7638: los objetos del suelo */
    unsigned char padF1E8[0xF330 - 0xF1E8]; /* 0x800C7890: ni esto */
    unsigned char casillas_azar[6][4]; /* 0x800C79D8: sitios a los que se salta al azar (Objeto_PoneAlAzar) */
    short luces_dibujos[8];          /* 0x800C79F0: numero de EFF000nn.SDR de cada clase de luz */
    Luz luces[64];                   /* 0x800C7A00 */
    unsigned char padF858;           /* 0x800C7F00: ni esto */
    unsigned char interior;          /* 0x800C7F01: si no es 0, bajo techo: sin lluvia, sin volar y sin LITENING, y la
                                      * luz no sigue al reloj (Reloj_PoneColorLuz) */
    unsigned char luz_r;             /* 0x800C7F02: luz del mapa (Luz_Rellena, Reloj_PoneColorLuz) */
    unsigned char luz_g;
    unsigned char luz_b;
    unsigned char musica;            /* 0x800C7F05: su cancion (Audio_Empieza) */
    unsigned char particulas;        /* 0x800C7F06: lo que cae (TIEMPO_; Particula_PreparaTiempo) */
} Mapa;
extern Mapa g_mapa; /* todo lo que viene en el archivo .CMP de la seccion, en una sola estructura (Mapa en
                     * include/variables.h) */

/* Estado de la descompresion de un video (0x30 bytes). */
typedef struct {
    unsigned long *vlcbuf[2]; /* dos bufers para los datos de cada cuadro */
    int vlcid;                /* bufer en uso */
    unsigned short *imgbuf;   /* bufer de la imagen descomprimida */
    RECT rect[2];             /* dos zonas de la pantalla (doble bufer) */
    int rectid;               /* zona en uso */
    RECT slice;               /* tira que se esta copiando a la pantalla */
    int isdone;               /* 1 cuando el cuadro esta completo */
} DecVideo;

/* Particula de g_tiempo_particulas (20 bytes; Particula_EmpiezaTiempo). */
typedef struct {
    short vx;    /* +0x00 */
    short vy;    /* +0x02 */
    short unk4;  /* +0x04 */
    short pad6;
    long x;      /* +0x08: x << 8 */
    long y;      /* +0x0C: y << 8 */
    long suelo;  /* +0x10 */
} ParticulaTiempo;

/* Animacion de g_llamas (12 bytes; Particula_AnimaLlama). */
typedef struct {
    long x;
    long y;
    long paso; /* 0: parada; desde 0x40, sobre Kain */
} Llama;

/* Una frase en pantalla. */
typedef struct {
    unsigned char x;    /* +0x00: columna, para centrarlo en 320 */
    unsigned char unk1;
    short y;       /* +0x02: altura */
    unsigned char id;   /* +0x04: numero de la frase */
    unsigned char activo; /* +0x05 */
} FraseCreditos;

/* Las que usan pocos archivos, en el orden de sus direcciones. */
extern short g_huecos_grupo[8]; /* grupo de texturas que hay cargado en cada uno de los 8 huecos de la VRAM */
extern unsigned char g_llamas_paso[52]; /* paso de la animacion de cada llama del cuerpo que arde, de 0 a 39 */
extern unsigned char g_sacude_tabla[8]; /* entre que dos valores se mueve la vista en cada paso del temblor */
extern short g_batalla_refuerzos[4][2]; /* cuantos refuerzos le quedan a cada bando al empezar, por modo */
extern unsigned char *g_personajes_pixeles[10]; /* pixeles del sprite de cada plantilla */
extern unsigned char g_despelleja_cuadros[23]; /* cuadro de cada paso de la muerte con FLAY (Objeto_Dibuja) */
extern unsigned char g_murcielagos_aleteo[8]; /* cuadro de cada paso del aleteo de los murcielagos */
extern unsigned char g_tramos_y[40]; /* donde empieza cada uno de los tramos de la barra de energia */
extern unsigned char g_tramos_alto[40]; /* alto de cada uno de los tramos de la barra de energia */
extern unsigned char g_lanza_primero[10][5]; /* primer cuadro del proyectil en la mano de Kain, por proyectil y
                                              * direccion (Efecto_SigueLanzamiento) */
extern unsigned char g_propio_cuadros[10][50]; /* cuadro de cada paso de los hechizos que se dibujan sobre Kain, por
                                                * su tipo (Hechizo_AnimaPropio) */
extern unsigned char g_propio_ultimo[10]; /* ultimo paso de la animacion de cada hechizo que se dibuja sobre Kain */
extern unsigned short g_vuelo_primero[28]; /* primer cuadro en vuelo de los proyectiles de los personajes, desde
                                            * PROYECTIL_AZIMUTH (Efecto_Anima) */
extern unsigned char g_lanza_pasos[10]; /* pasos de la animacion de lanzar cada proyectil */
extern unsigned char g_lanza_cuadros[10][27]; /* cuadro de cada paso de la animacion de lanzar un proyectil, 0
                                               * ninguno */
extern unsigned char g_luces_paso[64]; /* paso de la animacion de cada luz (Luz_Dibuja) */
extern long g_salto_x[3][15]; /* por donde va en cada paso una recogida que salta fuera de algo, en x, por direccion */
extern long g_salto_y[15]; /* por donde va en cada paso una recogida que salta fuera de algo, en y */
extern long g_despedida_x[32]; /* por donde va en cada paso una zona que sale despedida, en x, de 0 a -30 pixeles
                                * (Zona_Dibuja) */
extern long g_despedida_y[32]; /* por donde va en cada paso una zona que sale despedida, en y, baja 16 pixeles y
                                * rebota dos veces */
extern short g_giro_cuenta[8][2]; /* cuadros que faltan para que roten los dos tramos de colores de cada paleta */
extern long g_sistemas_usados[4]; /* 1 en los sistemas de particulas que se han dibujado en esta vuelta */
extern short g_destinos_plano_x[9]; /* sitio de cada destino del vuelo en el plano, en x */
extern short g_destinos_plano_y[9]; /* sitio de cada destino del vuelo en el plano, en y */
extern signed char g_transicion_mapa[18]; /* mapa al que lleva cada transicion (Juego_HaceTransicion) */
extern signed char g_transicion_seccion[18]; /* seccion a la que lleva cada transicion */
extern signed char g_transicion_x[18]; /* casilla x en la que queda Kain tras cada transicion, -1 donde estaba */
extern signed char g_transicion_y[18]; /* casilla y en la que queda Kain tras cada transicion */
extern long g_trucos_botones[3][16]; /* las secuencias de botones de los trucos, acabadas en -1 */
extern unsigned char g_aviso_opciones[14]; /* cuantas opciones tiene cada aviso ERROR_n.TIM (Partida_PreguntaAviso) */
extern unsigned char g_aviso_ancho[14]; /* ancho de cada aviso */
extern unsigned char g_aviso_alto[14]; /* alto de cada aviso */
extern unsigned short g_aviso_opcion_u[14][3]; /* u en la imagen de la opcion marcada, por aviso y opcion */
extern unsigned short g_aviso_opcion_v[14][3]; /* v en la imagen de la opcion marcada, por aviso y opcion */
extern unsigned char g_aviso_opcion_x[14][3]; /* sitio de la opcion dentro del aviso, en x */
extern unsigned char g_aviso_opcion_y[14][3]; /* sitio de la opcion dentro del aviso, en y */
extern unsigned char g_aviso_x[14]; /* sitio de cada aviso en la pantalla, en x */
extern unsigned char g_aviso_y[14]; /* sitio de cada aviso en la pantalla, en y */
extern unsigned char g_aviso_respuesta[14][3]; /* numero de respuesta de cada opcion, lo que devuelve
                                                * Partida_PreguntaAviso (RESPUESTA_) */
extern signed char g_aviso_primera[14]; /* opcion marcada al empezar cada aviso */
extern char *g_nombre_armaduras[5]; /* principio del nombre del sprite de Kain segun su armadura, BLK_ BON_ CHA_ SKN_
                                     * (Sprite_LeeKain) */
extern char *g_nombre_formas[5]; /* final del nombre del sprite de Kain segun el arma, REG MAC AXE FLM SOL */
extern char *g_nombre_hechizos[21]; /* nombre del sprite de cada hechizo que se dibuja sobre Kain
                                     * (Sprite_CargaHechizo) */
extern char *g_nombre_proyectiles[21]; /* nombre del sprite de cada hechizo que se lanza (Sprite_CargaProyectil) */
extern short g_formas_dano[][5]; /* dano de Kain por forma y golpe de la serie (Kain_GolpeaObjeto) */
extern signed char g_sangre_sitio[210][2]; /* de donde sale la sangre de cada tipo de personaje, x e y */
extern unsigned char g_personajes_lista_anda[29][40]; /* orden de los cuadros de los personajes al andar */
extern unsigned char g_personajes_lista_ataca[91][70]; /* orden de los cuadros de los personajes en sus tres ataques */
extern unsigned char g_personajes_lista_empujado[2][2]; /* orden de los cuadros de los personajes cuando los empujan,
                                                         * uno solo */
extern unsigned char g_personajes_lista_quieto[2][2]; /* orden de los cuadros de los personajes quietos, uno solo */
extern unsigned char g_personajes_lista_sitio[34][120]; /* orden de los cuadros de los personajes al hacer lo suyo
                                                         * sin moverse (ANIM_SITIO) */
extern unsigned char g_personajes_lista_aturdido[3][50]; /* orden de los cuadros de los personajes aturdidos */
extern unsigned char g_personajes_lista_cae[45][100]; /* orden de los cuadros de los personajes al caer */
extern unsigned char g_listas_bytes[9]; /* bytes que ocupa cada animacion en las nueve listas de orden de los
                                         * personajes (Objeto_CalculaCuadros) */
extern unsigned char *g_listas[9]; /* las nueve listas con el orden de los cuadros de los personajes */
extern unsigned char g_kain_lista_anda[10][32]; /* orden de los cuadros de Kain al andar, una fila por animacion */
extern unsigned char g_kain_lista_golpes[30][80]; /* orden de los cuadros de los golpes y los hechizos de Kain, una
                                                   * fila por animacion */
extern unsigned char g_kain_lista_agarra[2][72]; /* orden de los cuadros de Kain al agarrar a otro */
extern unsigned char g_kain_lista_empuja[2][24]; /* orden de los cuadros de Kain al empujar */
extern unsigned char g_kain_lista_muere[2][48]; /* orden de los cuadros de Kain al morir */
extern unsigned char g_kain_lista_empujado[2][2]; /* orden de los cuadros de Kain cuando lo empujan, uno solo */
extern unsigned char g_kain_lista_quieto[2][2]; /* orden de los cuadros de Kain quieto, uno solo */
extern unsigned char g_kain_anim_cuadros[10][100]; /* cuadros de cada animacion de Kain, como g_animaciones con los
                                                    * personajes (Kain_CalculaCuadros) */
extern unsigned char g_kain_anim_pasos[10][100]; /* pasos de cada animacion de Kain */
extern unsigned char g_golpes_pasos[11][5]; /* pasos de cada golpe de Kain, por forma y golpe de la serie
                                             * (Kain_Anima) */
extern unsigned char g_conjuro_pasos[2]; /* pasos de la animacion de lanzar un hechizo, por Kain->tipo_hechizo
                                          * (Kain_Anima) */
extern long g_conjuro_primero[2][5]; /* primer cuadro de la animacion de lanzar un hechizo, por Kain->tipo_hechizo y
                                      * direccion */
extern unsigned char g_kain_listas_bytes[9]; /* como g_listas_bytes, de las listas de Kain (Kain_CalculaCuadros) */
extern unsigned char *g_kain_listas[9]; /* las nueve listas con el orden de los cuadros de Kain */
extern unsigned char *g_golpes_cuadros[11][5]; /* cuadros de cada golpe, uno por paso */
extern unsigned char *g_conjuro_cuadros[2]; /* cuadros de la animacion de lanzar un hechizo, uno por paso, por
                                             * Kain->tipo_hechizo */
extern unsigned char g_formas_animaciones[11][10]; /* numero de cada una de las diez animaciones de Kain en cada
                                                    * forma */
extern unsigned char g_cambio_cuadros[5][40]; /* cuadro de cada paso del cambio de forma, 1 lobo, 2 niebla, 3
                                               * murcielago y 4 disfraz (Kain_AnimaCambio) */
extern unsigned char g_cambio_pasos[5]; /* pasos de cada cambio de forma */
extern short g_plano_mapas_x[8]; /* sitio en el plano de los ocho mapas especiales, en x */
extern short g_plano_mapas_y[8]; /* sitio en el plano de los ocho mapas especiales, en y */
extern unsigned char g_destinos_dy[9]; /* lo que se corrige la y de cada destino en el plano */
extern int g_efectos_tamano[45]; /* bytes de cada efecto de sonido */
extern unsigned char g_reloj_colores[6][0x60]; /* color de la luz para cada hora, tres tablas con luna llena y tres
                                                * sin ella */
extern char g_frases_final[][30]; /* frases de la pantalla final */
extern char g_frases_creditos[][30]; /* frases de los creditos */
extern long D_800A7BF0; /* solo se le da su valor inicial */
extern unsigned char g_sprites_datos[]; /* la memoria de los sprites de la seccion, a la que apunta g_sprites_inicio */
extern unsigned char *g_sprites_inicio; /* donde empiezan los sprites de la seccion */
extern long g_tiempo_turno; /* alterna 0 y 1 en cada Kain_Avanza, y con la vista a tamano normal las particulas del
                             * tiempo solo se mueven con 1 */
extern unsigned char g_tiempo; /* el tiempo que hace (TIEMPO_) */
extern unsigned char g_casillas_quietas; /* si no es 0, las casillas especiales no hacen nada al pisarlas
                                          * (Kain_DaPaso), siempre 0 */
extern long g_escala_anterior; /* la escala de la ultima vez que se calculo la vista */
extern long g_lado_casilla; /* lado en pixeles de una casilla en la pantalla */
extern unsigned char D_800A7C60; /* solo se le da su valor inicial */
extern unsigned char D_800A7C61; /* siempre 0 */
extern long D_800A7C64; /* solo se le da su valor inicial */
extern long g_trozos_turno; /* cuenta de 0 a 2, y los trozos cambian de cuadro con 0 */
extern long g_llamas_cuantas; /* llamas del cuerpo que arde, 50 como mucho */
extern unsigned char g_sacude_valor; /* lo que se ha movido la vista en el ultimo temblor */
extern unsigned char g_sacude_cuenta; /* cuadros que lleva este paso del temblor */
extern unsigned char g_sacude_paso; /* paso del temblor de la vista, de 0 a 6 */
extern unsigned char g_sacude; /* 1 mientras tiembla la vista (Camara_Sacude) */
extern unsigned char g_batalla; /* 1 durante una batalla del mapa 44, en la que los personajes lejanos se quitan */
extern unsigned char g_batalla_imagen; /* numero de la imagen que se ensena antes de una batalla, BATTLE0n.TIM
                                        * (Pantalla_MuestraBatalla) */
extern long g_personajes_cuantas; /* cuantas fichas van cargadas de los personajes de la seccion */
extern unsigned char g_energia_max_color; /* color que late en la recogida que sube la energia maxima */
extern unsigned char g_energia_max_sube; /* 1 si sube el color que late en la recogida de la energia maxima y 0 si
                                          * baja */
extern unsigned char g_recogida_giro; /* giro de las recogidas, de 0 a 32 */
extern unsigned char g_recogida_giro_sombra; /* giro de la sombra de las recogidas */
extern unsigned char g_recogida_giro_paso; /* hacia donde giran las recogidas, 2 o -2 */
extern unsigned char g_recogida_sombra_paso; /* hacia donde gira la sombra de las recogidas, 2 o -2 */
extern unsigned char g_recogida_giro_espera; /* cuadros que faltan para que giren las recogidas */
extern unsigned char g_recogida_cara; /* que cara de la carta se ve */
extern signed char g_energia_max_y; /* altura a la que flota la recogida que sube la energia maxima */
extern unsigned char D_800A7C9F; /* solo se le da su valor inicial */
extern signed char g_energia_max_paso; /* hacia donde flota la recogida que sube la energia maxima, 2 o -2 */
extern unsigned char g_energia_max_espera; /* cuadros que faltan para que se mueva la recogida que sube la energia
                                            * maxima */
extern unsigned char D_800A7CA2; /* solo se le da su valor inicial */
extern unsigned char D_800A7CA4; /* solo se le da su valor inicial */
extern signed char g_energia_y; /* altura a la que flota la recogida que da energia */
extern signed char g_energia_x; /* lo que se mueve a los lados la recogida que da energia, de 0 a 14 */
extern signed char g_energia_paso; /* hacia que lado se mueve la recogida que da energia, 2 o -2 */
extern unsigned char g_energia_espera; /* cuadros que faltan para que se mueva la recogida que da energia */
extern signed char g_vida_y; /* altura a la que flota la recogida que da vida */
extern signed char g_vida_x; /* lo que se mueve a los lados la recogida que da vida, de 0 a 14 */
extern signed char g_vida_paso; /* hacia que lado se mueve la recogida que da vida, 2 o -2 */
extern unsigned char g_vida_espera; /* cuadros que faltan para que se mueva la recogida que da vida */
extern unsigned char g_rastro_cuenta; /* cuadros que faltan para apuntar otra copia en el rastro */
extern long g_contador1_total; /* lineas contadas en total desde que empezo la partida. Nadie lo lee */
extern unsigned char g_volando; /* 1 mientras Kain esta hecho murcielagos y no se dibuja */
extern unsigned char D_800A7CC5; /* solo se le da su valor inicial */
extern long D_800A7CC8; /* solo se le da su valor inicial */
extern unsigned short g_imagen_vp; /* numero de la imagen VP o MVP que se muestra */
extern unsigned char D_800A7CE3; /* solo se le da su valor inicial */
extern short g_stoptime; /* lo que le queda a STOPTIME, los objetos van a un cuarto de su velocidad */
extern signed char g_hechizo_gasta; /* de que lista rapida salio el hechizo elegido (RAPIDA_), que dice si gasta
                                     * energia o cargas */
extern unsigned char g_iconos_lista[3]; /* que lista abre cada icono, objetos, equipo y hechizos */
extern unsigned char D_800A7CF3; /* siempre 0 */
extern unsigned char D_800A7CF4; /* siempre 0 */
extern unsigned char D_800A7CF5; /* siempre 0 */
extern unsigned char D_800A7CF6; /* siempre 0 */
extern unsigned char g_sangre_dentro; /* 1 si la sangre que gotea cabe entera encima de la barra de vida */
extern unsigned char g_sangre_borrada; /* 1 si ya se ha borrado el sitio de la sangre y de los golpes en esta vuelta */
extern unsigned char g_barra_vida_max_mayor; /* la barra de vida maxima mas larga que se ha dibujado */
extern short g_salpicadura_alto; /* alto de la salpicadura dibujada, -1 si ninguna */
extern short g_salpicadura_y; /* altura de la salpicadura dibujada */
extern unsigned char g_rayos_espera; /* cuadros que faltan para que caiga el rayo siguiente de LITENING */
extern unsigned char g_rayos_hechos; /* cuantos rayos de LITENING han caido ya */
extern short g_rayos_alumbran; /* un bit por cada rayo de LITENING que alumbra ahora a su personaje */
extern unsigned char g_velo_cuenta; /* cuadros que quedan de quitar el velo negro (Pantalla_QuitaVelo) */
extern unsigned char g_realce_dibujado; /* 1 si Objeto_DibujaRealce ha dibujado ya al personaje */
extern unsigned char g_hechizo_detras; /* si no es 0, el sprite del hechizo se dibuja detras de Kain */
extern unsigned char g_equipo_forma; /* forma que toma Kain al elegir un arma en la lista del equipo. Nadie la lee */
extern unsigned char g_azimuth_muerta; /* 1 cuando Azimuth ha caido */
extern unsigned char g_elzevir_muerto; /* 1 cuando Elzevir ha caido */
extern unsigned char g_elzevir_acude; /* 1 mientras Elzevir va a su sitio a sacar otro ayudante */
extern unsigned char g_dejoule_senal; /* 1 si ya se ha dado la senal 0x322, al llegar Kain a la fila 47 */
extern signed char g_truco; /* el ultimo truco del mando que se ha hecho (TRUCO_, Juego_HaceTruco) */
extern long g_viaja_sin_truco; /* si no es 0, las casillas ESPECIAL_VIAJE_TRUCO llevan a otro sitio sin haber hecho
                                * el truco (Casilla_Activa). Siempre 0 */
extern unsigned char D_800A7D38; /* solo se le da su valor inicial */
extern short g_plano_x; /* esquina del trozo de plano que se ve, en x */
extern short g_plano_y; /* esquina del trozo de plano que se ve, en y */
extern short g_plano_viaje_x; /* adonde se desplaza el plano, en x */
extern short g_plano_viaje_y; /* adonde se desplaza el plano, en y */
extern signed char g_opcion_volumen; /* opcion elegida en el menu del volumen (VOLUMEN_) */
extern signed char g_volumen_dibujado[]; /* valor que se ve en la barra de cada volumen (Opciones_AbreVolumen) */
extern unsigned char D_800A7D4C; /* solo se le da su valor inicial */
extern signed char g_opcion_dibujada; /* opcion que se ve marcada, -1 hay que dibujar otra vez (Opciones_AbreMenu) */
extern signed char g_opcion_video_dibujada; /* video que se ve elegido en el menu de videos, -1 hay que dibujar otra
                                             * vez */
extern signed char D_800A7D50; /* solo se le da su valor inicial */
extern long g_boton_ataque; /* boton para atacar */
extern long g_boton_hechizo; /* boton para usar el hechizo */
extern long g_boton_accion; /* boton para hablar y accionar cosas */
extern long g_boton_formas; /* boton para la lista de formas de Kain */
extern long g_cancion; /* cancion actual */
extern unsigned char D_800A7D70; /* solo se le da su valor inicial */
extern unsigned char g_armadura_espectral; /* 1 mientras protege ARMADURA_ESPECTRAL, que para la mitad del golpe con
                                            * energia */
extern unsigned char D_800A7D77; /* solo se le da su valor inicial */
extern unsigned char g_altar; /* paso de la ofrenda en el altar (ALTAR_, Kain_OfreceEnAltar) */
extern short g_altar_cuenta; /* turnos que quedan de la ofrenda en el altar */
extern unsigned char g_kain_oculto; /* si no es 0, Kain no se dibuja */
extern unsigned char g_salto_cuenta; /* vueltas desde el ultimo paso de las recogidas que saltan, que dan otro cada
                                      * tres */
extern unsigned char g_salto_dado; /* 1 si alguna recogida que salta ha dado su paso en esta vuelta, y entonces
                                    * g_salto_cuenta vuelve a 0 */
extern unsigned char g_piezas; /* cuantas de las nueve piezas se dibujan junto a Kain en el inventario */
extern short g_elzevir_turno; /* vuelta en la que Elzevir mira otra vez si le faltan ayudantes */
extern signed char g_abanico_dir; /* lo que gira cada proyectil del abanico respecto a quien dispara
                                   * (Malek_DisparaAbanico) */
extern signed char g_abanico_fila; /* lo que cambia la fila de g_proyectil_desde para cada proyectil del abanico */
extern unsigned char g_vuelve_de; /* de donde se vuelve al recargar la seccion (VUELVE_). Si es del inventario, no
                                   * pierde los sprites */
extern unsigned char g_elzevir_espera; /* cuadros que faltan para otro ataque de Elzevir */
extern unsigned char D_800A7D95; /* siempre 0 */
extern unsigned char g_kain_bits; /* bits por pixel del sprite de Kain que se dibuja, 4 u 8 */
extern unsigned char D_800A7DA8; /* solo se le da su valor inicial */
extern unsigned char g_hueco_charcos; /* hueco de texturas con los charcos y el agua, el que se anima */
extern unsigned short g_cuerpo_bit; /* numero en g_objetos_quitados del personaje cuyo cuerpo lleva Kain. Nadie lo
                                     * lee */
extern unsigned char D_800A7DB1; /* solo se le da su valor inicial */
extern short D_800A7DB2; /* solo se le da su valor inicial */
extern long D_800A7DB4; /* solo se le da su valor inicial */
extern short g_marca_brillo[]; /* brillo de las marcas del plano, la del objetivo y la del destino elegido, que sube
                                * y baja (Plano_LateObjetivo) */
extern signed char g_marca_paso[]; /* lo que cambia el brillo de cada marca en cada cuadro, con signo */
extern unsigned char D_800A7DC2; /* solo se le da su valor inicial */
extern unsigned char D_800A7DC3; /* solo se le da su valor inicial */
extern unsigned char g_elige_destino; /* si no es 0, el plano deja elegir adonde volar */
extern unsigned char g_elige_baliza; /* si no es 0, el plano deja elegir una baliza */
extern unsigned char g_dejoule_voz; /* 1 si queda por decir la frase de la lucha contra DeJoule y Bane */
extern long g_piezas_faltan; /* un bit por cada objeto que falta por dejar en los Pilares (Kain_DejaPiezas) */
extern long D_800A7DD0; /* solo se le da su valor inicial */
extern long D_800A7DD4; /* solo se le da su valor inicial */
extern long g_voces_sin_oir3; /* un bit por voz que aun no se ha dicho, las de los mapas 20, 24 y 63 */
extern unsigned char g_hachas_cuenta; /* vueltas que lleva pulsado el golpe con las hachas, y con mas de 5 empieza el
                                       * golpe que da vueltas */
extern unsigned char g_transicion_cuenta; /* con 1 empiezan las voces y la cancion de la seccion, con mas cuenta
                                           * atras hasta g_transicion */
extern unsigned char g_elzevir_voces; /* si Elzevir ha dicho ya su frase, 0 no, 1 la esta diciendo y 2 si */
extern unsigned long g_videos_sin_ver; /* un bit por video que aun no se ha visto */
extern unsigned char g_kain_estado_antes; /* estado de Kain antes del golpe. Nadie lo lee */
extern unsigned char g_kain_accion_antes; /* accion de Kain antes del golpe. Nadie la lee */
extern unsigned char g_camara_prisa; /* si no es 0, la camara corre mas al seguir a Kain (Camara_SigueAKain), siempre
                                      * 0 */
extern unsigned char g_azimuth_voces; /* cuantas de sus tres frases ha dicho ya Azimuth */
extern long g_muerte_paso; /* hacia donde va el velo negro al morir Kain, 1 se cierra y -1 se abre */
extern unsigned char g_muerte_revive; /* 1 si Kain vuelve a la vida con RESTORE */
extern long g_muerte_quien; /* sitio en g_mapa.objetos del asesino que remata a Kain cuando cae en el prologo */
extern unsigned char g_muerte_llega; /* 1 cuando el asesino ha llegado hasta Kain, al caer en el prologo */
extern unsigned char g_fin_partida; /* si no es 0, se acaba la partida y se vuelve al principio */
extern unsigned char g_recogida_espera; /* vueltas que faltan para que se animen las recogidas, 1 o 5 con STOP TIME */
extern unsigned char g_azimuth_primera; /* 1 hasta la primera vez que Azimuth llama a un ayudante */
extern long g_truco_paso; /* siguiente boton que se espera en la secuencia de un truco */
extern s32 g_audio_espera; /* llamadas que lleva Audio_Rellena esperando a la SPU */
extern unsigned char D_800A7E44; /* solo se le da su valor inicial */
extern unsigned char g_partida_version_leida; /* version de la partida leida */
extern unsigned char g_partida_otra_version; /* 1 si la partida leida es de otra version */
extern unsigned char g_menu_guarda; /* 1 en el menu de guardar (Partida_DibujaMenu) */
extern unsigned char g_menu_carga; /* 1 en el menu de cargar */
extern long g_humo_dibujadas; /* particulas de humo de las luces dibujadas en esta vuelta (Particula_DibujaHumo).
                               * Nadie lo lee */
extern unsigned char g_humo_vivas; /* particulas del humo de Kain dibujadas en esta vuelta (Kain_DibujaHumo) */
extern unsigned char g_luz_turno; /* alterna 0 y 1 en Luz_AcercaAlFondo */
extern long g_dias; /* dias que han pasado */
extern unsigned char g_luz_fuera_fin_r; /* color al que se acerca la luz de fuera, rojo */
extern unsigned char g_luz_fuera_fin_g; /* color al que se acerca la luz de fuera, verde */
extern unsigned char g_luz_fuera_fin_b; /* color al que se acerca la luz de fuera, azul */
extern unsigned char g_luz_fuera_r; /* luz que entra de fuera en los mapas de interior, roja, que sigue al reloj y a
                                     * los rayos */
extern unsigned char g_luz_fuera_g; /* luz que entra de fuera en los mapas de interior, verde */
extern unsigned char g_luz_fuera_b; /* luz que entra de fuera en los mapas de interior, azul */
extern unsigned char D_800A7E73; /* siempre 0, tambien en la partida guardada */
extern unsigned char D_800A7E74; /* solo se le da su valor inicial */
extern short g_tiempo_cuantas; /* numero de particulas del tiempo que hace */
extern short g_relampago; /* pasos que le quedan al relampago */
extern unsigned char g_lluvia_hiere; /* si la lluvia de esta vuelta hiere a Kain */
extern unsigned char g_nieve_hiere; /* si la nieve de esta vuelta hiere a Kain */
extern long g_voces_sin_oir2; /* un bit por voz que aun no se ha dicho, las del mapa 5 y otras */
extern unsigned char g_carga_en_viaje; /* 1 mientras el mapa cambia por una transicion o un vuelo, sin animacion de
                                        * carga ni cancion nueva */
extern unsigned char g_vuelo_pilares; /* vuelo forzado a DESTINO_PILARES, 2 hasta que cambia de forma y 1 volando
                                       * (Kain_SufreSuelo) */
extern unsigned char g_vuelo_mapa5; /* vuelo forzado al mapa 5 seccion 24, 2 hasta que cambia de forma y 1 volando */
extern unsigned char g_respuesta_ancho[]; /* ancho del dibujo de cada respuesta marcada */
extern unsigned char g_respuesta_alto[]; /* alto del dibujo de cada respuesta marcada */
extern unsigned char g_cursor_columna; /* columna del cursor en la lista de archivos */
extern long g_voces_sin_oir; /* un bit por voz que aun no se ha dicho */
extern unsigned char g_objetivo; /* destino que marca la historia y late en el plano (DESTINO_, Plano_PoneObjetivo) */
extern long g_imagen_voz; /* voz que suena con la imagen VP o MVP que se muestra */
extern unsigned char g_sin_teleport; /* 1 en las secciones en las que no se puede usar TELEPORT (Mapa_MiraTeleport) */
extern unsigned char g_voz_sin_musica; /* 1 durante la conversacion del mapa 31, en la que la cancion no vuelve entre
                                        * voz y voz */
extern unsigned char g_puede_volar; /* 0 desde que Kain llega al mapa 44, y ya no puede elegir el murcielago */
extern short g_kain_frenado; /* cuadros que le quedan a Kain andando a la mitad de velocidad (Kain_RecibeEfecto) */
extern unsigned char g_rapidas_formas[5]; /* forma de Kain de cada hueco de la lista rapida de formas
                                           * (Inventario_AbreRapida) */
extern unsigned char g_vuelo_forzado; /* 1 desde Kain_EmpiezaVueloForzado hasta que Kain cambia de forma */
extern unsigned char g_partida_version; /* version de las partidas que guarda este juego */
extern unsigned char g_voz_escena; /* escena con voces en marcha (Voz_SigueEscena), 0 si no hay ninguna */
extern unsigned short D_800A8208; /* sube 10 al pisar el altar (Kain_SufreSuelo); no la lee nadie */
extern unsigned char g_volumen_sale; /* 1 para salir del menu de volumen */
extern unsigned char g_opciones_sale; /* 1 para salir del menu de opciones */
extern long g_escena_cuantos; /* cuantas cosas hay en g_escena */
extern s32 g_audio_leido; /* bytes que ya se han leido de la cancion o la voz que suena */
extern unsigned char *g_plano_pixeles; /* pixeles de las imagenes del plano */
extern int g_kain_cuadros; /* cuantos cuadros tiene el sprite de Kain, menos uno */
extern int g_pill_posicion; /* donde empieza en PILL.BIG el archivo abierto */
extern int g_leido; /* posicion de lectura en el bufer */
extern unsigned char g_transicion; /* el video de la transicion que hara Juego_HaceTransicion al acabar la cuenta
                                    * (VIDEO_) */
extern unsigned char D_800A828C; /* siempre 0 */
extern unsigned char g_partida_hecho; /* que ensena el menu de las partidas ademas del fondo (HECHO_) */
extern unsigned char g_forma_anim; /* animacion de Kain antes de cambiar de forma, para volver a ella */
extern unsigned char g_unspoken_empujado; /* 1 si un golpe ha empujado a Unspoken */
extern unsigned char *g_sprites_libre; /* donde se carga el sprite siguiente de la seccion */
extern unsigned long g_lista_particulas[]; /* lista de dibujo de las particulas */
extern long g_sprite_tamano; /* bytes de pixeles del ultimo sprite cargado */
extern signed char g_baliza; /* la baliza elegida en el plano */
extern s32 g_audio_archivo; /* sitio en PILL.BIG de la cancion o la voz que suena */
extern int g_luz_humo; /* la luz que echa humo en vez de tener dibujo, -1 si ninguna */
extern unsigned char g_forma_dir; /* direccion de Kain antes de cambiar de forma */
extern signed char g_zoom; /* hacia donde cambia la escala de la vista, -1 o 1, y 0 si no cambia */
extern unsigned char g_escena_objetos; /* cuantos personajes ha apuntado Escena_ArmaLista. Nadie lo lee */
extern long g_cuerpo_cuadros; /* cuantos cuadros tiene el sprite del cuerpo poseido, menos uno */
extern unsigned char g_num_balizas; /* cuantas balizas de murcielago ha abierto Kain */
extern s32 g_audio_tamano; /* bytes que ocupa entera la cancion o la voz que suena. Nadie lo lee */
extern unsigned char g_boton_nuevo; /* 1 en la vuelta en que se pulsa un solo boton */
extern long g_refuerzos0; /* refuerzos que le quedan al bando 0 */
extern long g_cuerpo_banderas; /* banderas del personaje que posee Kain (Kain_EntraEnObjeto). Nadie las lee */
extern signed char g_truco_empezado; /* truco con los botones a medio pulsar (TRUCO_, Mando_Lee) */
extern long g_muerte_cuenta; /* cuadros desde que se llama al asesino, al caer Kain en el prologo */
extern long g_tiles_vacias; /* puntos del sprite que no dan particula por ser transparentes. Nadie lo lee */
extern unsigned char g_videos_sale; /* 1 para salir del menu de videos */
extern long g_refuerzos1; /* refuerzos que le quedan al bando 1 */
extern unsigned char g_armadura_antes; /* armadura de Kain antes de cambiar de forma */
extern signed char g_opcion; /* opcion elegida en el menu de opciones (OPCION_) */
extern unsigned char D_800A84EC; /* siempre 0 */
extern unsigned char g_plano_elige; /* 1 si el plano se abre para elegir adonde volar (PLANO_VIAJE). Nadie lo lee */
extern long g_tiempo_lado; /* hacia que lado empuja el viento a las particulas del tiempo, -1 o 1 */
extern short g_plano_centro_x; /* punto del plano que se centra en la pantalla, en x */
extern short g_plano_centro_y; /* punto del plano que se centra en la pantalla, en y */
extern long g_particulas_llegadas; /* particulas de sangre que ya han llegado a Kain (Particula_LlevaAKain). Nadie lo
                                    * lee */
extern FichaCuadro *g_plano_fichas; /* fichas de las imagenes del plano */
extern short g_sprite_dy; /* lo que se sube el sprite que se coloca, -30 con algunos personajes (Objeto_Dibuja) */
extern short g_muriendo; /* distinto de 0 mientras Kain muere o lo levanta RESTORE */
extern unsigned char g_botones_sale; /* 1 para salir del menu de botones */
extern DecVideo g_video; /* datos del video en marcha, sus buferes y las dos zonas de la VRAM */
extern unsigned char g_balizas_seccion[]; /* seccion de cada baliza de murcielago */
extern long g_personajes_hasta[10]; /* cuantas fichas iban cargadas al acabar cada plantilla */
extern unsigned char g_destinos_vistos[]; /* 1 en los destinos del vuelo que ya se pueden elegir */
extern unsigned char g_secciones_vistas[]; /* secciones que Kain conoce en el plano */
extern unsigned char g_balizas_estado[]; /* estado de cada baliza de murcielago, 0 si no hay */
extern FraseCreditos g_creditos_visibles[]; /* las 20 frases que pueden estar en pantalla a la vez
                                             * (Creditos_AnadeFrase) */
extern unsigned char g_bufer_sprites[]; /* memoria que se reparte entre los sprites que siempre estan cargados
                                         * (Juego_ReparteBuferes) */
extern unsigned char g_marcador_datos[]; /* el archivo GAME/VORTOUT.ALL, con las partes del marcador que se animan */
extern POLY_FT4 g_icono_baliza; /* poligono con la marca de cada baliza en el plano */
extern POLY_FT4 g_poli_sin_luz; /* poligono de los dibujos que se ven igual sin luz */
extern TILE g_tiempo_primitivas[]; /* primitiva de cada particula del tiempo, TILE o LINE_F2 */
extern long g_llamas_x[]; /* sitio de cada llama sobre el cuerpo que arde, en x */
extern long g_llamas_y[]; /* sitio de cada llama sobre el cuerpo que arde, en y */
extern POLY_FT4 g_marca_kain; /* poligono con la marca de Kain en el plano */
extern unsigned char g_archivos_propios[]; /* 1 en las entradas de la tarjeta que son partidas de este juego */
extern ParticulaTiempo g_tiempo_particulas[]; /* las particulas del tiempo que hace */
extern POLY_GT4 g_poli_zona; /* poligono de las zonas (Zona_Dibuja) */
extern Kain g_kain_datos; /* los datos de Kain, a los que apunta g_kain */
extern unsigned char g_balizas_x[]; /* casilla de las balizas de murcielago (BAD ASS MINOR BAT ERROR) */
extern unsigned char g_balizas_y[]; /* casilla de las balizas de murcielago */
extern Llama g_llamas[]; /* las llamas que caen con TIEMPO_FUEGO (Particula_AnimaLlama) */
extern short g_archivos_dias[]; /* dias de cada partida */
extern long g_personajes_tamano[10]; /* cuanto ocupan los pixeles de cada plantilla */
extern unsigned char *g_kain_orden[10]; /* lista con el orden de los cuadros de cada animacion de Kain */
extern unsigned char g_imagen_paleta[]; /* paleta de la imagen que carga Imagen_Carga */
extern POLY_FT4 g_poli_plano; /* poligono con que el plano dibuja objetos y zonas */
extern int g_plantillas_bytes[]; /* cuantos bytes ocupan los pixeles de cada plantilla */
extern short g_tiempo_x[]; /* donde empieza cada particula del tiempo, en x (Particula_EmpiezaTiempo) */
extern unsigned short g_huecos_clut[]; /* paleta de cada hueco de texturas */
extern DR_MODE g_velo_modo; /* modo de dibujo de g_velo */
extern TILE g_velo; /* rectangulo que cubre la pantalla para fundirla */
extern TILE g_tile_blanco; /* rectangulo blanco que solo se prepara */
extern unsigned char *g_luces_pixeles[]; /* pixeles de los dibujos de las luces */
extern short g_plantillas_cuadros[]; /* cuantos cuadros tiene el sprite de cada plantilla, menos uno */
extern POLY_FT4 g_poli_letra_grande; /* poligono de las letras de CRDLARGE.TIM */
extern POLY_FT4 g_poli_carga; /* poligono de las animaciones de carga, volar, soltar energia y tomar un cuerpo
                               * (Kain_DibujaCarga) */
extern POLY_FT4 g_poli_letra_chica; /* poligono de las letras de CRDSMALL.TIM (Creditos_DibujaLetra) */
extern unsigned char g_archivos_hora[]; /* hora de cada partida, en cuartos de hora */
extern FichaCuadro g_luces_fichas[][16]; /* fichas de los dibujos de las luces (Sprite_CargaEfectos) */
extern FichaCuadro g_personajes_fichas[]; /* las fichas de todos los personajes de la seccion, seguidas */
extern unsigned char g_bloques_archivo[16]; /* archivo que ocupa cada bloque de la tarjeta, 15 ninguno */
extern Recogida g_recogida_revive; /* el dibujo de RESTORE cuando revive a Kain (Kain_Muere) */
extern DRAWENV g_entorno_franja; /* entorno de dibujo de la franja del marcador en la VRAM, de 78 x 240 */

#endif
