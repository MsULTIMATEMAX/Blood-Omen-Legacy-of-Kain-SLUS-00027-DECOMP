/* 0x800603B4-0x80068908: los menus de guardar y cargar la partida y la pantalla de inicio
 * (docs/PARTIDA.md). */
#include "funciones.h"

unsigned char g_partida_version = 39; /* version de las partidas que guarda este juego */

unsigned char g_columna_primero[2] = { 1, 8 }; /* primer bloque de cada columna de la lista de partidas
                                                * (Partida_EligeEntrada) */
unsigned char g_columna_ultimo[2] = { 7, 14 }; /* ultimo bloque de cada columna de la lista de partidas */

unsigned char g_partida_borrando; /* 1 mientras se borra la partida vieja para guardar encima */
signed char g_partida_hora; /* hora de la partida en cuartos de hora, contando desde medianoche */
unsigned char g_partida_guardada; /* 1 si se ha guardado encima de otra (Partida_Reemplaza) */
unsigned char g_partida_eligiendo; /* 1 mientras se elige un archivo */
signed char g_cursor_bloque; /* bloque de la tarjeta en el que esta el cursor */
signed char g_cursor_antes; /* archivo en el que estaba el cursor en el paso anterior */
signed char g_cursor_archivo; /* archivo en el que esta el cursor */
signed char g_cursor_dibujado; /* archivo que se ha dibujado como elegido, -1 ninguno */
unsigned char g_cursor_inicio; /* archivo en el que estaba el cursor al empezar la vuelta */
unsigned char D_800A82C4; /* siempre 0 */
long g_partida_suma; /* suma de control de la partida */

/* Titulo de la partida: "Legacy of Kain: 000 Days 00 Hrs". */
#define TITULO ((CabeceraTarjeta *)g_partida)->titulo

/* Copian n bytes a la partida, o de ella, y avanzan. */
#define GUARDA(v, n) (memcpy(&g_partida[g_partida_sitio + 0x100], v, n), g_partida_sitio += n)
#define CARGA(v, n) (memcpy(v, &g_partida[g_partida_sitio + 0x100], n), g_partida_sitio += n)

/* Lo que se guarda, en orden, detras del numero de version (docs/PARTIDA.md). */
#define PARTIDA(COPIA) \
    COPIA(g_reglas_puestas, 0x100); COPIA(g_senales, 0x100); COPIA(g_objetos_quitados, 0x300); \
    COPIA(g_recogidas_hechas, 0x100); COPIA(g_zonas_abiertas, 0x100); COPIA(g_casillas_hechas, 0x80); \
    COPIA(g_ajustes, 2); COPIA(g_avisos_dichos, 8); COPIA(&g_kain_datos, 0xB8); \
    COPIA(&g_camara_antes_x, 4); COPIA(&g_camara_antes_y, 4); \
    COPIA(&g_camara_antes_px, 4); COPIA(&g_camara_antes_py, 4); \
    COPIA(&g_camara_x, 4); COPIA(&g_camara_y, 4); COPIA(&g_camara_px, 4); COPIA(&g_camara_py, 4); \
    COPIA(&g_vista_x, 1); COPIA(&g_vista_y, 1); COPIA(&g_vista_px, 4); COPIA(&g_vista_py, 4); \
    COPIA(&g_num_mapa, 4); COPIA(&g_seccion, 4); COPIA(&g_fuera_seccion, 4); COPIA(&g_barra_energia_max, 1); \
    COPIA(&g_barra_vida, 2); COPIA(&g_barra_energia, 2); COPIA(&g_barra_vida_max, 1); \
    COPIA(&g_barra_vida_max_mayor, 1); COPIA(&g_barra_vida_tope, 1); COPIA(&g_inventario, 45); \
    COPIA(g_rapidas, 15); COPIA(&g_hechizo, 1); \
    COPIA(g_rapidas_hay, 3); COPIA(&g_tiempo, 1); COPIA(&D_800A7E73, 1); COPIA(&g_tormenta_dura, 1); \
    COPIA(&g_tormenta, 1); COPIA(&g_tormenta_cuenta, 1); COPIA(&g_tiempo_cantidad, 1); COPIA(&g_tormenta_luz, 1); \
    COPIA(g_secciones_vistas, 100); COPIA(g_destinos_vistos, 9); COPIA(g_balizas_estado, 25); COPIA(g_balizas_x, 25); \
    COPIA(g_balizas_y, 25); COPIA(&g_vueltas, 2); COPIA(&g_boton_ataque, 4); COPIA(&g_boton_hechizo, 4); \
    COPIA(&g_boton_accion, 4); COPIA(&g_boton_formas, 4); COPIA(&g_voces_sin_oir, 4); COPIA(&g_dejoule_voz, 1); \
    COPIA(&g_voces_sin_oir3, 4); COPIA(&g_videos_sin_ver, 4); COPIA(&g_piezas_faltan, 4); COPIA(g_hechizo_cargas, 35); \
    COPIA(&g_veneno, 1); COPIA(&g_barra_veneno, 2); COPIA(&g_veneno_baja, 1); COPIA(&g_voces_sin_oir2, 4); \
    COPIA(&g_fuera_x, 1); COPIA(&g_fuera_y, 1); COPIA(&g_hechizo_gasta, 1); COPIA(g_rapidas_elegida, 3); \
    COPIA(&g_volumen_musica, 4); COPIA(&g_volumen_voz, 4); COPIA(&g_elige_baliza, 1); COPIA(&g_elige_destino, 1); \
    COPIA(&g_beguile_hay, 1); COPIA(&g_beguile, 1); COPIA(&g_forma_antes, 1); COPIA(&g_armadura_antes, 1); \
    COPIA(&g_objetivo, 1); COPIA(&g_tramo_dia, 1); COPIA(g_resultados, 28); COPIA(&g_num_balizas, 1); \
    COPIA(&g_baliza, 1); COPIA(g_balizas_seccion, 25); COPIA(&g_formas_gastan, 1); COPIA(&g_light, 2); \
    COPIA(g_lista_cursor, 3); COPIA(g_lista_elegido, 3); COPIA(g_lista_primera, 3); COPIA(&g_piezas, 1); \
    COPIA(&g_puede_volar, 1); COPIA(&g_dia_luna, 4); COPIA(&g_luna, 1); COPIA(g_botones_dibujo, 16)

/* 0x800603B4: dibuja dos veces el POLY_FT4 g_poli_aviso: primero el trozo de
 * textura de a x b que empieza en (0, 0), en la posicion (px, py), y encima el de
 * g x h que empieza en (c, d), en (px + e, py + f). Despues llama a
 * Pantalla_CambiaBufer y Pantalla_CopiaVisible. */
inline void Partida_DibujaAviso(short a, short b, short c, short d, unsigned char e, unsigned char f, unsigned char g,
                   unsigned char h, unsigned char px, unsigned char py)
{
    setUV4(&g_poli_aviso, 0, 0, a, 0, 0, b, a, b);
    setXY4(&g_poli_aviso, px, py, px + a, py, px, py + b, px + a, py + b);
    DrawPrim(&g_poli_aviso);
    setUV4(&g_poli_aviso, c, d, c + g, d, c, d + h, c + g, d + h);
    setXY4(&g_poli_aviso, px + e, py + f, px + e + g, py + f, px + e, py + f + h, px + e + g, py + f + h);
    DrawPrim(&g_poli_aviso);
    Pantalla_CambiaBufer();
    Pantalla_CopiaVisible();
}

/* 0x8006059C: letra del titulo de la partida para una cifra: en Shift-JIS (0x824F es el
 * 0) y con los dos bytes al reves. */
inline unsigned short Tarjeta_DaCifraSjis(unsigned char cifra)
{
    return (cifra << 8) + 0x4F82;
}

/* 0x800605B0: al reves, la cifra de una letra del titulo. */
inline unsigned char Tarjeta_LeeCifraSjis(unsigned short letra)
{
    return (letra - 0x4F82) >> 8;
}

/* 0x800605C4: con 0, pasa la partida al bloque que se escribe en la tarjeta (g_partida): la
 * cabecera, con los dias y la hora en el titulo, el numero de version, las variables y la suma de
 * control. Con 1 hace lo contrario: reinicia todo (Juego_PoneValoresIniciales) y recupera las
 * variables del bloque; con otra version se queda mostrando AVISO_FALLO. La suma la comprueba quien
 * la llama. */
void Partida_Copia(unsigned char cargar)
{
    signed char hora;
    int centenas, decenas, unidades;
    int hora1, hora0;

    g_partida_sitio = 0;
    if (cargar == 0) {
        g_partida_hora = g_hora;
        if (g_partida_hora < 0x30) {
            g_partida_hora += 0x30;
        } else {
            g_partida_hora -= 0x30;
        }
        *(CabeceraTarjeta *)g_partida = g_tarjeta_cabecera;
        TITULO[16] = Tarjeta_DaCifraSjis(g_dias / 100);
        TITULO[17] = Tarjeta_DaCifraSjis(g_dias % 100 / 10);
        TITULO[18] = Tarjeta_DaCifraSjis(g_dias % 10);
        hora = g_partida_hora >> 2;
        TITULO[25] = Tarjeta_DaCifraSjis(hora / 10);
        TITULO[26] = Tarjeta_DaCifraSjis(hora % 10);
        GUARDA(&g_partida_version, 1);
        PARTIDA(GUARDA);
        g_partida_suma = Partida_CalculaSuma(1);
        GUARDA(&g_partida_suma, 4);
    } else {
        Juego_PoneValoresIniciales();
        centenas = Tarjeta_LeeCifraSjis(TITULO[16]);
        decenas = Tarjeta_LeeCifraSjis(TITULO[17]);
        unidades = Tarjeta_LeeCifraSjis(TITULO[18]);
        hora1 = Tarjeta_LeeCifraSjis(TITULO[25]);
        hora0 = Tarjeta_LeeCifraSjis(TITULO[26]);
        g_dias = centenas * 100 + decenas * 10 + unidades;
        g_hora = (hora0 + hora1 * 10) * 4;
        if (g_hora < 0x30) {
            g_hora += 0x30;
        } else {
            g_hora -= 0x30;
        }
        CARGA(&g_partida_version_leida, 1);
        if (g_partida_version_leida != g_partida_version) {
            for (;;) {
                Partida_MuestraAviso(AVISO_FALLO, AVISA_EN_MENU);
            }
        }
        g_partida_otra_version = 0;
        PARTIDA(CARGA);
        CARGA(&g_partida_suma, 4);
        g_kain->fichas = g_kain_fichas;
        g_kain->pixeles = g_bufer_pixeles;
        g_opcion_volumen = VOLUMEN_VOCES;
        g_opcion_boton = BOTON_ATAQUE;
        g_veneno_tinte = 0;
        Plano_PoneValoresIniciales();
        g_parpadeo = 0;
        g_botones_elegidos[BOTON_ATAQUE] = g_boton_ataque;
        g_botones_elegidos[BOTON_HECHIZO] = g_boton_hechizo;
        g_botones_elegidos[BOTON_ACCION] = g_boton_accion;
        g_botones_elegidos[BOTON_FORMAS] = g_boton_formas;
    }
    g_volumen_distancia = g_ajustes[VOLUMEN_VOCES] * 163 >> 4;
}

/* Partida_DibujaAviso con el aviso n y la opcion op marcada. */
#define DIBUJA_AVISO(n, op) \
    Partida_DibujaAviso(g_aviso_ancho[n], g_aviso_alto[n], g_aviso_opcion_u[n][op], g_aviso_opcion_v[n][op], \
                  g_aviso_opcion_x[n][op], g_aviso_opcion_y[n][op], g_respuesta_ancho[g_aviso_respuesta[n][op]], \
                  g_respuesta_alto[g_aviso_respuesta[n][op]], g_aviso_x[n], g_aviso_y[n])

/* 0x80063FB4: muestra el aviso n y deja elegir una de sus opciones (abajo o
 * derecha, la siguiente; arriba o izquierda, la anterior; 0x40, aceptar).
 * Devuelve el codigo de la opcion elegida. */
int Partida_PreguntaAviso(int n)
{
    signed char op;
    signed char ant;
    unsigned char hecho;

    ant = -1;
    hecho = 0;
    op = g_aviso_primera[n];
    DIBUJA_AVISO(n, op);
    do {
        Mando_Lee();
        if (PULSADO(PADLright) || PULSADO(PADLdown)) {
            Sonido_TocaLatido();
            if (++op >= g_aviso_opciones[n]) {
                op = 0;
            }
        } else if (PULSADO(PADLleft) || PULSADO(PADLup)) {
            Sonido_TocaLatido();
            if (--op < 0) {
                op = g_aviso_opciones[n] - 1;
            }
        } else if (PULSADO(PADRdown)) {
            hecho = 1;
            Sonido_TocaClic();
        }
        if (ant != op) {
            ant = op;
            DIBUJA_AVISO(n, op);
        }
    } while (hecho == 0);
    D_800A84EC = 0;
    D_800A828C = 0;
    return g_aviso_respuesta[n][op];
}

/* 0x80064644: carga la imagen del aviso n ("ERROR_<n + 1>.TIM") y pregunta con
 * Partida_PreguntaAviso, cuya respuesta devuelve. Con AVISA_EN_MENU la imagen va a (640, 256) de la
 * VRAM; si no, a (896, 0), y al terminar vuelve a cargar lo que habia alli segun g_jefe. Con
 * AVISA_SIN_PREGUNTAR solo espera a que se pulse un boton (el resultado queda sin valor). */
unsigned char Partida_MuestraAviso(int n, unsigned char modo)
{
    char nombre[20] = "ERROR_";
    char ext[5] = ".TIM";
    unsigned char r;

    n++;
    if (n >= 10) {
        nombre[6] = n / 10 + '0';
        nombre[7] = n % 10 + '0';
        memcpy(&nombre[8], ext, 4);
    } else {
        nombre[6] = n + '0';
        memcpy(&nombre[7], ext, 4);
    }
    if (modo != AVISA_EN_MENU) {
        if (g_audio_activo != 0) {
            Audio_Pausa();
        }
        g_poli_aviso.clut = 0x34F0;
        g_poli_aviso.tpage = GetTPage(COLORES_8BITS, MEZCLA_MITAD, 0x380, 0);
        if (modo == AVISA_SIN_PREGUNTAR) {
            Imagen_Carga(&g_imagen_tim, nombre, COLORES_8BITS, MEZCLA_MITAD, 0x380, 0, 0x4A, 0x24, 0x300, 0xD3);
        } else {
            Imagen_Carga(&g_imagen_tim, nombre, COLORES_8BITS, MEZCLA_MITAD, 0x380, 0, 0xC8, 0xC8, 0x300, 0xD3);
        }
    } else {
        g_poli_aviso.clut = 0x3230;
        g_poli_aviso.tpage = GetTPage(COLORES_8BITS, MEZCLA_MITAD, 0x280, 0x100);
        Imagen_Carga(&g_imagen_tim, nombre, COLORES_8BITS, MEZCLA_MITAD, 0x280, 0x100, 0xC8, 0x100, 0x300, 0xC8);
    }
    if (modo == AVISA_SIN_PREGUNTAR) {
        Mando_Lee();
        while (!PULSADO(PAD_SIN_CRUZ)) {
            setUVWH(&g_poli_aviso, 0, 0, 0x49, 0x23);
            setXYWH(&g_poli_aviso, 0x7B, 0x66, 0x4A, 0x24);
            DrawPrim(&g_poli_aviso);
            Pantalla_CambiaBufer();
            Pantalla_CopiaVisible();
            Mando_Lee();
        }
    } else {
        r = Partida_PreguntaAviso(n - 1);
    }
    if (modo != AVISA_EN_MENU) {
        if (g_jefe == JEFE_MALEK) {
            Imagen_Carga(&g_imagen_tim, "MALEKS.TIM", COLORES_8BITS, MEZCLA_SUMA_CUARTO, 0x380, 0, 0x100, 0xC8, 0x300,
                         0xD3);
        } else if (g_jefe == JEFE_NUPRAPTOR) {
            Imagen_Carga(&g_imagen_tim, "NUPPIES.TIM", COLORES_8BITS, MEZCLA_MITAD, 0x380, 0, 0x100, 0xC8, 0x300, 0xD3);
        } else {
            Imagen_Carga(&g_imagen_tim, "POWERUP.TIM", COLORES_8BITS, MEZCLA_MITAD, 0x3C0, 0, 0x80, 0xC8, 0x300, 0xD3);
        }
        if (g_jefe != JEFE_MALEK) {
            Sprite_CargaCartas();
        }
        if (g_audio_activo != 0) {
            Audio_Reanuda();
        }
    }
    return r;
}

/* 0x80064AD8: dibuja la entrada n de la lista de archivos, resaltada si a1 es 0
 * o normal si es 1. Un archivo ocupa los bloques g_archivos_bloque[n] a
 * g_archivos_bloque[n + 1]: el bloque 0 va arriba y los demas en dos columnas de 7. El
 * primero lleva el rotulo (vacio, de otro juego, o los dias y la hora de la
 * partida). La entrada 15 es el boton de abajo a la derecha. */
void Partida_DibujaEntrada(unsigned char n, unsigned char a1)
{
    unsigned char ini, fin;
    unsigned char i;
    int j;
    int c[3];
    int x;
    short y;

    if (n == 15) {
        setUVWH(&g_poli_lista, a1 * 0x38, 0x7E, 0x38, 0x19);
        setXYWH(&g_poli_lista, 0xEC, 0xCA, 0x38, 0x19);
        DrawPrim(&g_poli_lista);
        setRECT(&g_imagen_inicio.rect, 0x140, 0x1CF, 0xEB, 0x21);
        MoveImage(&g_imagen_inicio.rect, g_bufer->draw.clip.x, g_bufer->draw.clip.y + 0xCF);
        DrawSync(0);
        return;
    }
    ini = g_archivos_bloque[n];
    fin = g_archivos_bloque[n + 1];
    for (i = ini; i < fin; i++) {
        if (i < 15) {
            if (i == 0) {
                x = 0x62;
                y = 0x2C;
            } else if (i < 8) {
                x = 0x1F;
                y = (i - 1) * 20 + 0x40;
            } else {
                x = 0xA5;
                y = (i - 8) * 20 + 0x40;
            }
            if (i == ini) {
                if (g_archivos_estado[n] == ARCHIVO_LIBRE) {
                    setUVWH(&g_poli_lista, 0, a1 * 14 + 0x38, 0x7C, 0xE);
                    setXYWH(&g_poli_lista, x, y, 0x7C, 0xE);
                    DrawPrim(&g_poli_lista);
                } else if (g_archivos_estado[n] == ARCHIVO_AJENO) {
                    setUVWH(&g_poli_lista, 0, a1 * 14 + 0x54, 0x7C, 0xE);
                    setXYWH(&g_poli_lista, x, y, 0x7C, 0xE);
                    DrawPrim(&g_poli_lista);
                } else {
                    setUVWH(&g_poli_lista, 0, a1 * 14, 0x7C, 0xE);
                    setXYWH(&g_poli_lista, x, y, 0x7C, 0xE);
                    DrawPrim(&g_poli_lista);
                    c[0] = g_archivos_dias[n] / 100;
                    c[1] = g_archivos_dias[n] % 100 / 10;
                    c[2] = g_archivos_dias[n] % 10;
                    for (j = 0; j < 3; j++) {
                        setUVWH(&g_poli_lista, c[j] * 8, a1 * 14 + 0x1E, 8, 10);
                        setXYWH(&g_poli_lista, x + 5 + j * 8, y + 2, 8, 10);
                        DrawPrim(&g_poli_lista);
                    }
                    c[0] = (g_archivos_hora[n] >> 2) / 10;
                    c[1] = (g_archivos_hora[n] >> 2) % 10;
                    for (j = 0; j < 2; j++) {
                        setUVWH(&g_poli_lista, c[j] * 8, a1 * 14 + 0x1E, 8, 10);
                        setXYWH(&g_poli_lista, x + 0x3E + j * 8, y + 2, 8, 10);
                        DrawPrim(&g_poli_lista);
                    }
                }
            } else if (a1 != 0) {
                setRECT(&g_imagen_inicio.rect, x + 0x140, y + 0x100, 0x7C, 0xE);
                MoveImage(&g_imagen_inicio.rect, x + g_bufer->draw.clip.x, g_bufer->draw.clip.y + y);
                DrawSync(0);
            }
            if (a1 == 0) {
                setUVWH(&g_poli_lista, 0, 0x70, 0x7C, 0xE);
                setXYWH(&g_poli_lista, x, y, 0x7C, 0xE);
                DrawPrim(&g_poli_lista);
            }
        }
    }
    setRECT(&g_imagen_inicio.rect, 0x140, 0x1CF, 0xEB, 0x21);
    MoveImage(&g_imagen_inicio.rect, g_bufer->draw.clip.x, g_bufer->draw.clip.y + 0xCF);
    DrawSync(0);
    if (g_archivos_estado[n] != ARCHIVO_LIBRE && g_partida_hecho != HECHO_GUARDADA && g_partida_eligiendo != 0) {
        Partida_EscribeNombre(n);
    }
}

/* 0x80065298: mueve el cursor por la lista de archivos de la tarjeta y deja en *n el elegido, o
 * 0xFF si es el boton de abajo (15). Con ENTRADA_GUARDAR valen las partidas del juego y el primer
 * hueco libre; con ENTRADA_CARGAR, solo las partidas; con ENTRADA_BORRAR, cualquier archivo. El
 * bloque 0 va arriba y los demas en dos columnas (Partida_DibujaEntrada): arriba y abajo recorren
 * una columna; izquierda y derecha cambian de columna. El cursor sigue saltando bloques hasta dar
 * con otro archivo que valga, el bloque 0 o el boton; si acaba en uno que no vale, vuelve a donde
 * estaba. */
void Partida_EligeEntrada(unsigned char *n, unsigned char modo)
{
    unsigned char hecho = 0;
    unsigned char libre = 0xFF;
    unsigned char k = 0;
    unsigned char j;
    unsigned char tam;
    signed char i;

    g_partida_eligiendo = 1;
    g_cursor_bloque = -1;
    g_cursor_antes = -1;
    g_cursor_archivo = -1;
    g_cursor_dibujado = -1;
    g_cursor_inicio = 0;
    for (i = 14; i >= 0; i--) {
        if (modo == ENTRADA_GUARDAR) {
            if (g_archivos_estado[i] == ARCHIVO_LIBRE
                && ((i > 0 && g_archivos_estado[i - 1] != ARCHIVO_LIBRE) || i == 0)) {
                libre = i;
                g_cursor_archivo = libre;
                g_cursor_bloque = g_archivos_bloque[i];
            } else if (g_archivos_estado[i] == ARCHIVO_NUESTRO) {
                g_cursor_bloque = g_archivos_bloque[i];
                g_cursor_archivo = i;
            }
        } else if (modo == ENTRADA_CARGAR && g_archivos_estado[i] == ARCHIVO_NUESTRO) {
            g_cursor_bloque = g_archivos_bloque[i];
            g_cursor_archivo = i;
        } else if (modo == ENTRADA_BORRAR && g_archivos_estado[i] != ARCHIVO_LIBRE) {
            g_cursor_bloque = g_archivos_bloque[i];
            g_cursor_archivo = i;
        }
    }
    if (g_cursor_bloque < 8) {
        g_cursor_columna = 0;
    } else {
        g_cursor_columna = 1;
    }
    for (i = 0; i < 15; i++) {
        if (g_archivos_estado[i] == ARCHIVO_LIBRE && i != libre) {
            g_bloques_archivo[k] = 15;
            k++;
        } else {
            tam = g_archivos_bloque[i + 1] - g_archivos_bloque[i];
            for (j = 0; j < tam; j++) {
                g_bloques_archivo[k] = i;
                k++;
            }
        }
    }
    g_bloques_archivo[15] = 15;
    do {
        Mando_Lee();
        g_cursor_inicio = g_cursor_archivo;
        if (PULSADO(PADLup)) {
            g_cursor_antes = g_cursor_archivo;
            if (g_cursor_bloque != 0 && g_cursor_bloque != 15) {
                if (g_cursor_bloque < 8) {
                    g_cursor_columna = 0;
                } else {
                    g_cursor_columna = 1;
                }
            }
            if (g_cursor_bloque == 15) {
                g_cursor_bloque = g_columna_ultimo[g_cursor_columna];
                g_cursor_archivo = g_bloques_archivo[g_cursor_bloque];
            } else {
                g_cursor_bloque--;
                if (g_cursor_bloque < 0) {
                    g_cursor_archivo = g_cursor_bloque = 15;
                } else {
                    g_cursor_archivo = g_bloques_archivo[g_cursor_bloque];
                }
                if (g_cursor_bloque < g_columna_primero[g_cursor_columna]) {
                    g_cursor_bloque = g_cursor_archivo = 0;
                }
            }
            if (modo == ENTRADA_GUARDAR) {
                while (g_cursor_bloque != 15
                       && (g_cursor_antes == g_cursor_archivo || g_archivos_estado[g_cursor_archivo] == ARCHIVO_AJENO
                           || (g_archivos_estado[g_cursor_archivo] == ARCHIVO_LIBRE && g_cursor_archivo != libre))) {
                    g_cursor_antes = g_cursor_archivo;
                    g_cursor_bloque--;
                    g_cursor_archivo = g_bloques_archivo[g_cursor_bloque];
                    if (g_cursor_bloque < 0) {
                        g_cursor_bloque = g_cursor_archivo = 15;
                    } else if (g_cursor_bloque < g_columna_primero[g_cursor_columna]) {
                        g_cursor_archivo = g_cursor_bloque = 0;
                    }
                }
            } else if (modo == ENTRADA_CARGAR) {
                while (g_cursor_bloque != 15
                       && (g_cursor_antes == g_cursor_archivo
                           || g_archivos_estado[g_cursor_archivo] != ARCHIVO_NUESTRO)) {
                    g_cursor_antes = g_cursor_archivo;
                    g_cursor_bloque--;
                    g_cursor_archivo = g_bloques_archivo[g_cursor_bloque];
                    if (g_cursor_bloque < 0) {
                        g_cursor_bloque = g_cursor_archivo = 15;
                    } else if (g_cursor_bloque < g_columna_primero[g_cursor_columna]) {
                        g_cursor_archivo = g_cursor_bloque = 0;
                    }
                }
            } else {
                while (g_cursor_bloque != 15
                       && (g_cursor_antes == g_cursor_archivo
                           || g_archivos_estado[g_cursor_archivo] == ARCHIVO_LIBRE)) {
                    g_cursor_antes = g_cursor_archivo;
                    g_cursor_bloque--;
                    g_cursor_archivo = g_bloques_archivo[g_cursor_bloque];
                    if (g_cursor_bloque < 0) {
                        g_cursor_bloque = g_cursor_archivo = 15;
                    } else if (g_cursor_bloque < g_columna_primero[g_cursor_columna]) {
                        g_cursor_archivo = g_cursor_bloque = 0;
                    }
                }
            }
        } else if (PULSADO(PADLdown)) {
            g_cursor_antes = g_cursor_archivo;
            if (g_cursor_bloque != 0 && g_cursor_bloque != 15) {
                if (g_cursor_bloque < 8) {
                    g_cursor_columna = 0;
                } else {
                    g_cursor_columna = 1;
                }
            }
            if (g_cursor_bloque == 15) {
                g_cursor_bloque = g_columna_primero[g_cursor_columna];
                g_cursor_archivo = g_bloques_archivo[g_cursor_bloque];
            } else {
                g_cursor_bloque++;
                g_cursor_archivo = g_bloques_archivo[g_cursor_bloque];
                if (g_cursor_bloque > g_columna_ultimo[g_cursor_columna]) {
                    g_cursor_bloque = g_cursor_archivo = 15;
                }
            }
            if (modo == ENTRADA_GUARDAR) {
                while (g_cursor_bloque != 15
                       && (g_cursor_antes == g_cursor_archivo || g_archivos_estado[g_cursor_archivo] == ARCHIVO_AJENO
                           || (g_archivos_estado[g_cursor_archivo] == ARCHIVO_LIBRE && g_cursor_archivo != libre))) {
                    g_cursor_antes = g_cursor_archivo;
                    g_cursor_bloque++;
                    g_cursor_archivo = g_bloques_archivo[g_cursor_bloque];
                    if (g_cursor_bloque > g_columna_ultimo[g_cursor_columna]) {
                        g_cursor_bloque = g_cursor_archivo = 15;
                    }
                }
            } else if (modo == ENTRADA_CARGAR) {
                while (g_cursor_bloque != 15
                       && (g_cursor_antes == g_cursor_archivo
                           || g_archivos_estado[g_cursor_archivo] != ARCHIVO_NUESTRO)) {
                    g_cursor_antes = g_cursor_archivo;
                    g_cursor_bloque++;
                    g_cursor_archivo = g_bloques_archivo[g_cursor_bloque];
                    if (g_cursor_bloque > g_columna_ultimo[g_cursor_columna]) {
                        g_cursor_bloque = g_cursor_archivo = 15;
                    }
                }
            } else {
                while (g_cursor_antes == g_cursor_archivo
                       || (g_cursor_bloque != 15 && g_archivos_estado[g_cursor_archivo] == ARCHIVO_LIBRE)) {
                    g_cursor_antes = g_cursor_archivo;
                    g_cursor_bloque++;
                    g_cursor_archivo = g_bloques_archivo[g_cursor_bloque];
                    if (g_cursor_bloque > g_columna_ultimo[g_cursor_columna]) {
                        g_cursor_bloque = g_cursor_archivo = 15;
                    }
                }
            }
        } else if (PULSADO(PADLright)) {
            g_cursor_antes = g_cursor_archivo;
            if (g_cursor_bloque != 0) {
                if (g_cursor_bloque < 8 && g_cursor_bloque != 15) {
                    g_cursor_columna = 0;
                } else {
                    g_cursor_columna = 1;
                }
            }
            if (g_cursor_columna == 0 || g_cursor_bloque == 0 || g_cursor_bloque == 15) {
                if (g_cursor_bloque != 15) {
                    if (g_cursor_bloque == 0) {
                        g_cursor_bloque = g_columna_primero[1];
                        g_cursor_archivo = g_bloques_archivo[g_cursor_bloque];
                    } else {
                        g_cursor_bloque += 7;
                        g_cursor_archivo = g_bloques_archivo[g_cursor_bloque];
                    }
                } else {
                    g_cursor_bloque = g_columna_ultimo[1];
                    g_cursor_archivo = g_bloques_archivo[g_cursor_bloque];
                }
                if (modo == ENTRADA_GUARDAR) {
                    while (g_cursor_bloque != 0
                           && (g_cursor_antes == g_cursor_archivo
                               || g_archivos_estado[g_cursor_archivo] == ARCHIVO_AJENO
                               || (g_archivos_estado[g_cursor_archivo] == ARCHIVO_LIBRE
                                   && g_cursor_archivo != libre))) {
                        g_cursor_antes = g_cursor_archivo;
                        g_cursor_bloque--;
                        g_cursor_archivo = g_bloques_archivo[g_cursor_bloque];
                        if (g_cursor_bloque < g_columna_primero[1]) {
                            g_cursor_archivo = g_cursor_bloque = 0;
                        }
                    }
                } else if (modo == ENTRADA_CARGAR) {
                    while (g_cursor_bloque != 0
                           && (g_cursor_antes == g_cursor_archivo
                               || g_archivos_estado[g_cursor_archivo] != ARCHIVO_NUESTRO)) {
                        g_cursor_antes = g_cursor_archivo;
                        g_cursor_bloque--;
                        g_cursor_archivo = g_bloques_archivo[g_cursor_bloque];
                        if (g_cursor_bloque < g_columna_primero[1]) {
                            g_cursor_archivo = g_cursor_bloque = 0;
                        }
                    }
                } else {
                    while (g_cursor_bloque != 0
                           && (g_cursor_antes == g_cursor_archivo
                               || g_archivos_estado[g_cursor_archivo] == ARCHIVO_LIBRE)) {
                        g_cursor_antes = g_cursor_archivo;
                        g_cursor_bloque--;
                        g_cursor_archivo = g_bloques_archivo[g_cursor_bloque];
                        if (g_cursor_bloque < g_columna_primero[1]) {
                            g_cursor_archivo = g_cursor_bloque = 0;
                        }
                    }
                }
            }
        } else if (PULSADO(PADLleft)) {
            g_cursor_antes = g_cursor_archivo;
            if (g_cursor_bloque != 0) {
                if (g_cursor_bloque < 8 || g_cursor_bloque == 15) {
                    g_cursor_columna = 0;
                } else {
                    g_cursor_columna = 1;
                }
            }
            if (g_cursor_columna != 0 || g_cursor_bloque == 0 || g_cursor_bloque == 15) {
                if (g_cursor_bloque != 15) {
                    if (g_cursor_bloque == 0) {
                        g_cursor_bloque = g_columna_primero[0];
                        g_cursor_archivo = g_bloques_archivo[g_cursor_bloque];
                    } else {
                        g_cursor_bloque -= 7;
                        g_cursor_archivo = g_bloques_archivo[g_cursor_bloque];
                    }
                } else {
                    g_cursor_bloque = g_columna_ultimo[0];
                    g_cursor_archivo = g_bloques_archivo[g_cursor_bloque];
                }
                if (modo == ENTRADA_GUARDAR) {
                    while (g_cursor_bloque != 0
                           && (g_cursor_antes == g_cursor_archivo
                               || g_archivos_estado[g_cursor_archivo] == ARCHIVO_AJENO
                               || (g_archivos_estado[g_cursor_archivo] == ARCHIVO_LIBRE
                                   && g_cursor_archivo != libre))) {
                        g_cursor_antes = g_cursor_archivo;
                        g_cursor_bloque--;
                        g_cursor_archivo = g_bloques_archivo[g_cursor_bloque];
                        if (g_cursor_bloque < g_columna_primero[0]) {
                            g_cursor_archivo = g_cursor_bloque = 0;
                        }
                    }
                } else if (modo == ENTRADA_CARGAR) {
                    while (g_cursor_bloque != 0
                           && (g_cursor_antes == g_cursor_archivo
                               || g_archivos_estado[g_cursor_archivo] != ARCHIVO_NUESTRO)) {
                        g_cursor_antes = g_cursor_archivo;
                        g_cursor_bloque--;
                        g_cursor_archivo = g_bloques_archivo[g_cursor_bloque];
                        if (g_cursor_bloque < g_columna_primero[0]) {
                            g_cursor_archivo = g_cursor_bloque = 0;
                        }
                    }
                } else {
                    while (g_cursor_bloque != 0
                           && (g_cursor_antes == g_cursor_archivo
                               || g_archivos_estado[g_cursor_archivo] == ARCHIVO_LIBRE)) {
                        g_cursor_antes = g_cursor_archivo;
                        g_cursor_bloque--;
                        g_cursor_archivo = g_bloques_archivo[g_cursor_bloque];
                        if (g_cursor_bloque < g_columna_primero[0]) {
                            g_cursor_archivo = g_cursor_bloque = 0;
                        }
                    }
                }
            }
        }
        if (modo == ENTRADA_GUARDAR) {
            if (g_cursor_archivo != 15
                && (g_archivos_estado[g_cursor_archivo] == ARCHIVO_AJENO
                    || (g_archivos_estado[g_cursor_archivo] == ARCHIVO_LIBRE && g_cursor_archivo != libre))) {
                g_cursor_archivo = g_cursor_inicio;
                g_cursor_bloque = g_archivos_bloque[g_cursor_archivo];
            }
        } else if (modo == ENTRADA_CARGAR) {
            if (g_cursor_archivo != 15 && g_archivos_estado[g_cursor_archivo] != ARCHIVO_NUESTRO) {
                g_cursor_archivo = g_cursor_inicio;
                g_cursor_bloque = g_archivos_bloque[g_cursor_archivo];
            }
        } else {
            if (g_cursor_archivo != 15 && g_archivos_estado[g_cursor_archivo] == ARCHIVO_LIBRE) {
                g_cursor_archivo = g_cursor_inicio;
                g_cursor_bloque = g_archivos_bloque[g_cursor_archivo];
            }
        }
        if (PULSADO(PADRdown)) {
            if (g_cursor_archivo == 15) {
                *n = 0xFF;
            } else {
                *n = g_cursor_archivo;
            }
            hecho = 1;
            Sonido_TocaClic();
        }
        if (g_cursor_dibujado != g_cursor_archivo) {
            if (g_cursor_dibujado != -1) {
                Partida_DibujaEntrada(g_cursor_dibujado, 1);
                Sonido_TocaLatido();
            }
            Partida_DibujaEntrada(g_cursor_archivo, 0);
            g_cursor_dibujado = g_cursor_archivo;
            Pantalla_CambiaBufer();
            Pantalla_CopiaVisible();
        }
    } while (hecho == 0);
    g_partida_eligiendo = 0;
}

/* 0x80066340: mira las dos tarjetas (Tarjeta_PideEstado) y deja en g_ranura la ranura que se usa
 * (1, 2 o 0 si ninguna); si estan las dos, pregunta (AVISO_RANURA). Repite hasta 6 veces las
 * lecturas que fallan y ofrece dar formato (AVISO_SIN_FORMATO y AVISO_FORMATO, Tarjeta_Formatea).
 * Con PARA_ELEGIR dibuja mientras CARTEL_MIRANDO; con PARA_GUARDAR o PARA_CARGAR, al final
 * CARTEL_GUARDANDO o CARTEL_CARGANDO. Devuelve 0 si se cancela; *r = 1 pide volver a empezar. */
unsigned char Partida_EligeTarjeta(unsigned char *r, unsigned char modo)
{
    unsigned char ok = 0xFF;
    unsigned char repite = 0;
    unsigned char texto[3] = { CARTEL_MIRANDO, CARTEL_GUARDANDO, CARTEL_CARGANDO };
    int intentos = 0;
    int fallos = 0;
    int puerto;

    do {
        if (modo == PARA_ELEGIR && intentos == 0 && fallos == 0) {
            Partida_DibujaFondo();
            Partida_DibujaCartel(texto[0]);
            Pantalla_CambiaBufer();
            Pantalla_CopiaVisible();
        }
        Tarjeta_ActivaEventos();
        g_tarjeta1 = Tarjeta_PideEstado(0);
        g_tarjeta2 = Tarjeta_PideEstado(0x10);
        Tarjeta_DesactivaEventos();
        if (g_tarjeta1 == TARJETA_NUEVA || g_tarjeta2 == TARJETA_NUEVA) {
            if (modo != PARA_ELEGIR) {
                *r = 1;
            } else {
                fallos++;
                if (fallos != 6) {
                    *r = 0;
                    repite = 1;
                } else {
                    *r = 1;
                }
            }
        } else {
            repite = 0;
            *r = 0;
            if (intentos == 0) {
                if (g_tarjeta1 == TARJETA_FALLA) {
                    if (g_tarjeta2 == TARJETA_FALLA) {
                        g_ranura = 0;
                    } else {
                        g_ranura = 2;
                    }
                } else if (modo == PARA_ELEGIR) {
                    if (g_tarjeta2 == TARJETA_FALLA
                        || (ok = Partida_MuestraAviso(AVISO_RANURA, AVISA_EN_MENU)) == RESPUESTA_RANURA1) {
                        g_ranura = 1;
                    } else if (ok == RESPUESTA_RANURA2) {
                        g_ranura = 2;
                    } else {
                        g_ranura = 0;
                    }
                }
            }
            if ((g_tarjeta1 == TARJETA_SIN_FORMATO && g_ranura == 1)
                || (g_tarjeta2 == TARJETA_SIN_FORMATO && g_ranura == 2)) {
                intentos++;
                if (intentos != 6) {
                    *r = 0;
                    repite = 1;
                } else {
                    intentos = 0;
                }
            } else {
                intentos = 0;
            }
            if (intentos == 0) {
                if ((g_tarjeta1 == TARJETA_SIN_FORMATO && g_ranura == 1)
                    || (g_tarjeta2 == TARJETA_SIN_FORMATO && g_ranura == 2)) {
                    if (Partida_MuestraAviso(AVISO_SIN_FORMATO, AVISA_EN_MENU) == RESPUESTA_SI) {
                        ok = Partida_MuestraAviso(AVISO_FORMATO, AVISA_EN_MENU);
                        if (ok == RESPUESTA_SI) {
                            puerto = g_ranura != 1;
                            Partida_DibujaFondo();
                            Partida_DibujaCartel(CARTEL_FORMATO);
                            Pantalla_CambiaBufer();
                            Pantalla_CopiaVisible();
                            if (Tarjeta_Formatea(puerto) == TARJETA_FALLA) {
                                ok = Partida_MuestraAviso(AVISO_FALLO, AVISA_EN_MENU);
                            }
                            repite = 1;
                        } else {
                            ok = RESPUESTA_CANCELAR;
                        }
                    } else {
                        ok = RESPUESTA_CANCELAR;
                    }
                }
            }
            if (repite == 0) {
                if (g_ranura == 0) {
                    if (ok != RESPUESTA_CANCELAR) {
                        ok = Partida_MuestraAviso(AVISO_SIN_TARJETA, AVISA_EN_MENU);
                        if (ok != RESPUESTA_CANCELAR) {
                            *r = 1;
                        }
                    }
                }
            }
        }
    } while ((g_ranura == 0 || repite != 0) && ok != RESPUESTA_CANCELAR && *r == 0);
    if (ok != RESPUESTA_CANCELAR && *r == 0 && modo != PARA_ELEGIR && modo < PARA_BORRAR) {
        Partida_DibujaCartel(texto[modo]);
        Pantalla_CambiaBufer();
        Pantalla_CopiaVisible();
    }
    return ok;
}

/* 0x80066780: lee la lista de archivos de la tarjeta, la dibuja y deja elegir uno (*n, con
 * Partida_EligeEntrada). De los archivos del juego ("BASLUS-00027LOK") saca los dias y la hora del
 * titulo; de los demas, los bloques que ocupan. Al cargar avisa si no hay partidas
 * (AVISO_SIN_PARTIDAS); al guardar, si no queda sitio (AVISO_LLENA), y entonces deja borrar un
 * archivo (Partida_Reemplaza). Devuelve 0 si se cancela. */
unsigned char Partida_EligeArchivo(unsigned char *n, unsigned char cargar)
{
    char nombre[64];
    unsigned char r;
    signed char r2;
    unsigned char fin = 0;
    unsigned char hay = 0;
    unsigned char repite = 0;
    unsigned char ok;
    unsigned char vacia;
    unsigned char esta;
    char *s;
    int ultimo;
    int otros;
    int i;
    long fd;
    unsigned short *p;

    do {
        repite = 0;
        *n = 0;
        ok = Partida_EligeTarjeta(&r, PARA_ELEGIR);
        if (ok != RESPUESTA_CANCELAR && g_ranura != 0) {
            memset(g_archivos_propios, 0, 15);
            vacia = Tarjeta_ListaArchivos();
            if (cargar != ENTRADA_GUARDAR) {
                if (vacia == 0) {
                    esta = 0;
                    for (i = 0; i < g_num_archivos; i++) {
                        if (g_archivos_estado[i] != ARCHIVO_LIBRE
                            && strncmp(&g_archivos[i * 20], "BASLUS-00027LOK", 15) == 0) {
                            esta = 1;
                            break;
                        }
                    }
                    if (esta == 0) {
                        vacia = 1;
                    }
                }
                if (vacia != 0) {
                    ok = Partida_MuestraAviso(AVISO_SIN_PARTIDAS, AVISA_EN_MENU);
                    if (ok == RESPUESTA_CANCELAR) {
                        fin = 1;
                    } else {
                        repite = 1;
                    }
                }
            }
            if (repite == 0 && fin == 0) {
                s = g_partida_nombre2;
                ultimo = g_num_archivos - 1;
                otros = 0;
                if (g_ranura == 1) {
                    s = g_partida_nombre1;
                }
                Partida_DibujaFondo();
                i = 0;
                do {
                    if (g_archivos_estado[i] == ARCHIVO_LIBRE) {
                        Partida_DibujaEntrada(i, 1);
                    } else {
                        if (strncmp(&g_archivos[i * 20], "BASLUS-00027LOK", 15) == 0) {
                            s[20] = g_archivos[i * 20 + 15];
                            s[21] = g_archivos[i * 20 + 16];
                            s[22] = g_archivos[i * 20 + 17];
                            s[23] = g_archivos[i * 20 + 18];
                            s[24] = g_archivos[i * 20 + 19];
                            g_archivos_propios[i] = 1;
                            g_partida_solo_cabecera = 1;
                            Partida_Lee(0);
                            g_partida_solo_cabecera = 0;
                            p = (unsigned short *)g_partida;
                            g_archivos_dias[i] = Tarjeta_LeeCifraSjis(p[18]) * 100 + Tarjeta_LeeCifraSjis(p[19]) * 10
                                            + Tarjeta_LeeCifraSjis(p[20]);
                            g_archivos_hora[i] = (Tarjeta_LeeCifraSjis(p[27]) * 10 + Tarjeta_LeeCifraSjis(p[28])) << 2;
                            Partida_LeeNombre(i);
                            if (g_archivos_hora[i] <= 0x60) {
                                hay = 1;
                            } else {
                                g_archivos_estado[i] = ARCHIVO_AJENO;
                            }
                            Partida_DibujaEntrada(i, 1);
                        } else {
                            if (g_ranura == 1) {
                                strcpy(nombre, "bu00:");
                            } else {
                                strcpy(nombre, "bu10:");
                            }
                            strncat(nombre, &g_archivos[i * 20], 20);
                            g_archivos_estado[i] = ARCHIVO_AJENO;
                            Partida_DibujaEntrada(i, 1);
                            fd = open(nombre, O_RDONLY);
                            if (fd != -1) {
                                if (read(fd, g_partida, 0x80) == 0x80) {
                                    Partida_LeeNombre(i);
                                    otros += (g_archivos_bloque[i + 1] - g_archivos_bloque[i]) - 1;
                                }
                                close(fd);
                            }
                        }
                    }
                    i++;
                    if (i >= g_num_archivos && i + otros < 15) {
                        g_num_archivos += 15 - otros - i;
                    }
                } while (i < g_num_archivos);
                if (cargar != ENTRADA_GUARDAR && ok != RESPUESTA_CANCELAR && hay == 0 && g_ranura != 0) {
                    ok = Partida_MuestraAviso(AVISO_SIN_PARTIDAS, AVISA_EN_MENU);
                    if (ok == RESPUESTA_CANCELAR) {
                        fin = 1;
                    }
                } else if (cargar != ENTRADA_GUARDAR) {
                    fin = 1;
                } else if (g_ranura != 0) {
                    if (otros + ultimo == 14) {
                        ok = Partida_MuestraAviso(AVISO_LLENA, AVISA_EN_MENU);
                        if (ok == RESPUESTA_CANCELAR) {
                            fin = 1;
                        } else if (ok == RESPUESTA_BORRAR && (Partida_EligeTarjeta(&r2, PARA_BORRAR), r2 == 0)) {
                            r2 = Partida_Reemplaza(n);
                            if (r2 == 0) {
                                ok = Partida_MuestraAviso(AVISO_FALLO, AVISA_EN_MENU);
                                if (ok == RESPUESTA_REPETIR) {
                                    ok = RESPUESTA_CANCELAR;
                                    *n = 0xFF;
                                }
                                fin = 1;
                            } else {
                                ok = RESPUESTA_CANCELAR;
                                *n = 0xFF;
                                fin = 1;
                            }
                        } else {
                            ok = RESPUESTA_CANCELAR;
                            *n = 0xFF;
                            fin = 1;
                        }
                    } else {
                        fin = 1;
                    }
                } else {
                    fin = 1;
                }
                Pantalla_CambiaBufer();
                Pantalla_CopiaVisible();
            }
        }
    } while (fin == 0 && ok != RESPUESTA_CANCELAR);
    if (ok != RESPUESTA_CANCELAR) {
        Partida_EligeEntrada(n, cargar);
        if (*n == 0xFF) {
            *n = 0;
            ok = RESPUESTA_CANCELAR;
        } else if (g_archivos_estado[*n] == ARCHIVO_LIBRE) {
            g_num_archivos++;
        }
    }
    return ok;
}

/* 0x80066E44: dibuja el cartel n de WAITING.TIM en el centro de la pantalla. */
void Partida_DibujaCartel(unsigned char n)
{
    short w[7] = { 200, 200, 89, 89, 89, 131, 131 };
    short h[7] = { 38, 38, 38, 38, 38, 38, 38 };
    short u[7] = { 0, 0, 0, 0, 0, 89, 89 };
    short v[7] = { 0, 38, 76, 114, 152, 76, 114 };
    short ancho;
    short alto;

    ancho = w[n];
    alto = h[n];
    setUVWH(&g_poli_cartel, u[n], v[n], ancho, alto);
    setXYWH(&g_poli_cartel, 160 - (ancho >> 1), 119 - (alto >> 1), ancho, alto);
    DrawPrim(&g_poli_cartel);
}

/* 0x80067078: copia la zona (320, 256), 320x240 de la VRAM a la esquina del
 * entorno de dibujo actual y dibuja encima el POLY_FT4 g_poli_lista en
 * (236, 202)-(292, 227), con la textura (56, 126)-(112, 151). */
void Partida_DibujaFondo(void)
{
    g_imagen_inicio.rect.x = 320;
    g_imagen_inicio.rect.y = 256;
    g_imagen_inicio.rect.w = 320;
    g_imagen_inicio.rect.h = 240;
    MoveImage(&g_imagen_inicio.rect, g_bufer->draw.clip.x, g_bufer->draw.clip.y);
    DrawSync(0);
    setUV4(&g_poli_lista, 0x38, 0x7E, 0x70, 0x7E, 0x38, 0x97, 0x70, 0x97);
    setXY4(&g_poli_lista, 0xEC, 0xCA, 0x124, 0xCA, 0xEC, 0xE3, 0x124, 0xE3);
    DrawPrim(&g_poli_lista);
}

/* 0x80067190: dibuja el menu entero: el fondo (NEWLOAD.TIM, NEWDEL.TIM o
 * NEWSAVE.TIM) y, si g_partida_hecho no es 0, la lista de archivos y el cartel de
 * partida guardada o cargada. Con esperar != 0 lo deja 120 cuadros. */
void Partida_DibujaMenu(unsigned char n, unsigned char esperar)
{
    int i;
    int espera;

    g_imagen_inicio.pixeles = (unsigned long *)g_bufer_pixeles;
    if (g_menu_carga) {
        Imagen_Lee(&g_imagen_inicio, "NEWLOAD.TIM");
    } else if (g_partida_borrando) {
        Imagen_Lee(&g_imagen_inicio, "NEWDEL.TIM");
    } else if (g_menu_guarda) {
        Imagen_Lee(&g_imagen_inicio, "NEWSAVE.TIM");
    }
    g_imagen_inicio.rect.x = 320;
    g_imagen_inicio.rect.y = 256;
    g_imagen_inicio.rect.w = 320;
    g_imagen_inicio.rect.h = 240;
    LoadImage(&g_imagen_inicio.rect, g_imagen_inicio.pixeles);
    DrawSync(0);
    MoveImage(&g_imagen_inicio.rect, g_bufer->draw.clip.x, g_bufer->draw.clip.y);
    DrawSync(0);
    g_carga_animada = 0;
    setUV4(&g_poli_lista, 0x38, 0x7E, 0x70, 0x7E, 0x38, 0x97, 0x70, 0x97);
    setXY4(&g_poli_lista, 0xEC, 0xCA, 0x124, 0xCA, 0xEC, 0xE3, 0x124, 0xE3);
    DrawPrim(&g_poli_lista);
    if (g_partida_hecho != HECHO_NADA) {
        espera = 0;
        if (g_partida_hecho == HECHO_GUARDADA) {
            g_archivos_dias[n] = g_dias;
            g_archivos_hora[n] = g_partida_hora;
            g_archivos_estado[n] = ARCHIVO_NUESTRO;
        }
        for (i = 0; i < 15; i++) {
            if (i >= g_num_archivos) {
                g_archivos_estado[i] = ARCHIVO_LIBRE;
            }
            Partida_DibujaEntrada(i, 1);
        }
        if (g_partida_hecho == HECHO_GUARDADA) {
            Partida_DibujaCartel(CARTEL_GUARDADA);
        } else if (g_partida_hecho == HECHO_CARGADA) {
            Partida_DibujaCartel(CARTEL_CARGADA);
        }
        Pantalla_CambiaBufer();
        Pantalla_CopiaVisible();
        if (esperar) {
            while (espera++ < 120) {
                VSync(0);
            }
        }
        if (g_partida_hecho == HECHO_LISTA_SOLA) {
            g_partida_hecho = HECHO_NADA;
        }
    } else {
        Pantalla_CambiaBufer();
        Pantalla_CopiaVisible();
    }
}

/* 0x8006749C: deja elegir un archivo (*n) y, si se confirma (AVISO_REEMPLAZAR), lo borra de la
 * tarjeta y guarda la partida en su lugar; si el borrado ocupaba mas bloques, corre los siguientes
 * en la lista. Devuelve 0 si falla. */
signed char Partida_Reemplaza(unsigned char *n)
{
    char nombre[64];
    unsigned char r;
    signed char ret;
    int huecos;
    int i;
    int ultimo;
    signed char hora;

    huecos = 0;
    g_partida_borrando = 1;
    g_partida_hecho = HECHO_LISTA;
    Partida_DibujaMenu(*n, 0);
    Partida_EligeEntrada(n, ENTRADA_BORRAR);
    if (*n == 0xFF) {
        ret = 1;
        g_partida_hecho = HECHO_NADA;
        g_partida_guardada = 1;
    } else {
        Partida_EligeTarjeta(&r, PARA_BORRAR);
        if (r == 0 && (ret = Partida_MuestraAviso(AVISO_REEMPLAZAR, AVISA_EN_MENU)) != RESPUESTA_NO
            && (Partida_EligeTarjeta(&r, PARA_BORRAR), r == 0)) {
            if (g_ranura == 1) {
                strcpy(nombre, "bu00:");
            } else {
                strcpy(nombre, "bu10:");
            }
            strncat(nombre, &g_archivos[*n * 20], 20);
            ret = delete(nombre);
            if (ret != 0) {
                Partida_DibujaMenu(*n, 0);
                Partida_DibujaCartel(CARTEL_GUARDANDO);
                Pantalla_CambiaBufer();
                Pantalla_CopiaVisible();
                g_archivos_propios[*n] = 1;
                Partida_EligeNombre();
                Partida_Copia(0);
                ret = Partida_Escribe();
                if (ret != 0) {
                    g_partida_guardada = 1;
                    ultimo = g_num_archivos - 1;
                    if (*n != ultimo) {
                        huecos = g_archivos_bloque[*n + 1] - g_archivos_bloque[*n];
                    }
                    if (huecos >= 2 && ultimo + huecos < 17) {
                        hora = g_hora;
                        for (i = *n + 1; i < ultimo + huecos; i++) {
                            g_archivos_bloque[i] -= huecos - 1;
                        }
                        if (hora < 48) {
                            hora += 48;
                        } else {
                            hora -= 48;
                        }
                        g_archivos_estado[*n] = ARCHIVO_NUESTRO;
                        g_archivos_dias[*n] = g_dias;
                        g_archivos_hora[*n] = hora;
                        Partida_DibujaMenu(*n, 1);
                    }
                } else {
                    g_partida_hecho = HECHO_NADA;
                }
            } else {
                g_partida_hecho = HECHO_NADA;
            }
        } else {
            ret = 1;
            g_partida_hecho = HECHO_NADA;
        }
    }
    g_partida_borrando = 0;
    return ret;
}

/* 0x8006777C: menu de guardar la partida. Tras AVISO_GUARDAR, elige la tarjeta y la entrada
 * (Partida_EligeArchivo), confirma si ya hay una partida (AVISO_REEMPLAZAR), prepara los datos
 * (Partida_Copia(0)) y los escribe (Partida_Escribe). Al salir restablece el juego y deja al
 * jugador una casilla mas abajo. */
void Partida_MenuGuarda(void)
{
    unsigned char n;
    unsigned char r;
    unsigned char fin = 0;
    unsigned char ok;
    char *s;

    if (g_audio_activo != 0) {
        Audio_Pausa();
    }
    Particula_QuitaTodas();
    memset(g_partidas_nombre, 0, 0x1FE);
    g_partida_hecho = HECHO_NADA;
    g_vuelve_de = VUELVE_MENU;
    D_800A82C4 = 0;
    g_menu_guarda = 1;
    g_menu_carga = 0;
    g_partida_eligiendo = 0;
    g_partida_guardada = 0;
    Partida_DibujaFranja();
    Imagen_Carga(&g_imagen_tim, "SLOTSTUF.TIM", COLORES_8BITS, MEZCLA_MITAD, 0x300, 0x100, 0x80, 0x100, 0x300, 0xC9);
    Imagen_Carga(&g_imagen_tim, "WAITING.TIM", COLORES_8BITS, MEZCLA_MITAD, 0x340, 0x100, 0xDC, 0xC8, 0x300, 0xCA);
    if (Partida_MuestraAviso(AVISO_GUARDAR, AVISA_EN_MENU) == RESPUESTA_SI) {
        do {
            do {
                r = 0;
                Partida_DibujaMenu(n, 1);
                if (g_partida_hecho != HECHO_NADA) {
                    ok = RESPUESTA_CANCELAR;
                    n = 0;
                } else {
                    g_tarjeta1 = TARJETA_SIN_MIRAR;
                    g_tarjeta2 = TARJETA_SIN_MIRAR;
                    ok = Partida_EligeArchivo(&n, ENTRADA_GUARDAR);
                    if (g_partida_guardada != 0) {
                        break;
                    }
                    if (ok != RESPUESTA_CANCELAR) {
                        if (g_archivos_estado[n] == ARCHIVO_NUESTRO) {
                            ok = Partida_MuestraAviso(AVISO_REEMPLAZAR, AVISA_EN_MENU);
                            if (ok == RESPUESTA_NO) {
                                r = 1;
                            } else {
                                g_partida_hecho = HECHO_LISTA;
                                Partida_DibujaMenu(n, 0);
                                ok = Partida_EligeTarjeta(&r, PARA_GUARDAR);
                                if (r != 0) {
                                    g_partida_hecho = HECHO_NADA;
                                }
                            }
                        } else {
                            ok = Partida_EligeTarjeta(&r, PARA_GUARDAR);
                        }
                    }
                }
            } while (r != 0 || n == 0xFF);
            if (g_partida_guardada == 0 && ok != RESPUESTA_CANCELAR) {
                Partida_DibujaCartel(CARTEL_GUARDANDO);
                Pantalla_CambiaBufer();
                Pantalla_CopiaVisible();
                if (g_archivos_estado[n] == ARCHIVO_LIBRE) {
                    g_archivos_propios[n] = 1;
                    Partida_EligeNombre();
                } else if (g_archivos_estado[n] == ARCHIVO_NUESTRO) {
                    s = g_partida_nombre2 + 5;
                    if (g_ranura == 1) {
                        s = g_partida_nombre1 + 5;
                    }
                    s[15] = g_archivos[n * 20 + 15];
                    s[16] = g_archivos[n * 20 + 16];
                    s[17] = g_archivos[n * 20 + 17];
                    s[18] = g_archivos[n * 20 + 18];
                    s[19] = g_archivos[n * 20 + 19];
                }
                Partida_Copia(0);
                if (Partida_Escribe() == 0) {
                    g_partida_hecho = HECHO_NADA;
                    if (Partida_MuestraAviso(AVISO_FALLO, AVISA_EN_MENU) == RESPUESTA_CANCELAR) {
                        fin = 1;
                    }
                } else {
                    g_partida_hecho = HECHO_GUARDADA;
                }
            } else {
                fin = 1;
            }
        } while (fin == 0);
    }
    Pantalla_PreparaFondos();
    Mapa_CargaSeccion(g_num_mapa, g_seccion, CARGA_TEXTURAS, CANCION_SI_CAMBIA);
    Marcador_CargaImagenes(MARCADOR_TODO);
    g_marcador_pinta = 2;
    Sprite_CargaKain();
    if (g_kain->forma != FORMA_HACHA && g_kain->forma != FORMA_ESPADA_ALMAS && g_kain->forma < FORMA_LOBO) {
        Sprite_LeeConjuro(g_kain->tipo_hechizo);
    }
    if (g_audio_activo != 0) {
        Audio_Reanuda();
    }
    g_kain->casilla = CASILLA_LIBRE;
    g_ocupacion[g_kain->x][g_kain->y] = 0;
    g_kain->y++;
    g_kain->py += 0x200000;
    g_ocupacion[g_kain->x][g_kain->y] = NUMERO_KAIN;
    if (g_audio_activo != 0) {
        Audio_Reanuda();
    }
}

/* 0x80067CC4: prepara tres POLY_FT4 semitransparentes con su paleta y su pagina
 * de textura (x = 640, 768 y 832; y = 256). */
void Partida_PreparaPoligonos(void)
{
    Poligono_IniciaFT4(&g_poli_aviso, 1, 1);
    g_poli_aviso.clut = 0x3230;
    g_poli_aviso.tpage = GetTPage(COLORES_8BITS, MEZCLA_MITAD, 640, 256);
    Poligono_IniciaFT4(&g_poli_lista, 1, 1);
    g_poli_lista.clut = 0x3270;
    g_poli_lista.tpage = GetTPage(COLORES_8BITS, MEZCLA_MITAD, 768, 256);
    Poligono_IniciaFT4(&g_poli_cartel, 1, 1);
    g_poli_cartel.clut = 0x32B0;
    g_poli_cartel.tpage = GetTPage(COLORES_8BITS, MEZCLA_MITAD, 832, 256);
}

/* 0x80067D90: activa los entornos de dibujo y de pantalla, y sube a la VRAM
 * las imagenes de arranque STARTUP3.TIM (320x72 en (0, 256)) y STARTUP2.TIM
 * (320x240 en (320, 256)). */
inline void Juego_CargaInicio(void)
{
    RECT *r;

    PutDrawEnv(&g_bufer->draw);
    PutDispEnv(&g_bufer->disp);
    g_imagen_inicio.pixeles = (unsigned long *)g_bufer_pixeles;
    Imagen_Lee(&g_imagen_inicio, "STARTUP3.TIM");
    r = &g_imagen_inicio.rect;
    setRECT(r, 0, 256, 320, 72);
    LoadImage(r, g_imagen_inicio.pixeles);
    Imagen_Lee(&g_imagen_inicio, "STARTUP2.TIM");
    setRECT(r, 320, 256, 320, 240);
    LoadImage(r, g_imagen_inicio.pixeles);
    DrawSync(0);
}

/* 0x80067E90: llama a Marcador_DibujaFranja y activa los entornos de dibujo y
 * de pantalla. */
void Partida_DibujaFranja(void)
{
    Marcador_DibujaFranja();
    PutDrawEnv(&g_bufer->draw);
    PutDispEnv(&g_bufer->disp);
}

/* 0x80067ED0: dibuja el fondo de la pantalla g_imagen_inicio (copia su zona de la
 * VRAM en el bufer activo) y, si n es menor que 3, encima la opcion n: 0x136 x
 * 0x18 pixeles de la fila 0x100 + filas[n] de la VRAM a la fila destino[n].
 * Termina el cuadro con Pantalla_CambiaBufer y Pantalla_CopiaVisible. */
void Juego_DibujaInicio(signed char n)
{
    RECT r;
    unsigned char filas[3] = { 0, 0x18, 0x30 };
    unsigned char destino[3] = { 0x5E, 0x7D, 0x9C };

    if (n < INICIO_NINGUNA) {
        MoveImage(&g_imagen_inicio.rect, g_bufer->draw.clip.x, g_bufer->draw.clip.y);
        DrawSync(0);
        r.x = 0;
        r.y = filas[n] + 0x100;
        r.w = 0x136;
        r.h = 0x18;
        MoveImage(&r, g_bufer->draw.clip.x, g_bufer->draw.clip.y + destino[n]);
    } else {
        MoveImage(&g_imagen_inicio.rect, g_bufer->draw.clip.x, g_bufer->draw.clip.y);
    }
    DrawSync(0);
    Pantalla_CambiaBufer();
    Pantalla_CopiaVisible();
}

/* 0x80068008: menu de cargar una partida: elige la tarjeta y la entrada, lee el archivo
 * (Partida_Lee(1)) y, con Partida_Copia(1), pone el juego como estaba. Si la suma g_partida_suma no
 * coincide con Partida_CalculaSuma(0), muestra AVISO_PARTIDA_DANADA. Devuelve 0 si se cancela. */
unsigned char Partida_MenuCarga(void)
{
    unsigned char n;
    unsigned char r;
    unsigned char fin = 0;
    unsigned char ok = 0xFF;
    char *s;

    if (g_audio_activo != 0) {
        Audio_Pausa();
    }
    memset(g_partidas_nombre, 0, 0x1FE);
    g_menu_carga = 1;
    g_partida_hecho = HECHO_NADA;
    g_partida_eligiendo = 0;
    g_menu_guarda = 0;
    Imagen_Carga(&g_imagen_tim, "SLOTSTUF.TIM", COLORES_8BITS, MEZCLA_MITAD, 0x300, 0x100, 0x80, 0x100, 0x300, 0xC9);
    Imagen_Carga(&g_imagen_tim, "WAITING.TIM", COLORES_8BITS, MEZCLA_MITAD, 0x340, 0x100, 0xDC, 0xC8, 0x300, 0xCA);
    do {
        do {
            r = 0;
            g_tarjeta1 = TARJETA_SIN_MIRAR;
            g_tarjeta2 = TARJETA_SIN_MIRAR;
            Partida_DibujaMenu(n, 1);
            if (g_partida_hecho == HECHO_NADA) {
                ok = Partida_EligeArchivo(&n, ENTRADA_CARGAR);
                if (ok != RESPUESTA_CANCELAR) {
                    ok = Partida_EligeTarjeta(&r, PARA_CARGAR);
                    if (r != 0) {
                        g_partida_hecho = HECHO_NADA;
                    }
                }
            }
        } while (r != 0 || n == 0xFF);
        if (ok != RESPUESTA_CANCELAR && g_partida_hecho == HECHO_NADA) {
            s = g_partida_nombre2 + 5;
            if (g_ranura == 1) {
                s = g_partida_nombre1 + 5;
            }
            s[15] = g_archivos[n * 20 + 15];
            s[16] = g_archivos[n * 20 + 16];
            s[17] = g_archivos[n * 20 + 17];
            s[18] = g_archivos[n * 20 + 18];
            s[19] = g_archivos[n * 20 + 19];
            if (Partida_Lee(1) == 0) {
                ok = Partida_MuestraAviso(AVISO_FALLO, AVISA_EN_MENU);
                if (ok == RESPUESTA_CANCELAR) {
                    fin = 1;
                }
            } else {
                Partida_Copia(1);
                if (g_partida_suma != Partida_CalculaSuma(0)) {
                    Partida_MuestraAviso(AVISO_PARTIDA_DANADA, AVISA_EN_MENU);
                } else {
                    g_partida_hecho = HECHO_CARGADA;
                }
            }
        } else {
            fin = 1;
        }
    } while (fin == 0);
    return ok;
}

/* 0x80068324: pantalla de inicio, con tres opciones: empezar, el menu de opciones
 * (Opciones_AbreMenu, desde el que se puede cargar una partida) y ver los videos (Video_PoneExtra).
 * Si pasan 0x1C20 cuadros sin cambiar de opcion, reproduce VIDEO_ACT1. Devuelve siempre 0xFF. */
unsigned char Juego_MuestraInicio(void)
{
    unsigned char ret = 0xFF;
    unsigned char fin = 0;
    signed char op = INICIO_EMPEZAR;
    signed char ant = -1;
    int cuenta = 0;

    g_partida_hecho = HECHO_NADA;
    Juego_CargaInicio();
    Juego_DibujaInicio(INICIO_EMPEZAR);
    do {
        Mando_Lee();
        if (PULSADO(PADLup) || PULSADO(PADLleft)) {
            Sonido_TocaLatido();
            if (--op < 0) {
                op = INICIO_VIDEOS;
            }
        } else if (PULSADO(PADLdown) || PULSADO(PADLright)) {
            Sonido_TocaLatido();
            if (++op >= INICIO_NINGUNA) {
                op = INICIO_EMPEZAR;
            }
        } else if (PULSADO(PADRdown)) {
            Sonido_TocaClic();
            if (op == INICIO_OPCIONES) {
                Sonido_TocaClic();
                Opciones_AbreMenu(1);
                if (g_partida_hecho != HECHO_CARGADA) {
                    Juego_CargaInicio();
                    Juego_DibujaInicio(INICIO_OPCIONES);
                }
                ant = -1;
            } else if (op == INICIO_VIDEOS) {
                Sonido_TocaClic();
                ant = -1;
                Video_PoneExtra(EXTRA_PAN46);
                Juego_CargaInicio();
            } else {
                fin = 1;
            }
        }
        if (ant != op && fin == 0 && g_partida_hecho != HECHO_CARGADA) {
            Juego_DibujaInicio(op);
            ant = op;
            cuenta = 0;
        }
        VSync(0);
        cuenta++;
        if (cuenta == 0x1C20) {
            Video_Pone(VIDEO_ACT1);
            Juego_CargaInicio();
            cuenta = 0;
            Juego_DibujaInicio(op);
        }
    } while (fin == 0 && g_partida_hecho != HECHO_CARGADA);
    if (g_partida_hecho == HECHO_CARGADA) {
        Marcador_Reinicia(0);
    } else {
        Marcador_Reinicia(1);
        Juego_DibujaInicio(INICIO_NINGUNA);
    }
    if (ret != 0 && g_audio_activo != 0) {
        Audio_Reanuda();
    }
    return ret;
}
