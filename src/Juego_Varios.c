/* 0x800147E8-0x80015888: preparar los graficos, pasar de una parte de la historia a otra, los
 * altares y el audio de cada vuelta. */
#include "funciones.h"

short g_voz_pausa = 10; /* vueltas de silencio antes de la voz siguiente de la cola */
s32 g_concept_intacto = 0; /* 1 si CONCEPT.TIM no esta cambiado (Imagen_CompruebaConcept). Si lo esta, Kain no pasa
                            * de FORMA_PROLOGO a FORMA_ESPADA */

/* 0x800147E8: reparte los buferes grandes (g_bufer_pixeles, g_bufer_trabajo y
 * g_bufer_sprites) entre los punteros que usan la carga de graficos y los sprites:
 * cada uno empieza donde acaba el anterior. Varias listas comparten el mismo
 * bufer, asi que no se usan a la vez. Acaba con Juego_PreparaPartida. */
inline void Juego_ReparteBuferes(void)
{
    unsigned char *p;

    p = g_bufer_pixeles;
    g_inv_fondo_pixeles = p;
    p += 0x17354;
    g_inv_piezas_pixeles = p;
    p = g_bufer_pixeles;
    g_inv_objetos_fichas = (Imagen *)p;
    p += 0x7F50;
    g_inv_objetos_pixeles = p;
    p += 0x17A0C;
    g_icono_objetos_fichas = (FichaCuadro *)p;
    p += 0x7D0;
    g_icono_objetos_pixeles = p;
    p += 0x9C40;
    g_icono_equipo_fichas = (FichaCuadro *)p;
    p += 0x7D0;
    g_icono_equipo_pixeles = p;
    p += 0xAFC8;
    g_icono_hechizos_fichas = (FichaCuadro *)p;
    p += 0x7D0;
    g_icono_hechizos_pixeles = p;
    p += 0xEA60;
    g_inv_kain_pixeles = p;
    p = g_bufer_trabajo;
    D_800A83A0 = p;
    p = g_bufer_trabajo;
    g_rapida_fichas = (Imagen *)p;
    p = g_bufer_trabajo + 0x54E0;
    g_rapida_pixeles = p;
    p = g_bufer_pixeles;
    g_imagen_pantalla.pixeles = (unsigned long *)p;
    p += 0x25814;
    g_videos_fichas = (Imagen *)p;
    p += 0x3080;
    g_videos_pixeles = p;
    p = g_bufer_sprites;
    g_globmiss_pixeles = p;
    p += 0x417C;
    g_globmiss_fichas = (FichaCuadro *)p;
    p += 0x198;
    g_proyectil_sprite->pixeles = p;
    p += 0x41FC;
    g_proyectil_sprite->fichas = (FichaCuadro *)p;
    p -= 0x41FC;
    g_propio_pixeles = p;
    p += 0x70CC;
    g_propio_fichas = (FichaCuadro *)p;
    Juego_PreparaPartida();
}

/* 0x80014950: si el bit n de g_videos_sin_ver esta puesto, hace la transicion n: carga PRE_STAT.TIM
 * (0), GAM_STAT.TIM (1) o llama a Marcador_DibujaFranja, funde la pantalla a blanco con el TILE
 * g_velo (64 pasos), llama a Video_Pone(n) y borra el bit. Con VIDEO_ACT17 o VIDEO_ACT18 prepara
 * Creditos_Muestra; si no, coloca la camara (Mapa_CargaSeccion) y a Kain (Kain_PoneEnCasilla) en
 * las casillas de las tablas g_transicion_mapa..g_transicion_y (x1 -1: donde esta Kain). */
void Juego_HaceTransicion(int n)
{
    signed char x0;
    signed char y0;
    signed char x1;
    signed char y1;
    unsigned char i;

    if (!(g_videos_sin_ver & (1 << n))) {
        return;
    }
    x0 = g_transicion_mapa[n];
    y0 = g_transicion_seccion[n];
    x1 = g_transicion_x[n];
    y1 = g_transicion_y[n];
    Voz_EsperaCola();
    if (g_kain->forma == FORMA_POSEIDO) {
        Kain_VuelveASuCuerpo();
        if (n != VIDEO_ACT13) {
            return;
        }
    }
    if (n == VIDEO_ACT1) {
        Imagen_Carga(&g_imagen_tim, "PRE_STAT.TIM", COLORES_16BITS, MEZCLA_MITAD, 0x280, 0, 0x50, 0xF0, 0, 0);
    } else if (n == VIDEO_ACT2) {
        Imagen_Carga(&g_imagen_tim, "GAM_STAT.TIM", COLORES_16BITS, MEZCLA_MITAD, 0x280, 0, 0x50, 0xF0, 0, 0);
    } else {
        Marcador_DibujaFranja();
    }
    PutDrawEnv(&g_bufer->draw);
    PutDispEnv(&g_bufer->disp);
    for (i = 0; i < 0x40; i++) {
        g_velo.r0 = g_velo.g0 = g_velo.b0 = i;
        DrawPrim(&g_velo_modo);
        DrawPrim(&g_velo);
        Pantalla_CambiaBufer();
        Pantalla_CopiaVisible();
    }
    Video_Pone(n);
    g_velo.b0 = 0xFA;
    g_velo.g0 = 0xFA;
    g_velo.r0 = 0xFA;
    g_velo_cuenta = 0x32;
    g_videos_sin_ver &= ~(1 << n);
    if (n == VIDEO_ACT17 || n == VIDEO_ACT18) {
        Creditos_Muestra(CREDITOS_PARTIDA);
        Creditos_Muestra(CREDITOS_AUTORES);
        g_fin_partida = 1;
        g_final = FINAL_NO;
        return;
    }
    PutDrawEnv(&g_bufer->mapa.draw2);
    g_carga_en_viaje = 1;
    if (g_kain->forma != FORMA_MURCIELAGO) {
        Mapa_CargaSeccion(x0, y0, CARGA_TODO, CANCION_SI_CAMBIA);
    } else {
        Mapa_CargaSeccion(x0, y0, CARGA_TODO, CANCION_APUNTA);
    }
    g_carga_en_viaje = 0;
    if (x1 == -1) {
        Kain_PoneEnCasilla(g_kain->x, g_kain->y);
    } else {
        Kain_PoneEnCasilla(x1, y1);
    }
    if (g_kain->forma == FORMA_MURCIELAGO) {
        Sprite_CargaForma(FORMA_MURCIELAGO);
    } else {
        Sprite_CargaKain();
        if (g_kain->forma != FORMA_HACHA && g_kain->forma != FORMA_ESPADA_ALMAS && g_kain->forma < FORMA_LOBO) {
            Sprite_LeeConjuro(g_kain->tipo_hechizo);
        }
    }
    Marcador_CargaImagenes(MARCADOR_PARTES);
    if (n == VIDEO_ACT7) {
        Senal_Cambia(0x272, SENAL_ENCIENDE);
        Plano_PoneObjetivo(OBJETIVO_VORADOR);
    } else if (n == VIDEO_ACT8) {
        Plano_PoneObjetivo(OBJETIVO_EDEN);
    }
}

/* 0x80014CDC: borra a negro el rectangulo (0, 0)-(1023, 511) de la VRAM. */
void Pantalla_BorraVram(void)
{
    BLKFILL fill;

    SetBlockFill(&fill);
    fill.x0 = 0;
    fill.y0 = 0;
    fill.w = 0x3FF;
    fill.h = 0x1FF;
    fill.r0 = 0;
    fill.g0 = 0;
    fill.b0 = 0;
    DrawSync(0);
    DrawPrim(&fill);
    DrawSync(0);
}

/* 0x80014D38: borra a negro el rectangulo (0, 0)-(639, 239) de la VRAM. */
void Pantalla_BorraBuferes(void)
{
    BLKFILL fill;

    SetBlockFill(&fill);
    fill.x0 = 0;
    fill.y0 = 0;
    fill.w = 0x27F;
    fill.h = 0xEF;
    fill.r0 = 0;
    fill.g0 = 0;
    fill.b0 = 0;
    DrawSync(0);
    DrawPrim(&fill);
    DrawSync(0);
}

/* 0x80014D94: llama n veces a Inventario_DaObjeto(a). */
inline void Inventario_DaVarios(int a, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        Inventario_DaObjeto(a);
    }
}

/* 0x80014DEC: si Kain esta en CASILLA_ALTAR (y no suena una voz con g_volumen_voz): borra
 * g_mando_bloqueado y, si a AVISO_ALTAR se contesta RESPUESTA_SI, marca g_altar_cuenta. Con
 * FORMA_POSEIDO llama 99 veces a Inventario_DaObjeto con el valor de la tabla a para la seccion
 * g_seccion % 10, lanza Sonido_TocaEn(SONIDO_EXPLODE, 400) en la casilla de Kain y
 * Kain_EmpiezaSacrificio (ALTAR_SACRIFICA). Con otra forma la llama b[r] veces con a[r], le quita a
 * Kain 3/4 de vida (al menos 30) y llama a Kain_CompruebaVida (ALTAR_HECHO). Si no, borra g_altar y
 * g_altar_cuenta. Las tablas solo tienen 8 entradas aunque el indice llega a 9. */
void Kain_OfreceEnAltar(void)
{
    unsigned char a[8] = { HECHIZO_FLAY, HECHIZO_DEATHMIX, HECHIZO_IMPLODE, HECHIZO_PUTRESCE, HECHIZO_ENERBANK,
                           HECHIZO_RESTORE, HECHIZO_ANTITOXN, HECHIZO_STOPTIME };
    unsigned char b[8] = { 0x0A, 0x05, 0x0A, 0x0A, 0x05, 0x02, 0x0A, 0x05 };
    int k;

    if (g_kain->casilla == CASILLA_ALTAR) {
        if ((g_audio_tipo != AUDIO_MUSICA || g_voces_primera != g_voces_ultima) && g_volumen_voz != 0) {
            return;
        }
        if (g_mando_bloqueado != 0) {
            g_mando_bloqueado = 0;
        }
        g_altar_cuenta = Partida_MuestraAviso(AVISO_ALTAR, AVISA_EN_JUEGO) == RESPUESTA_SI;
        if (g_altar_cuenta != 0) {
            if (g_kain->forma == FORMA_POSEIDO) {
                Inventario_DaVarios(a[g_seccion % 10], 99);
                Sonido_TocaEn(SONIDO_EXPLODE, 400, g_kain->x, g_kain->y);
                Kain_EmpiezaSacrificio();
                g_altar = ALTAR_SACRIFICA;
            } else {
                k = g_kain->vida * 3 / 4;
                Inventario_DaVarios(a[g_seccion % 10], b[g_seccion % 10]);
                Sonido_TocaSuck();
                if (k < 30) {
                    k = 30;
                }
                g_kain->vida -= k;
                Kain_CompruebaVida();
                g_altar = ALTAR_HECHO;
            }
            return;
        }
    }
    g_altar = ALTAR_NO;
    g_altar_cuenta = 0;
}

/* 0x80015094: busca el altar (PERSONAJE_ALTAR) entre los objetos g_mapa.objetos (hasta el primero
 * libre) y lo pone en OBJETO_ATACA (anim = ANIM_ATACA, vida = 20000, se_mueve = 1, el resto a 0).
 * Despues llama a Sonido_TocaFlay con la casilla de Kain. */
void Kain_EmpiezaSacrificio(void)
{
    int i;
    Objeto *o;

    o = g_mapa.objetos;
    for (i = 0; i < 32; i++, o++) {
        if (o->estado == OBJETO_LIBRE) {
            break;
        }
        if (o->tipo == PERSONAJE_ALTAR) {
            o->estado = OBJETO_ATACA;
            o->anim = ANIM_ATACA;
            o->paso = 0;
            o->dir_anim = DIR_ARRIBA;
            o->dir = DIR_ARRIBA;
            o->vida = 20000;
            o->se_mueve = 1;
            i = 32;
        }
    }
    Sonido_TocaFlay(g_kain->x, g_kain->y);
}

/* La voz siguiente de la cola g_voces. */
#define TOCA()                                                             \
    if (g_voces[g_voces_primera] >= VOZ_FICHA) {                           \
        Audio_Empieza(g_voces[g_voces_primera] - VOZ_FICHA, AUDIO_FICHA);  \
    } else {                                                               \
        Audio_Empieza(g_voces[g_voces_primera], AUDIO_VOZ);                \
    }
#define KAIN_CAMBIANDO (g_kain->estado >= KAIN_CAMBIA && g_kain->estado <= KAIN_DE_DISFRAZ)

/* 0x80015138: atiende el audio en streaming una vez por vuelta (nada con g_transicion_cuenta a 1 o
 * g_velo_cuenta). Si algo suena (g_audio_activo) y no ha acabado, lo sigue cargando (Audio_Rellena)
 * y, si se esta apagando (g_apaga_volumen), le baja el volumen hasta pararlo. Si hay voces en la
 * cola pasa a la siguiente tras una espera al azar (g_voz_pausa, de 5 a 15) y, si no, repite la
 * cancion g_cancion. Mientras Kain cambia de forma (KAIN_CAMBIANDO) no empieza nada. */
void Audio_Atiende(void)
{
    if (g_transicion_cuenta == 1 || g_velo_cuenta != 0) {
        return;
    }
    if (g_audio_activo != 0) {
        if (g_audio_terminado == 0) {
            Audio_Rellena();
            if (g_apaga_volumen != 0) {
                if (g_apaga_paso < g_apaga_volumen) {
                    g_apaga_volumen -= g_apaga_paso;
                    Audio_PoneVolumen(g_apaga_volumen, g_apaga_volumen);
                } else if (g_audio_pide == 0) {
                    Audio_PoneVolumen(0, 0);
                    Audio_Calla();
                    g_apaga_volumen = 0;
                    if (g_voces_primera != g_voces_ultima && g_audio_tipo == AUDIO_MUSICA && !KAIN_CAMBIANDO) {
                        Audio_PoneVolumen(0, 0);
                        TOCA();
                    }
                }
            }
        } else if (g_voces_primera != g_voces_ultima && g_audio_tipo == AUDIO_MUSICA && g_apaga_volumen == 0) {
            if (g_voz_pausa != 0) {
                g_voz_pausa--;
            } else if (!KAIN_CAMBIANDO) {
                Audio_PoneVolumen(0, 0);
                TOCA();
                g_voz_pausa = Azar_Entre(5, 15);
            }
        } else if (g_audio_pausa == 0) {
            if (g_voz_sin_musica != 0) {
                if (g_voces_primera != g_voces_ultima && g_audio_tipo == AUDIO_MUSICA) {
                    TOCA();
                    g_apaga_volumen = 0;
                }
            } else if (g_kain->forma != FORMA_MURCIELAGO && !KAIN_CAMBIANDO) {
                Audio_Empieza(g_cancion, AUDIO_MUSICA);
            }
        } else {
            g_audio_pausa--;
        }
    } else if (!KAIN_CAMBIANDO) {
        if (g_voces_primera != g_voces_ultima && g_audio_tipo == AUDIO_MUSICA && g_apaga_volumen == 0) {
            if (g_voz_pausa != 0) {
                g_voz_pausa--;
            } else {
                Audio_PoneVolumen(0, 0);
                TOCA();
                g_voz_pausa = Azar_Entre(5, 15);
            }
        } else {
            Pill_AvanzaPeticion();
        }
    }
}

/* 0x80015554: llama a Kain_PoneValoresIniciales y pone a cero las mismas tablas de bits
 * que Juego_BorraHechos (el original repite las llamadas en vez de llamarla). */
void Juego_BorraPartida(void)
{
    Kain_PoneValoresIniciales();
    memset(g_reglas_puestas, 0, 0x100);
    memset(g_senales, 0, 0x100);
    memset(g_objetos_quitados, 0, 0x300);
    memset(g_recogidas_hechas, 0, 0x100);
    memset(g_zonas_abiertas, 0, 0x100);
    memset(g_casillas_hechas, 0, 0x80);
    memset(g_avisos_dichos, 0, 8);
}

/* 0x80015600: pone obj en OBJETO_FUERA con desvanece = 0xFF, modo = MODO_RETIRADO, quitado =
 * QUITADO_CUERPO, borra sistema y vacia su casilla en el mapa g_ocupacion. */
void Objeto_Retira(Objeto *obj)
{
    obj->desvanece = 0xFF;
    obj->estado = OBJETO_FUERA;
    obj->modo = MODO_RETIRADO;
    obj->sistema = 0;
    obj->quitado = QUITADO_CUERPO;
    g_ocupacion[obj->x][obj->y] = 0;
}

/* 0x80015650: prepara los graficos al arrancar (la llama Juego_Ejecuta): con
 * g_audio_activo distinto de 0 espera a Audio_Pausa; reparte los buferes
 * (Juego_ReparteBuferes), inicia el GTE con el centro de la pantalla en (0x78, 0x78) y
 * llama a la preparacion de cada parte. */
void Juego_PreparaGraficos(void)
{
    if (g_audio_activo != 0) {
        Audio_Pausa();
    }
    Juego_PoneValoresIniciales();
    Juego_ReparteBuferes();
    Kain_EmpiezaPrologo();
    InitGeom();
    SetGeomOffset(0x78, 0x78);
    Juego_BorraHechos();
    Mapa_PoneValoresIniciales();
    Juego_PreparaPoligonos();
    Inventario_Vacia();
    Reloj_Avanza();
}

/* 0x8001580C: si Imagen_SumaNombre(s) da 0x324, suma las palabras de los 0x1C200
 * bytes de buf y, si la suma es 0xC1DA95E0, pone g_concept_intacto = 1. */
void Imagen_CompruebaConcept(unsigned char *s, long *buf)
{
    unsigned long sum;
    int i;
    long *p;

    sum = 0;
    if (Imagen_SumaNombre(s) == 0x324) {
        p = buf;
        for (i = 0; i < 0x1C200;) {
            i += 4;
            sum += *p++;
        }
        if (sum == 0xC1DA95E0) {
            g_concept_intacto = 1;
        }
    }
}
