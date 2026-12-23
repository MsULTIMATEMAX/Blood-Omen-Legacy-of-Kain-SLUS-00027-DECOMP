/* 0x80044CB8-0x80047408: lo que hace cada hechizo u objeto que se usa, la muerte de Kain y los
 * disparos en abanico. */
#include "funciones.h"

/* 0x80044CB8: un golpe a todos los objetos de la lista g_escena (g_escena_cuantos entradas): les
 * quita toda la vida (vida = -1) y, segun modo, llama a Objeto_RecibeAtaque(o, CUERPO_BEBIDO, 100,
 * 5) si tienen sangre, o a Objeto_RecibeAtaque con una reaccion al azar de cinco (Azar_Entre(0,
 * 4)). Los que no se pueden golpear (BANDERA_FANTASMA, BANDERA_TRAMPA, BANDERA_INVULNERABLE,
 * CLASE_JEFE, OBJETO_CAE, OBJETO_FUERA y PERSONAJE_SOMBRA) solo pierden la vida si son
 * PERSONAJE_SOMBRA o, sin modo, tienen BANDERA_FANTASMA. */
void Hechizo_MataTodos(int modo)
{
    ElementoEscena *e;
    Objeto *o;
    int i;

    e = g_escena;
    for (i = 0; i < g_escena_cuantos; e++, i++) {
        if (e->id >= ELEMENTO_KAIN) {
            continue;
        }
        o = &g_mapa.objetos[e->id];
        if (!(o->banderas & (BANDERA_FANTASMA | BANDERA_TRAMPA | BANDERA_INVULNERABLE)) && o->clase != CLASE_JEFE
            && o->estado != OBJETO_CAE && o->estado != OBJETO_FUERA && o->tipo != PERSONAJE_SOMBRA) {
            o->vida = -1;
            if (modo != 0) {
                if (o->sangre != SANGRE_NINGUNA) {
                    Objeto_RecibeAtaque(o, CUERPO_BEBIDO, 100, 5);
                }
            } else {
                switch (Azar_Entre(0, 4)) {
                case 0:
                    Objeto_RecibeAtaque(o, CUERPO_SE_DESHACE, 200, 0);
                    if (o->efecto != CUERPO_ENTERO) {
                        Efecto_PoneMancha(o);
                    }
                    break;
                case 1:
                    Objeto_RecibeAtaque(o, CUERPO_SE_DESPELLEJA, 150, 0);
                    break;
                case 2:
                    Objeto_RecibeAtaque(o, CUERPO_TROZOS, 100, 0);
                    break;
                case 3:
                    Objeto_RecibeAtaque(o, CUERPO_REVIENTA, 150, 0);
                    break;
                case 4:
                    Objeto_RecibeAtaque(o, CUERPO_IMPLOTA, 70, 0);
                    break;
                }
            }
        } else if (((o->banderas & BANDERA_FANTASMA) && modo == 0) || o->tipo == PERSONAJE_SOMBRA) {
            o->vida = -1;
        }
    }
}

/* 0x80044EC4: un paso de las 8 columnas de g_rayos (cuenta g_rayos_cuenta).
 * - Cuando g_rayos_espera llega a 0 arranca la columna g_rayos_hechos (SONIDO_TELE): sus 20 trozos
 *   van de 49 en 49 pixeles hacia arriba desde el objeto que tiene debajo, que se queda quieto
 *   (velocidad_caza = 0, guardado en velocidad_guardada).
 * - Cada columna activa crece un trozo por paso (puntos, de paso). En el paso 30 suena y quita 80
 *   de vida a su objeto: si muere, Objeto_RecibeAtaque u OBJETO_CAE; si no, recupera
 *   velocidad_caza. Pasado el 20 se ve un paso de cada tres (bits de g_rayos_alumbran), con los
 *   trozos corridos uno hacia abajo y el primero al azar.
 * - Dibuja sus trozos con g_poli_rayo (tres formas de 33 x 49; el ultimo, 38 x
 *   49), al reves segun lado, con luz blanca (Luz_Ilumina) alrededor. Acaba en
 *   el paso 40. */
void Hechizo_MueveRayos(void)
{
    Objeto *o;
    int w;
    int h;
    int i;
    int j;

    g_rayos_cuenta--;
    g_rayos_espera--;
    w = (g_escala * 33) >> 12;
    h = (g_escala * 49) >> 12;
    if (g_rayos_espera == 0) {
        if (g_rayos_cuenta != 0) {
            Sonido_TocaPitch(SONIDO_TELE, 0x800);
            if (g_rayos[g_rayos_hechos].con_objeto != 0) {
                o = &g_mapa.objetos[g_rayos[g_rayos_hechos].id];
                o->velocidad_guardada = o->velocidad_caza;
                o->velocidad_caza = 0;
                for (j = 0; j < 19; j++) {
                    g_rayos[g_rayos_hechos].y[j] = o->py - ((20 - j) * 49 << 16);
                }
                g_rayos[g_rayos_hechos].x = o->px;
                g_rayos[g_rayos_hechos].y[19] = o->py - (49 << 16);
            }
            g_rayos[g_rayos_hechos].activa = 1;
            g_rayos_hechos++;
            if (g_rayos_hechos < 8) {
                g_rayos_espera = g_rayos[g_rayos_hechos].pausa;
            } else {
                g_rayos_espera = 40;
            }
        }
    } else if (g_rayos_cuenta != 0) {
        for (i = 0; i < g_rayos_hechos; i++) {
            if (g_rayos[i].activa != 0) {
                if (g_rayos[i].con_objeto != 0) {
                    o = &g_mapa.objetos[g_rayos[i].id];
                }
                g_rayos[i].puntos = g_rayos[i].paso++;
                if (g_rayos[i].puntos > 20) {
                    if (g_rayos[i].puntos == 30) {
                        Sonido_TocaPitch(SONIDO_EXPLODE, 0x400);
                        if (g_rayos[i].con_objeto != 0) {
                            o->vida -= 80;
                            if (o->vida <= 0) {
                                if (!(o->banderas & BANDERA_FANTASMA)) {
                                    Objeto_RecibeAtaque(o, CUERPO_REVIENTA, 150, 0);
                                } else {
                                    o->paso = 1;
                                    o->espera_cuenta = 0;
                                    o->dir_anim = DIR_ABAJO;
                                    o->dir = DIR_ABAJO;
                                    Sonido_TocaMuerteObjeto(o);
                                    o->estado = OBJETO_CAE;
                                    o->anim = ANIM_CAE;
                                }
                            } else {
                                o->velocidad_caza = o->velocidad_guardada;
                            }
                        }
                    }
                    if ((g_rayos_cuenta - g_rayos[i].puntos) % 3 != 0) {
                        g_rayos_alumbran |= 1 << i;
                        g_rayos[i].puntos = 20;
                    } else {
                        g_rayos_alumbran &= ~(1 << i);
                        for (j = 18; j > 0; j--) {
                            g_rayos[i].lado[j] = g_rayos[i].lado[j - 1];
                            g_rayos[i].forma[j] = g_rayos[i].forma[j - 1];
                        }
                        g_rayos[i].lado[19] = rand() % 2;
                        g_rayos[i].lado[0] = rand() % 2;
                        g_rayos[i].forma[0] = rand() % 3;
                        g_rayos[i].puntos = 0;
                    }
                } else if (g_rayos[i].puntos == 20 && g_rayos[i].con_objeto != 0) {
                    Sonido_TocaPitch(SONIDO_FLAY, 0x400);
                }
                if (g_rayos[i].con_objeto != 0 && o->estado != OBJETO_CAE) {
                    Objeto_PoneEmpujado(o);
                }
                for (j = 0; j < g_rayos[i].puntos; j++) {
                    if (j < 19) {
                        g_poli_rayo.u0 = g_rayos[i].forma[j] * 33;
                        g_poli_rayo.v0 = 0;
                        g_poli_rayo.u1 = g_rayos[i].forma[j] * 33 + 33;
                        g_poli_rayo.v1 = 0;
                        g_poli_rayo.u2 = g_rayos[i].forma[j] * 33;
                        g_poli_rayo.v2 = 49;
                        g_poli_rayo.u3 = g_rayos[i].forma[j] * 33 + 33;
                        g_poli_rayo.v3 = 49;
                    } else {
                        g_poli_rayo.u0 = 0;
                        g_poli_rayo.v0 = 50;
                        g_poli_rayo.u1 = 38;
                        g_poli_rayo.v1 = 50;
                        g_poli_rayo.u2 = 0;
                        g_poli_rayo.v2 = 99;
                        g_poli_rayo.u3 = 38;
                        g_poli_rayo.v3 = 99;
                    }
                    Poligono_ColocaFT4(&g_poli_rayo, g_rayos[i].x, g_rayos[i].y[j], w, h, 0);
                    if (g_rayos[i].lado[j] != 0) {
                        Poligono_VolteaFT4(&g_poli_rayo, -19, 33);
                    }
                    DrawPrim(&g_poli_rayo);
                    if (j < 20) {
                        Luz_Ilumina(3, 3, g_rayos[i].x >> 21, g_rayos[i].y[j] >> 21, 31, 31, 31, ALUMBRA_CUADRO, 0);
                    } else {
                        Luz_Ilumina(5, 5, g_rayos[i].x >> 21, g_rayos[i].y[j] >> 21, 31, 31, 31, ALUMBRA_CUADRO, 0);
                    }
                }
                if (g_rayos[i].paso == 40) {
                    g_rayos[i].activa = 0;
                }
            }
        }
    }
}

/* 0x8004565C: cambia la pagina de textura y la paleta del poligono de
 * g_kain segun g_efecto_kain->paso y g_teleport_cuenta. */
void Hechizo_TineKain(void)
{
    if (g_efecto_kain->paso == 0x10 && g_teleport_cuenta > 0) {
        g_kain->prim.tpage = g_paginas_4bits[1];
        g_kain->prim.clut = 0x3470;
    } else if (g_efecto_kain->paso == 0x11 && g_teleport_cuenta == 0) {
        g_kain->prim.tpage = g_paginas_4bits[0];
        g_kain->prim.clut = 0x3430;
    }
}

/* 0x80045704: da a los cuatro vertices del POLY_GT4 de Kain un gris que sigue
 * el contador g_efecto_kain->paso (con g_teleport_cuenta positivo sube hasta 0x80 +
 * 16 * 18 y luego baja de 15 en 15 desde 0xFF; si no, sube de 15 en 15 y
 * baja de 7 en 7 desde 0xF0), recortado a 0..255. Despues llama a
 * Sprite_SubeCuadro con su cuadro y lo dibuja. */
void Kain_DibujaTeleport(void)
{
    unsigned int t;
    int c;

    if (g_teleport_cuenta > 0) {
        t = g_efecto_kain->paso;
        if (t < 16) {
            c = t * 18 + 0x80;
        } else {
            c = 0xFF - (t - 16) * 15;
        }
    } else {
        t = g_efecto_kain->paso;
        if (t < 17) {
            c = t * 15 + 15;
        } else {
            c = 0xF0 - (t - 17) * 7;
        }
    }
    if (c >= 0x100) {
        c = 0xFF;
    } else if (c < 0) {
        c = 0;
    }
    g_kain->prim.r0 = c;
    g_kain->prim.g0 = c;
    g_kain->prim.b0 = c;
    g_kain->prim.r1 = c;
    g_kain->prim.g1 = c;
    g_kain->prim.b1 = c;
    g_kain->prim.r2 = c;
    g_kain->prim.g2 = c;
    g_kain->prim.b2 = c;
    g_kain->prim.r3 = c;
    g_kain->prim.g3 = c;
    g_kain->prim.b3 = c;
    Sprite_SubeCuadro(g_kain->pixeles, g_kain->fichas + g_kain->cuadro, 0, g_kain_bits == 8);
    DrawPrim(&g_kain->prim);
}

/* 0x800458CC: cuenta las entradas seguidas de g_mapa.casillas_azar con el primer byte
 * distinto de 0 (desde la 1, hasta 6) y, si hay al menos 2, pasa los dos
 * primeros bytes de una de ellas, elegida al azar, a Kain_PoneEnCasilla. */
void Kain_PoneAlAzar(void)
{
    int n;
    int k;

    n = 0;
    do {
        n++;
    } while (n < 6 && g_mapa.casillas_azar[n][0] != 0);
    if (n >= 2) {
        k = Azar_Entre(0, n - 1);
        Kain_PoneEnCasilla(g_mapa.casillas_azar[k][0], g_mapa.casillas_azar[k][1]);
    }
}

/* 0x80045950: carga la seccion 11 del mapa 6 (Mapa_CargaSeccion), llama a
 * Kain_PoneEnCasilla(0x2B, 0x47) y sube g_kain->vida al menos a la mitad de
 * vida_max. */
void Hechizo_CargaTeleport(void)
{
    Mapa_CargaSeccion(6, 11, CARGA_TEXTURAS, CANCION_SIEMPRE);
    Kain_PoneEnCasilla(0x2B, 0x47);
    if (g_kain->vida < g_kain->vida_max >> 1) {
        g_kain->vida = g_kain->vida_max >> 1;
    }
}

/* 0x800459B4: mueve el objeto en su direccion dir_golpe (pasos de g_avance_x y
 * g_avance_y) una distancia de paso * 1080, como mucho 3600 (y 3600 tambien
 * si paso es 0); hacia delante con avanza, hacia atras sin el. */
void Objeto_MuevePorPaso(Objeto *o, int avanza)
{
    int d;
    int dx;
    int dy;
    int n;
    int k;

    n = o->paso;
    k = o->dir_golpe;
    d = n * 1080;
    if (d <= 3600 && n != 0) {
        dx = (d * g_avance_x[k]) << 1;
        dy = (d * g_avance_y[k]) << 1;
    } else {
        dx = g_avance_x[k] * 7200;
        dy = g_avance_y[k] * 7200;
    }
    if (avanza != 0) {
        o->px += dx;
        o->py += dy;
    } else {
        o->px -= dx;
        o->py -= dy;
    }
}

/* 0x80045AA8: suma a g_kain->vida un tercio de vida_max. */
void Hechizo_CuraVida(void)
{
    g_kain->vida += g_kain->vida_max / 3;
}

/* 0x80045AE4: pone g_veneno a -1 (el valor que deja Kain_BajaVeneno al agotarse). */
void Hechizo_CuraVeneno(void)
{
    g_veneno = -1;
}

/* 0x80045AF8: pone espera, espera_cuenta y lento de obj a 600, realce a 30 y borra velocidad,
 * velocidad_paseo y velocidad_caza. Si tiene un modo, lo pasa a modo_guardado y lo deja en
 * MODO_NADA. */
void Hechizo_ParalizaObjeto(Objeto *obj)
{
    obj->realce = 30;
    obj->lento = obj->espera_cuenta = obj->espera = 600;
    obj->velocidad_paseo = 0;
    obj->velocidad_caza = 0;
    obj->velocidad = 0;
    if (obj->modo != MODO_NADA) {
        obj->modo_guardado = obj->modo;
        obj->modo = MODO_NADA;
    }
}

/* 0x80045B40: busca un hueco libre en g_mapa.objetos (el resultado no se usa) y
 * suma 1 a g_rastro_copias si es menor que 5. */
void Kain_AlargaRastro(void)
{
    Objeto *obj;
    int i;

    i = 0;
    obj = g_mapa.objetos;
    while (i < 32) {
        if (obj->estado == OBJETO_LIBRE) {
            break;
        }
        i++;
        obj++;
    }
    if (g_rastro_copias < 5) {
        g_rastro_copias++;
    }
}

/* 0x80045B98: recorre los objetos de g_mapa.objetos (hasta el primero libre o con CLASE_JEFE). Con
 * FRENA_TODOS y FRENA_EMPIEZA (que pone antes g_stoptime = 600) a los que tienen velocidad_paseo, y
 * con FRENA_UNO solo a sel, les copia de su plantilla g_mapa.plantillas[plantilla] velocidad,
 * velocidad_caza y velocidad_paseo (/ 4) y espera y espera_cuenta (* 4) y pone lento = g_stoptime
 * (igual con FRENA_EMPIEZA que con los demas, pero el original lo escribe dos veces). Si no hay
 * destello (g_destello), g_rastro_copias = 2. */
void Hechizo_FrenaObjetos(int modo, Objeto *sel)
{
    int i;
    Objeto *o;

    o = g_mapa.objetos;
    if (modo == FRENA_EMPIEZA) {
        g_stoptime = 600;
    }
    for (i = 0; i < 32 && o->estado != OBJETO_LIBRE && o->clase != CLASE_JEFE; i++, o++) {
        if (modo != FRENA_UNO) {
            if (o->velocidad_paseo != 0 || o->velocidad_caza != 0) {
                o->realce = 0x1E;
                o->velocidad = g_mapa.plantillas[o->plantilla].velocidad >> 2;
                o->velocidad_caza = g_mapa.plantillas[o->plantilla].velocidad_caza >> 2;
                o->velocidad_paseo = g_mapa.plantillas[o->plantilla].velocidad_paseo >> 2;
                o->espera_cuenta = o->espera = g_mapa.plantillas[o->plantilla].espera << 2;
                if (modo == FRENA_EMPIEZA) {
                    o->lento = g_stoptime;
                } else {
                    o->lento = g_stoptime;
                }
            }
        } else if (o == sel) {
            o->velocidad = g_mapa.plantillas[o->plantilla].velocidad >> 2;
            o->velocidad_caza = g_mapa.plantillas[o->plantilla].velocidad_caza >> 2;
            o->velocidad_paseo = g_mapa.plantillas[o->plantilla].velocidad_paseo >> 2;
            o->espera_cuenta = o->espera = g_mapa.plantillas[o->plantilla].espera << 2;
            o->lento = g_stoptime;
            o->modo = o->modo_guardado;
        }
    }
    if (g_destello == 0) {
        g_rastro_copias = 2;
    }
}

/* 0x80045DF8: llama a Kain_EntraEnObjeto(obj, 1) y a Sonido_TocaMuerteObjeto(obj) (un efecto de
 * sonido), pone obj en OBJETO_CAE y da valor a varios campos y variables. */
void Hechizo_PoseeDoble(Objeto *obj)
{
    Kain_EntraEnObjeto(obj, 1);
    Sonido_TocaMuerteObjeto(obj);
    obj->estado = OBJETO_CAE;
    obj->anim = ANIM_CAE;
    obj->dir = DIR_ABAJO;
    obj->dir_anim = DIR_ABAJO;
    obj->espera_cuenta = 0;
    obj->paso = 1;
    obj->quitado = QUITADO_CUERPO;
    obj->fase = FASE_NINGUNA;
    g_cuerpo_espera = 1;
    g_repel = 0;
}

/* 0x80045E6C: el efecto e mata al objeto: pierde la vida que le quede, mira hacia
 * abajo y durante 90 vueltas se ve parpadear el cuadro del golpe, que sale hacia
 * donde iba el efecto (Objeto_DibujaParpadeo). */
void Hechizo_RemataObjeto(Objeto *o, Efecto *e)
{
    o->dir_anim = DIR_ABAJO;
    o->dir = DIR_ABAJO;
    o->dir_golpe = DIR_ABAJO;
    o->cuadro_golpeado = Objeto_DaCuadroGolpeado(o);
    o->dir_golpe = e->dir;
    o->efecto = CUERPO_PARPADEA;
    o->vida = -1;
    o->quitado = QUITADO_CUERPO;
    o->parpadeo = 90;
}

/* 0x80045EE0: resta g_hechizo_coste[g_hechizo] a g_kain->energia y hace con obj
 * lo mismo que Hechizo_PoseeDoble, pero con Kain_EntraEnObjeto(obj, 0). */
void Hechizo_PoseeObjeto(Objeto *obj)
{
    g_kain->energia -= g_hechizo_coste[g_hechizo];
    Kain_EntraEnObjeto(obj, 0);
    Sonido_TocaMuerteObjeto(obj);
    obj->estado = OBJETO_CAE;
    obj->anim = ANIM_CAE;
    obj->dir = DIR_ABAJO;
    obj->dir_anim = DIR_ABAJO;
    obj->espera_cuenta = 0;
    obj->paso = 1;
    obj->quitado = QUITADO_CUERPO;
    obj->fase = FASE_NINGUNA;
    g_cuerpo_espera = 1;
    g_repel = 0;
}

/* 0x80045F80: pone el objeto obj en OBJETO_ATURDIDO (ANIM_ATURDIDO), mirando a DIR_ABAJO. */
void Hechizo_AturdeObjeto(Objeto *obj)
{
    obj->estado = OBJETO_ATURDIDO;
    obj->anim = ANIM_ATURDIDO;
    obj->dir_anim = DIR_ABAJO;
    obj->dir = DIR_ABAJO;
}

/* 0x80045FA0: lo que pasa cuando Kain se queda sin vida, un paso por llamada
 * (g_muriendo, que pone Kain_CompruebaVida).
 * - 0xAA y bajando de 1 en 1: la pantalla se funde con el TILE g_velo. En 2, si queda una carga de
 *   RESTORE (g_hechizo_cargas[HECHIZO_RESTORE]), la gasta y g_muerte_paso pasa a -1: suena la voz
 *   0x1BC, sale el dibujo de g_recogida_revive en la casilla de Kain y la cuenta vuelve hasta 0xAA,
 *   donde Kain se levanta con un quinto de su vida maxima y g_parpadeo = 240. Sin carga,
 *   g_fin_partida = 1.
 * - -1 (con FORMA_PROLOGO): al acabar su animacion para a los objetos y pone a su asesino
 *   (g_muerte_quien) en la primera casilla libre de las 7 x 7 de alrededor (Objeto_Reaparece),
 *   camino de la esquina de esas casillas. Pasa a -2.
 * - -2: a los 150 pasos vacia los dos mapas y lo manda hacia Kain; cuando llega (o a los 600),
 *   Objeto_EmpiezaCaida, que en el es rematarlo: en el cuadro 0x12 de su OBJETO_CAE suena el golpe
 *   en la casilla de Kain y en el 0x36 empieza otra vez la partida (Kain_PoneValoresIniciales y
 *   Juego_HaceTransicion). */
void Kain_Muere(void)
{
    RECT r;
    Objeto *o;
    Objeto *asesino;
    Objeto *q;
    int i, j;
    int libre;
    unsigned char x, y;

    if (g_muriendo == -2) {
        g_muerte_cuenta++;
        o = &g_mapa.objetos[g_muerte_quien];
        if ((g_muerte_llega == 0 && abs((o->px >> 16) - o->destino_x) < 5 && abs((o->py >> 16) - o->destino_y) < 5)
            || g_muerte_cuenta == 600) {
            Objeto_EmpiezaCaida(o);
            g_muerte_llega = 1;
        } else if (o->estado == OBJETO_CAE && o->paso == 0x36) {
            Kain_PoneValoresIniciales();
            Juego_HaceTransicion(VIDEO_ACT2);
            g_hora = 20;
            g_muriendo = 0;
        } else if (o->estado == OBJETO_CAE && o->paso == 0x12) {
            Sonido_TocaChoque();
            Sonido_TocaFlay(g_kain->x, g_kain->y);
        } else if (g_muerte_cuenta == 150) {
            Memoria_Borra(g_mapa.tipos, 80 * 80);
            Memoria_Borra(g_ocupacion, 80 * 80);
            o->destino_x = g_kain->x * 32 + 8;
            o->destino_y = g_kain->y * 32 + 4;
        }
    } else if (g_muriendo == -1) {
        if (g_kain->paso == g_kain_pasos[ACCION_MUERE] - 1 && g_kain->forma == FORMA_PROLOGO) {
            libre = 1;
            x = g_kain->x - 3;
            y = g_kain->y - 3;
            q = g_mapa.objetos;
            for (i = 0; i < 32; i++, q++) {
                if (q->tipo == PERSONAJE_ASESINO) {
                    g_muerte_quien = i;
                    asesino = q;
                } else if (q->estado != OBJETO_FUERA && q->estado != OBJETO_CAE) {
                    q->estado = OBJETO_ANDA;
                    q->modo = MODO_VA_Y_VIENE;
                    q->paso = 0;
                    q->ataque = ATAQUE_NINGUNO;
                    q->ataque2 = ATAQUE_NINGUNO;
                } else if (q->bit == 0xFFFF) {
                    break;
                }
            }
            for (i = 0; i < 7; i++) {
                for (j = 0; j < 7; j++) {
                    if (x + i >= 0 && x + i < 80 && y + j >= 0 && y + j < 80) {
                        if (libre && g_mapa.tipos[x + i][y + j] == CASILLA_LIBRE) {
                            Objeto_Reaparece(asesino, x + i, y + j, asesino->numero);
                            libre = 0;
                        }
                        g_mapa.tipos[x + i][y + j] = CASILLA_LIBRE;
                    }
                }
            }
            if (libre) {
                for (i = 0; i < 7; i++) {
                    for (j = 0; j < 7; j++) {
                        if (x + i >= 0 && x + i < 80 && y + j >= 0 && y + j < 80 && libre) {
                            Objeto_Reaparece(asesino, x + i, y + j, asesino->numero);
                            libre = 0;
                        }
                    }
                }
            }
            asesino->destino_x = x * 32 + 8;
            asesino->destino_y = y * 32 + 4;
            g_muriendo = -2;
            g_muerte_cuenta = 0;
            g_kain->vida = 100;
        }
    } else {
        if (g_muriendo == 0xAA) {
            if (g_muerte_paso == -1) {
                g_kain->estado = KAIN_ANDA;
                g_barra_vida_hecha = 0;
                g_muriendo = 0;
                g_muerte_revive = 0;
                g_kain->empuje = 0;
                g_muerte_paso = 1;
                g_kain->dir = DIR_ABAJO;
                g_kain->anim = DIR_ABAJO;
                g_kain->vida = g_kain->vida_max / 5;
                if (g_audio_activo != 0) {
                    Audio_Reanuda();
                }
                g_parpadeo = 240;
                return;
            }
            g_kain->dir = DIR_ABAJO;
            g_kain->anim = DIR_ABAJO;
            if (g_audio_activo != 0) {
                Audio_Pausa();
            }
        }
        if (g_muriendo >= 0x56) {
            g_velo.r0 = g_velo.g0 = g_velo.b0 = g_velo.b0 + g_muerte_paso * 2;
        }
        if (g_muriendo == 2) {
            if (g_hechizo_cargas[HECHIZO_RESTORE] != 0) {
                g_hechizo_cargas[HECHIZO_RESTORE]--;
                if (g_hechizo == HECHIZO_RESTORE) {
                    Marcador_DibujaElegido();
                }
                g_muerte_paso = -1;
                g_recogida_revive.x = g_kain->x;
                g_recogida_revive.y = g_kain->y;
                g_recogida_revive.salto = 1;
                g_recogida_revive.estado = RECOGIDA_TESORO3;
                g_recogida_revive.lado = 0;
                g_muerte_revive = 1;
                Audio_Empieza(0x1BC, AUDIO_VOZ);
                if (g_malek_fase == 100) {
                    g_malek_repite = 0;
                    g_malek_caidas = 0;
                    g_malek_y = g_mapa.objetos[g_malek_numero].py;
                }
                if (g_veneno != 0) {
                    g_veneno = 0;
                    g_barra_veneno = -1;
                    g_veneno_tinte = 0;
                    r.x = 0x380;
                    r.y = 0xDF;
                    r.w = 16;
                    r.h = 1;
                    Paleta_Tine(g_paleta_vida, 16, TINTE_VERDE, 0);
                    LoadImage(&r, (unsigned long *)g_paleta_trabajo);
                    DrawSync(0);
                    DrawPrim(&g_sprite_barra);
                }
            } else {
                g_fin_partida = 1;
                g_muriendo = 0;
            }
        }
        if (g_muriendo >= 2) {
            g_muriendo -= g_muerte_paso;
        }
        DrawPrim(&g_velo_modo);
        DrawPrim(&g_velo);
        if (g_muerte_revive != 0) {
            Sprite_SubeCuadro(g_kain->pixeles, &g_kain->fichas[g_kain->cuadro], 0, g_kain_bits == 8);
            DrawPrim(&g_kain->prim);
            Recogida_DibujaObjeto(&g_recogida_revive, 1);
        }
    }
}

/* 0x80046790: oscurece el TILE g_velo (r0 = g0 = b0 = b0 - 5) y resta 1 a g_velo_cuenta. Pone los
 * entornos del bufer activo y dibuja su sprite en x 0xF0. Mientras g_velo_cuenta no llegue a 0
 * dibuja tambien g_velo_modo y g_velo, cambia de bufer y espera a DrawSync. Al llegar a 0 cambia de
 * bufer, llama a Marcador_CargaImagenes(MARCADOR_IMAGENES), a Marcador_DibujaElegido si g_hechizo
 * >= 0 y, segun Kain->forma, g_voces_ultima/g_voces_primera, g_audio_tipo y g_volumen_voz, a
 * Audio_Empieza. */
void Pantalla_QuitaVelo(void)
{
    g_velo.r0 = g_velo.g0 = g_velo.b0 = g_velo.b0 - 5;
    g_velo_cuenta--;
    if (g_velo_cuenta != 0) {
        PutDrawEnv(&g_bufer->draw);
        PutDispEnv(&g_bufer->disp);
        g_bufer->sprite.u0 = 0;
        g_bufer->sprite.v0 = 0;
        g_bufer->sprite.x0 = 0xF0;
        g_bufer->sprite.y0 = 0;
        DrawPrim(&g_bufer->sprite);
        DrawPrim(&g_velo_modo);
        DrawPrim(&g_velo);
        Pantalla_CambiaBufer();
        Pantalla_CopiaVisible();
        DrawSync(0);
    } else {
        PutDrawEnv(&g_bufer->draw);
        PutDispEnv(&g_bufer->disp);
        g_bufer->sprite.u0 = 0;
        g_bufer->sprite.v0 = 0;
        g_bufer->sprite.x0 = 0xF0;
        g_bufer->sprite.y0 = 0;
        DrawPrim(&g_bufer->sprite);
        Pantalla_CambiaBufer();
        Pantalla_CopiaVisible();
        Marcador_CargaImagenes(MARCADOR_IMAGENES);
        if (g_hechizo >= 0) {
            Marcador_DibujaElegido();
        }
        if ((g_kain->forma != FORMA_MURCIELAGO && g_voces_primera == g_voces_ultima && g_audio_tipo == AUDIO_MUSICA)
            || g_volumen_voz == 0) {
            Audio_Empieza(g_mapa.musica, AUDIO_MUSICA);
        }
    }
}

/* 0x8004698C: busca en las 64 primeras entradas de g_efectos una libre (EFECTO_LIBRE) y prepara en
 * ella el efecto de Efecto_PreparaMancha en la posicion de o. */
void Efecto_PoneMancha(Objeto *o)
{
    Efecto *e;
    int i;

    e = g_efectos;
    for (i = 0; i < 0x40; i++, e++) {
        if (e->estado == EFECTO_LIBRE) {
            break;
        }
    }
    Efecto_PreparaMancha(o, e);
}

/* 0x800469D8: prepara el efecto e (PROYECTIL_MANCHA, EFECTO_MANCHA) en la posicion del objeto o,
 * con su POLY_FT4 de 60 x 30 (desde (0, 0x8C)) y la pagina g_inv_paginas[9]. En las 3 x 3 casillas
 * alrededor golpea a los objetos de g_ocupacion (no Kain ni o mismo; si se pueden golpear) con
 * Objeto_RecibeAtaque(CUERPO_SE_DESHACE, 200, 0) y marca con CASILLA_MANCHA las casillas libres de
 * g_mapa.tipos. */
void Efecto_PreparaMancha(Objeto *o, Efecto *e)
{
    Objeto *p;
    int dx;
    int dy;
    int x;
    int y;
    int v;

    e->px = o->px;
    e->py = o->py;
    e->cuadro = -1;
    e->estado = EFECTO_MANCHA;
    e->lanzador = NUMERO_KAIN;
    ANGULO(e) = 0;
    e->dir = DIR_ARRIBA;
    e->tipo = PROYECTIL_MANCHA;
    e->prim.tpage = g_inv_paginas[9];
    e->prim.clut = 0x3730;
    BRILLO(e) = 0x708;
    e->avisado = o->x;
    CUENTA(e) = o->y;
    e->prim.v0 = 0x8C;
    e->prim.v1 = 0x8C;
    e->prim.u0 = 0;
    e->prim.u1 = 0x3C;
    e->prim.u2 = 0;
    e->prim.v2 = 0xAA;
    e->prim.u3 = 0x3C;
    e->prim.v3 = 0xAA;
    for (dx = -1; dx < 2; dx++) {
        for (dy = -1; dy < 2; dy++) {
            x = (e->px >> 21) + dx;
            y = (e->py >> 21) + dy;
            if (x >= 0 && x < 80 && y >= 0 && y < 80) {
                v = g_ocupacion[x][y];
                if (v != 0 && v != NUMERO_KAIN && v != o->numero) {
                    p = &g_mapa.objetos[v - 1];
                    if (p->clase != CLASE_JEFE && p->estado < 10
                        && !(p->banderas & (BANDERA_TRAMPA | BANDERA_INVULNERABLE)) && p->tipo != PERSONAJE_SOMBRA) {
                        Objeto_RecibeAtaque(p, CUERPO_SE_DESHACE, 200, 0);
                    }
                    if (g_mapa.tipos[x][y] == CASILLA_LIBRE) {
                        g_mapa.tipos[x][y] = CASILLA_MANCHA;
                    }
                } else {
                    if (g_mapa.tipos[x][y] == CASILLA_LIBRE) {
                        g_mapa.tipos[x][y] = CASILLA_MANCHA;
                    }
                }
            }
        }
    }
}

/* 0x80046C08: efecto e que cuenta fuerza hacia atras desde 0x708: mientras esta por encima de 0x690
 * crece ((0x708 - fuerza) / 2 x / 4), luego queda en 60 x 30; al llegar a 0 se libera
 * (EFECTO_LIBRE) y borra las CASILLA_MANCHA de g_mapa.tipos en las 3 x 3 casillas de alrededor.
 * Coloca su POLY_FT4 con Poligono_ColocaFT4 (tamano escalado por g_escala) y lo dibuja; por debajo
 * de 0x20 se desvanece (Poligono_DibujaGrisFT4), con clut 0x3770 y pagina (0x300, 0) desde 0x1F. */
void Efecto_AnimaMancha(Efecto *e)
{
    POLY_FT4 *p;
    int w;
    int h;
    int i;
    int j;
    int x;
    int y;

    p = &e->prim;
    if (--BRILLO(e) >= 0x690) {
        w = (0x708 - BRILLO(e)) >> 1;
        h = (0x708 - BRILLO(e)) >> 2;
    } else {
        w = 0x3C;
        h = 0x1E;
        if (BRILLO(e) == 0) {
            e->estado = EFECTO_LIBRE;
            for (i = -1; i < 2; i++) {
                for (j = -1; j < 2; j++) {
                    x = (e->px >> 21) + i;
                    y = (e->py >> 21) + j;
                    if (x >= 0 && x < 80 && y >= 0 && y < 80 && g_mapa.tipos[x][y] == CASILLA_MANCHA) {
                        g_mapa.tipos[x][y] = CASILLA_LIBRE;
                    }
                }
            }
        }
    }
    Poligono_ColocaFT4(p, e->px - (w >> 1), e->py - (h >> 1), (w * g_escala) >> 12,
                  (h * g_escala) >> 12, 0);
    if (BRILLO(e) >= 0x20) {
        DrawPrim(p);
    } else {
        if (BRILLO(e) >= 0x1F) {
            p->clut = 0x3770;
            p->tpage = GetTPage(COLORES_8BITS, MEZCLA_SUMA, 0x300, 0);
        }
        Poligono_DibujaGrisFT4(p, BRILLO(e) << 3);
    }
}

/* 0x80046DB4: copia la entrada n de la tabla g_proyectiles_datos en los campos del objeto o
 * (disparo_velocidad, disparo_acel_x, disparo_acel_y, disparo_duracion, disparo_busca,
 * disparo_persigue, unk8B y unk28). El byte dano va a fuerza con ATAQUE_DISPARA y a fuerza2 si no. */
inline void Malek_PoneProyectil(Objeto *o, unsigned char n)
{
    Disparo *e;

    e = &g_proyectiles_datos[n];
    o->disparo_velocidad = e->velocidad;
    o->disparo_acel_x = e->acel_x;
    o->disparo_acel_y = e->acel_y;
    o->disparo_duracion = e->duracion;
    o->disparo_busca = e->busca;
    o->disparo_persigue = e->persigue;
    o->unk8B = e->unkA;
    o->unk28 = e->unkC;
    if (o->ataque == ATAQUE_DISPARA) {
        o->fuerza = e->dano;
    } else {
        o->fuerza2 = e->dano;
    }
}

/* 0x80046E5C: ataque de Malek (o): elige al azar (rand) la entrada 0 o 1 de g_proyectiles_datos
 * (Malek_PoneProyectil, aqui dentro) y prueba con Efecto_LanzaObjeto las 3 direcciones vecinas de
 * o->dir (o solo la misma con la entrada 1), dejando la diferencia en g_abanico_dir y
 * g_abanico_fila. Al final deja dir como estaba. */
void Malek_DisparaAbanico(Objeto *o)
{
    unsigned char orden[9] = {0, 1, 2, 3, 4, 3, 2, 1, 0};
    unsigned char vecinas[8][3] = {
        {0, 7, 1}, {1, 0, 2}, {2, 1, 3}, {3, 2, 4},
        {4, 3, 5}, {5, 4, 6}, {6, 5, 7}, {7, 6, 0},
    };
    int i;
    int d;
    int a;
    int n;

    d = o->dir;
    if (d >= 8) {
        d = 0;
    }
    if (rand() & 1) {
        n = 3;
        a = PROYECTIL_MALEK;
        Malek_PoneProyectil(o, 0);
    } else {
        n = 1;
        a = PROYECTIL_MALEK2;
        Malek_PoneProyectil(o, 1);
    }
    for (i = 0; i < n; i++) {
        o->dir = vecinas[d][i];
        o->dir_anim = orden[o->dir];
        g_abanico_dir = vecinas[d][0] - vecinas[d][i];
        g_abanico_fila = orden[vecinas[d][0]] - orden[vecinas[d][i]];
        Efecto_LanzaObjeto(o, a & 0xFF, 0);
    }
    o->dir = d;
    o->dir_anim = orden[o->dir];
    g_abanico_dir = 0;
    g_abanico_fila = 0;
}

/* 0x800471A0: copia g_beguile_pixeles y g_beguile_fichas a la estructura
 * g_beguile_datos, prepara su POLY_GT4 (semitransparente, con la pagina de 16
 * bits en (0x340, 0) y la paleta 0x3EB0), llama a Hechizo_CargaBeguile y a
 * Paleta_Sube con la fila de VRAM (0x300, 0xFA, 0x100, 1). */
void Hechizo_PreparaBeguile(void)
{
    RECT r;

    g_beguile_datos->pixeles = g_beguile_pixeles;
    g_beguile_datos->fichas = g_beguile_fichas;
    Poligono_IniciaGT4(&g_beguile_datos->prim, 1, 1);
    Poligono_PreparaGT4(&g_beguile_datos->prim, GetTPage(COLORES_8BITS, MEZCLA_MITAD, 0x340, 0), 0, 1);
    g_beguile_datos->prim.clut = 0x3EB0;
    Hechizo_CargaBeguile();
    r.x = 0x300;
    r.y = 0xFA;
    r.w = 0x100;
    r.h = 1;
    Paleta_Sube(&r);
}

/* 0x80047254: avanza la animacion de g_beguile_datos (77 pasos, 7 por cuadro),
 * coloca su POLY_GT4 sobre Kain con la ficha del cuadro (Poligono_ColocaCuadroGT4), sube
 * sus pixeles (Sprite_SubeCuadroCeros) y lo dibuja. pixeles son los pixeles y fichas las
 * fichas. */
void Hechizo_DibujaBeguile(void)
{
    short s;

    s = g_beguile_datos->cuadro + 1;
    s %= 77;
    g_beguile_datos->cuadro = s;
    Poligono_ColocaCuadroGT4(&g_beguile_datos->prim, g_kain->px, g_kain->py, g_beguile_datos->fichas + s / 7);
    Sprite_SubeCuadroCeros(g_beguile_datos->pixeles, g_beguile_datos->fichas + g_beguile_datos->cuadro / 7, 0, 1);
    DrawPrim(&g_beguile_datos->prim);
}

/* 0x8004737C: carga BEGUILE.SDR (Sprite_AbreArchivo) y procesa con Sprite_LeeAbierto los
 * pixeles y las fichas pixeles y fichas de g_beguile_datos. */
void Hechizo_CargaBeguile(void)
{
    char nombre[80] = "BEGUILE.SDR";

    DrawSync(0);
    Sprite_AbreArchivo(nombre);
    Sprite_LeeAbierto(g_beguile_datos->pixeles, g_beguile_datos->fichas, -1);
}
