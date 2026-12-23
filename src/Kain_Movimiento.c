/* 0x80026590-0x8002B6FC: Kain en el mapa: el mando, las casillas especiales, las senales, la
 * camara, el suelo, moverse, saltar y golpear. */
#include "funciones.h"

unsigned char g_kain_golpea; /* 1 si Kain esta dando un golpe en este paso (Kain_Mueve) */

/* 0x80026590: empieza el destello con el que Kain salta de sitio (g_destello, 96
 * vueltas): mientras dura no hay rastro, y sus copias se guardan. */
inline void Kain_EmpiezaDestello(void)
{
    g_rastro_guardadas = g_rastro_copias;
    g_rastro_copias = 0;
    g_destello = 0x60;
}

/* 0x800265BC: un paso del mando (Mando_Lee) y de lo que Kain hace con el:
 * - mientras hay escena (g_mando_bloqueado) borra los botones y no hace nada mas;
 * - boton g_boton_accion: Casilla_Activa en su casilla; L1 (PADL1): acerca o
 *   aleja la camara (escala g_escala de 0x980 a 0x1000, de 0x80 en 0x80);
 * - paso propio de la lucha, g_jefe: Azimuth, Moebius, Mortanius, Unspoken y DeJoule;
 * - boton g_boton_ataque: ataca (KAIN_GOLPEA) o encadena el golpe siguiente
 *   (golpe), segun la forma;
 * - boton g_boton_hechizo: con FORMA_LOBO salta si puede (Kain_PreparaSalto,
 *   KAIN_HECHIZO); si no, lanza el hechizo (Hechizo_Usa; con FORMA_POSEIDO,
 *   Kain_VuelveASuCuerpo).
 * Devuelve 0. */
int Kain_AtiendeMando(void)
{
    int y;
    int n;

    Mando_Lee();
    if (g_sacude != 0) {
        Camara_Sacude();
    }
    if (g_voz_escena != 0) {
        Voz_SigueEscena();
    } else if (g_volumen_voz == 0) {
        g_mando_bloqueado = 0;
    }
    if (g_mando_bloqueado != 0) {
        g_botones = 0;
        return 0;
    }
    g_camara_prisa = 0;
    if (g_botones & g_boton_accion) {
        Casilla_Activa(g_kain->x, g_kain->y, 1);
    }
    if ((g_botones & PADL1) && !(g_botones_antes & PADL1) && g_zoom == 0) {
        if (g_escala > 0x980) {
            g_zoom = -1;
        } else {
            g_zoom = 1;
        }
    }
    if (g_zoom != 0) {
        g_escala += g_zoom * 128;
        if (g_escala < 0x980) {
            g_escala = 0x980;
            g_zoom = 0;
        } else if (g_escala > 0x1000) {
            g_escala = 0x1000;
            g_zoom = 0;
        }
        Camara_Recorta();
    }
    if (g_jefe != JEFE_NINGUNO) {
        if (g_jefe == JEFE_AZIMUTH && g_azimuth_muerta == 0) {
            if (g_azimuth_voces < 3 && rand() % 500 == 1) {
                long v[3] = { 16, 17, 18 };

                Voz_Encola(v[g_azimuth_voces]);
                g_azimuth_voces++;
            }
            Azimuth_EsquivaEfectos();
            y = g_kain->py >> 21;
            if (y == 33) {
                n = rand() & 1;
                Azimuth_LlamaAyudante(n | 2);
                if (rand() & 1) {
                    Azimuth_LlamaAyudante(n == 0 ? 3 : 2);
                }
            } else if (y == 17) {
                n = rand() & 1;
                Azimuth_LlamaAyudante(n);
                if (rand() & 1) {
                    Azimuth_LlamaAyudante(n ^ 1);
                }
            }
        } else if (g_jefe == JEFE_DEJOULE && g_dejoule_senal == 0) {
            if (g_kain->py >> 21 == 47) {
                Senal_Cambia(0x322, SENAL_ENCIENDE);
                g_dejoule_senal = 1;
            }
        } else if (g_jefe == JEFE_MOEBIUS) {
            Moebius_Avanza();
        } else if (g_jefe == JEFE_MORTANIUS) {
            Mortanius_Avanza();
        } else if (g_jefe == JEFE_UNSPOKEN) {
            Unspoken_Avanza();
        }
    }
    if (g_botones & g_boton_ataque) {
        if (g_kain->estado == KAIN_ANDA) {
            if (g_kain->forma < FORMA_NIEBLA && g_kain->empuje <= 0) {
                g_kain->estado = KAIN_GOLPEA;
                g_kain->accion = ACCION_GOLPEA;
                g_kain->paso = g_kain->golpe = 0;
                if (g_kain->forma == FORMA_ESPADA_ALMAS && g_kain->energia == 0) {
                    g_kain->golpe = 1;
                }
            } else if ((g_kain->forma == FORMA_PROLOGO || g_kain->forma == FORMA_POSEIDO)
                       && g_kain->estado != KAIN_GOLPEA
                       && g_kain->empuje <= 0) {
                g_kain->estado = KAIN_GOLPEA;
                g_kain->accion = ACCION_GOLPEA;
                g_kain->paso = 0;
                g_kain->ya_lanzo = 0;
            }
        } else if (g_boton_nuevo != 0 && g_kain->estado == KAIN_GOLPEA) {
            switch (g_kain->forma) {
            case FORMA_ESPADA:
            case FORMA_ESPADA_FUEGO:
                switch (g_kain->golpe) {
                case 0:
                    if (g_kain->paso > 12) {
                        g_kain->paso = 1;
                        g_kain->golpe++;
                    }
                    break;
                case 1:
                    if (g_kain->paso > 8) {
                        g_kain->golpe++;
                        g_kain->paso = 1;
                    }
                    break;
                case 2:
                    if (g_kain->paso > 8) {
                        g_kain->paso = 1;
                        g_kain->golpe++;
                        Sonido_TocaVictoria();
                    }
                    break;
                }
                break;
            case FORMA_MAZA:
                if (g_kain->golpe == 0 && g_kain->paso > 15) {
                    g_kain->paso = 1;
                    g_kain->golpe++;
                    Sonido_TocaVictoria();
                }
                break;
            case FORMA_HACHA:
                switch (g_kain->golpe) {
                case 0:
                    g_hachas_cuenta++;
                    if (g_kain->paso > 15) {
                        g_kain->paso = 1;
                        g_kain->golpe++;
                    }
                    break;
                case 1:
                    g_hachas_cuenta++;
                    if (g_kain->paso > 11) {
                        g_kain->golpe += 2;
                        g_kain->paso = 1;
                        Sonido_TocaVictoria();
                    }
                    break;
                default:
                    g_hachas_cuenta++;
                    break;
                }
                if (g_hachas_cuenta > 5 && g_kain->golpe < 5) {
                    g_parte_paso[PARTE_GOLPES] = 9;
                    g_kain->golpe = 5;
                    Sonido_TocaVictoria();
                }
                break;
            }
        }
    }
    if (g_botones & g_boton_hechizo) {
        if (g_kain->estado < KAIN_CAMBIA || g_kain->estado > KAIN_DE_DISFRAZ) {
            if (g_kain->forma == FORMA_LOBO && g_kain->estado != KAIN_GOLPEA && g_kain->estado != KAIN_HECHIZO
                && g_kain->empuje <= 0) {
                if (Kain_PreparaSalto(Mando_Direccion(g_botones) != DIR_NINGUNA) != 0) {
                    g_kain->estado = KAIN_HECHIZO;
                    g_kain->accion = ACCION_HECHIZO;
                    g_kain->paso = 0;
                    g_kain->golpe = 1;
                    Sonido_TocaGrunido();
                }
            } else if (g_boton_nuevo != 0) {
                if (g_kain->forma != FORMA_POSEIDO) {
                    if (g_kain->forma != FORMA_HACHA && g_kain->forma != FORMA_ESPADA_ALMAS
                        && g_kain->forma < FORMA_LOBO && g_hechizo >= 0) {
                        Hechizo_Usa();
                    }
                } else {
                    Kain_VuelveASuCuerpo();
                }
            }
        }
    }
    return 0;
}

/* 0x80026E58: lo que hace la casilla especial (x, y) del mapa cuando Kain la
 * pisa, segun su tipo:
 * - ESPECIAL_VIAJE: lo lleva a otro sitio (Kain_Viaja). ESPECIAL_VIAJE_TRUCO:
 *   igual, pero solo tras TRUCO_VIDEOS (g_truco). ESPECIAL_VIAJE_DESTELLO:
 *   igual, pero antes hay un destello (de TELEPORT_DESTELLA a TELEPORT_VIAJA).
 * - ESPECIAL_VOZ: dice su voz o, con regla distinta de 0xFFFF, prepara una
 *   imagen (IMAGEN_VP, numero en g_imagen_vp; Pantalla_MuestraVP).
 *   ESPECIAL_IMAGEN: igual, con IMAGEN_MVP. Solo la primera vez, o al pulsar el
 *   boton g_boton_accion.
 * - ESPECIAL_REGLA: aplica su regla (Regla_Aplica) si flags es 0.
 * Kain->casilla_hecha vale 1 mientras sigue en la casilla, para que no se repita; si a2 no es 0 la
 * mira igual. Devuelve 0x17 si ha cambiado de sitio y si no 0. */
int Casilla_Activa(int x, int y, int a2)
{
    CasillaEspecial *e;
    int r;
    int v;
    int voz;

    r = 0;
    if (x > 0 && x < 79 && y > 0 && y < 79) {
        v = g_mapa.especial[x][y];
        if (v != 0xFF) {
            if (g_kain->casilla_hecha == 0 || a2 != 0) {
                e = &g_mapa.especiales[v];
                switch (e->tipo) {
                case ESPECIAL_VIAJE:
                    if (g_kain->casilla_hecha == 0) {
                        Kain_Viaja((DestinoMapa *)e);
                        r = 0x17;
                    }
                    break;
                case ESPECIAL_VIAJE_DESTELLO:
                    if (g_kain->casilla_hecha == 0) {
                        if (g_kain->teleport == TELEPORT_NO) {
                            Sonido_TocaEn(SONIDO_TELE, 0x400, g_kain->x, g_kain->y);
                            g_kain->teleport = TELEPORT_DESTELLA;
                            Kain_EmpiezaDestello();
                        } else if (g_kain->teleport == TELEPORT_VIAJA) {
                            Sonido_TocaEn(SONIDO_TELE, 0x400, g_kain->x, g_kain->y);
                            Kain_Viaja((DestinoMapa *)e);
                            r = 0x17;
                        }
                    }
                    break;
                case ESPECIAL_VOZ:
                    if (e->hecho == 0
                    || ((g_botones & g_boton_accion) && g_boton_nuevo != 0
                        && g_audio_tipo == AUDIO_MUSICA && g_voces_primera == g_voces_ultima)) {
                        if (e->nivel != 0) {
                            Plano_DescubreSecciones(e->nivel);
                        }
                        if (e->regla == 0xFFFF) {
                            voz = e->voz;
                            if (voz != 0xFFFE && g_volumen_voz != 0) {
                                Casilla_ApuntaHecha(e);
                                Voz_Encola(voz);
                            }
                        } else {
                            Casilla_ApuntaHecha(e);
                            g_imagen_visible = IMAGEN_VP;
                            g_imagen_vp = e->regla;
                            if (e->voz != 0xFFFE && g_volumen_voz != 0) {
                                g_imagen_voz = e->voz;
                            }
                        }
                    }
                    break;
                case ESPECIAL_IMAGEN:
                    if (e->hecho == 0
                    || ((g_botones & g_boton_accion) && g_boton_nuevo != 0
                        && g_audio_tipo == AUDIO_MUSICA && g_voces_primera == g_voces_ultima)) {
                        if (e->voz != 0xFFFE && g_volumen_voz != 0) {
                            g_imagen_voz = e->voz;
                        }
                        g_imagen_visible = IMAGEN_MVP;
                        g_imagen_vp = e->regla;
                        Casilla_ApuntaHecha(e);
                    }
                    break;
                case ESPECIAL_REGLA:
                    if (g_kain->casilla_hecha == 0) {
                        Regla *c;

                        c = &g_mapa.reglas[e->regla];
                        if (c->flags == 0) {
                            Regla_Aplica(e, c);
                        }
                    }
                    break;
                case ESPECIAL_VIAJE_TRUCO:
                    if (g_viaja_sin_truco != 0 || g_truco == TRUCO_VIDEOS) {
                        Kain_Viaja((DestinoMapa *)e);
                        r = 0x17;
                    }
                    break;
                }
                if (g_kain->teleport != TELEPORT_DESTELLA) {
                    g_kain->casilla_hecha = 1;
                }
            }
        } else {
            g_kain->casilla_hecha = 0;
        }
    }
    return r;
}

/* 0x800272A8: lleva a Kain al destino d: Kain_PoneEnCasilla(x, y) y, si el mapa o la
 * seccion cambian, carga la seccion (Mapa_CargaSeccion). Despues vacia su casilla
 * en el mapa g_mapa.tipos. */
void Kain_Viaja(DestinoMapa *d)
{
    Kain_PoneEnCasilla(d->x, d->y);
    if (d->mapa != g_num_mapa || d->seccion != g_seccion) {
        Mapa_CargaSeccion(d->mapa, d->seccion, CARGA_NORMAL, CANCION_SI_CAMBIA);
    }
    g_mapa.tipos[g_kain->x][g_kain->y] = CASILLA_LIBRE;
}

/* 0x8002734C: aplica la regla c a la casilla especial e (la llama
 * Regla_RevisaLuna), salvo si su estado tiene REGLA_UNA_VEZ y REGLA_PUESTA:
 * suena Sonido_TocaUnlock, cambia REGLA_PUESTA y su bit de g_reglas_puestas;
 * con REGLA_SECRETO suma 1 a Kain->secretos y suena SONIDO_CHOIR2; pone en la
 * casilla de e el valor que toca, llama a Senal_Cambia(id, 2) y
 * Senal_CompruebaFinal(1) y, si quita_tipo no es 0xFF, a
 * Objeto_QuitaTipo(quita_tipo). */
void Regla_Aplica(CasillaEspecial *e, Regla *c)
{
    int n;
    int b;

    n = c->bit >> 3;
    b = c->bit & 7;
    if ((c->estado & REGLA_UNA_VEZ) && (c->estado & REGLA_PUESTA)) {
        return;
    }
    Sonido_TocaUnlock();
    c->estado ^= REGLA_PUESTA;
    g_reglas_puestas[n] ^= 1 << b;
    if (c->estado & REGLA_SECRETO) {
        g_kain->secretos++;
        Sonido_Toca(SONIDO_CHOIR2, 0x980, g_volumen_voz, g_volumen_voz);
    }
    g_mapa.dibujos[e->fila][e->col] = c->valor[(c->estado & REGLA_PUESTA) != 0];
    Senal_Cambia(c->id, SENAL_INVIERTE);
    Senal_CompruebaFinal(1);
    if (c->quita_tipo != 0xFF) {
        Objeto_QuitaTipo(c->quita_tipo);
    }
}

/* 0x8002749C: en las entradas de g_mapa.luces activas (parpadeo) con senal == v
 * (hasta la primera libre), cambia LUZ_ENCENDIDA segun modo (SENAL_). */
inline void Luz_CambiaGrupo(short v, int modo)
{
    Luz *e;
    int i;

    e = g_mapa.luces;
    for (i = 0; i < 64; i++) {
        if (e->clase < 0) {
            return;
        }
        if (e->parpadeo && e->senal == v) {
            if (modo == SENAL_INVIERTE) {
                e->estado ^= LUZ_ENCENDIDA;
            } else if (modo) {
                e->estado |= LUZ_ENCENDIDA;
            } else if (e->estado & LUZ_ENCENDIDA) {
                e->estado ^= LUZ_ENCENDIDA;
            }
        }
        e++;
    }
}

/* 0x8002753C: cambia el bit n de la tabla g_senales (Senal_EstaPuesta lo lee):
 * segun modo (SENAL_). Despues aplica el cambio:
 * - Entradas de g_mapa.relojes con ese bit: las activas reinician su tiempo si el
 *   bit queda encendido; las paradas ponen el dibujo (g_mapa.dibujos) y la
 *   marca (g_mapa.tipos) que tocan a su casilla.
 * - Las luces de esa senal se encienden o se apagan (Luz_CambiaGrupo).
 * - Seis bits tienen una voz propia (Voz_Encola) al encenderse; el 0x467
 *   ademas llama a Juego_HaceTransicion(0xD). */
void Senal_Cambia(short n, int modo)
{
    Reloj *t;
    int k;
    int b;
    int v;
    int i;

    k = n >> 3;
    b = n & 7;
    switch (modo) {
    case SENAL_APAGA:
        g_senales[k] &= ~(1 << b);
        break;
    case SENAL_ENCIENDE:
        g_senales[k] |= 1 << b;
        break;
    case SENAL_INVIERTE:
        g_senales[k] ^= 1 << b;
        break;
    }
    v = Senal_EstaPuesta(n);
    if (v != 0) {
        for (i = 0, t = g_mapa.relojes; i < 100; i++, t++) {
            if (n == t->bit && t->activo != 0) {
                t->tiempo = t->espera_inicio;
                if (t->repite == 0) {
                    t->cuenta = 0;
                }
            }
        }
    }
    for (i = 0, t = g_mapa.relojes; i < 100; i++, t++) {
        if (n == t->bit && t->activo == 0) {
            g_mapa.dibujos[t->fila][t->col] = t->valor[v];
            g_mapa.tipos[t->fila][t->col] = t->marca[v];
        }
    }
    Luz_CambiaGrupo(n, modo);
    if ((g_senales[k] >> b) & 1) {
        switch (n) {
        case 0x273:
            Voz_Encola(0xB5);
            break;
        case 0x276:
            Voz_Encola(0xB6);
            break;
        case 0x27B:
            Voz_Encola(0xB7);
            break;
        case 0x27C:
            Voz_Encola(0xB9);
            break;
        case 0x467:
            Voz_Encola(0xA);
            Juego_HaceTransicion(VIDEO_ACT16);
            break;
        case 0x32:
            Voz_Encola(0x109);
            break;
        }
    }
}

/* 0x8002789C: pone en el mapa el valor de cada entrada de g_mapa.relojes segun
 * su bit (Senal_EstaPuesta), llama a Senal_CompruebaFinal(0), pone en el mapa
 * las de ESPECIAL_REGLA segun su regla de g_mapa.reglas (Regla_EstaPuesta) y
 * recalcula LUZ_ENCENDIDA en las luces (g_mapa.luces). */
void Mapa_AplicaSenales(void)
{
    Luz *o;
    Reloj *t;
    CasillaEspecial *e;
    Regla *c;
    int i;
    int j;
    int b;
    int v;
    unsigned char x;

    o = g_mapa.luces;
    for (i = 0, t = g_mapa.relojes; i < 100; i++, t++) {
        if (t->bit == -1) {
            continue;
        }
        b = Senal_EstaPuesta(t->bit);
        if (t->espera_inicio != 0 || t->espera_en1 != 0 || t->espera_en0 != 0) {
            t->activo = 1;
            if (b != 0 && t->repite != 0) {
                t->tiempo = t->espera_inicio;
            }
        } else {
            t->activo = 0;
        }
        if (t->repite != 0) {
            b = 0;
        }
        g_mapa.dibujos[t->fila][t->col] = t->valor[b];
        g_mapa.tipos[t->fila][t->col] = t->marca[b];
    }
    Senal_CompruebaFinal(0);
    for (i = 0; i < 80; i++) {
        for (j = 0; j < 80; j++) {
            v = g_mapa.especial[i][j];
            if (v == 0xFF) {
                continue;
            }
            e = &g_mapa.especiales[v];
            if (e->tipo != ESPECIAL_REGLA) {
                continue;
            }
            c = &g_mapa.reglas[e->regla];
            g_mapa.dibujos[e->fila][e->col] = c->valor[Regla_EstaPuesta(c->bit)];
            if (Regla_EstaPuesta(c->bit)) {
                c->estado |= REGLA_PUESTA;
            } else {
                c->estado &= REGLA_UNA_VEZ | REGLA_SECRETO | REGLA_PUESTA;
            }
        }
    }
    for (i = 0; i < 64; i++, o++) {
        if (o->clase < 0) {
            break;
        }
        if (o->senal != -1) {
            x = Senal_EstaPuesta(o->senal);
            if (o->estado & LUZ_AL_REVES) {
                x ^= 1;
            }
            o->estado = (x << 1) | (o->estado & LUZ_AL_REVES);
        } else {
            o->estado |= o->estado << 1;
        }
    }
}

/* 0x80027B8C: para cada ESPECIAL_REGLA de g_mapa.especiales cuya regla tiene ACTIVA_LUNA, pone en
 * su casilla de g_mapa.dibujos el valor que corresponde al bit de la regla (Regla_EstaPuesta) y
 * llama a Regla_Aplica cuando no coincide con que sea una noche (TRAMO_NOCHE) de LUNA_LLENA. Al
 * final, Senal_CompruebaFinal(0). */
void Regla_RevisaLuna(void)
{
    CasillaEspecial *e;
    Regla *c;
    int i;

    for (i = 0, e = g_mapa.especiales; i < 255; i++, e++) {
        if (e->tipo != ESPECIAL_REGLA) {
            continue;
        }
        c = &g_mapa.reglas[e->regla];
        if (!(c->flags & ACTIVA_LUNA)) {
            continue;
        }
        g_mapa.dibujos[e->fila][e->col] = c->valor[Regla_EstaPuesta(c->bit)];
        if (Regla_EstaPuesta(c->bit)) {
            if (g_tramo_dia != TRAMO_NOCHE || g_luna != LUNA_LLENA) {
                Regla_Aplica(e, c);
            }
        } else {
            if (g_tramo_dia == TRAMO_NOCHE && g_luna == LUNA_LLENA) {
                Regla_Aplica(e, c);
            }
        }
    }
    Senal_CompruebaFinal(0);
}

/* 0x80027D00: 1 si la regla del bit dado ya se ha aplicado (g_reglas_puestas). */
int Regla_EstaPuesta(short bit)
{
    int n;
    int b;

    n = bit;
    n >>= 3;
    b = bit & 7;
    return (g_reglas_puestas[n] & (1 << b)) > 0;
}

/* 0x80027D2C: 1 si la senal del bit dado esta encendida (g_senales). Va en linea dentro
 * de Senal_CompruebaFinal. */
inline int Senal_EstaPuesta(short bit)
{
    int n;
    int b;

    n = bit;
    n >>= 3;
    b = bit & 7;
    return (g_senales[n] & (1 << b)) > 0;
}

/* 0x80027D58: si se cumplen las hasta 8 condiciones de g_mapa.condiciones (cada bit de
 * g_senales con el valor que pide; -1, sin condicion) pone el bit g_mapa.senal_final, y
 * si no lo quita (Senal_Cambia). Con a, si se cumplen y el bit ha cambiado,
 * suena Sonido_TocaSkey. No hace nada si g_mapa.senal_final es -1. */
void Senal_CompruebaFinal(int a)
{
    int ok;
    int i;
    Condicion *c;
    int antes;

    c = g_mapa.condiciones;
    ok = 1;
    antes = Senal_EstaPuesta(g_mapa.senal_final);
    if (g_mapa.senal_final == -1) {
        return;
    }
    for (i = 0; i < 8; i++, c++) {
        if (c->bit != -1) {
            if (Senal_EstaPuesta(c->bit) != c->valor) {
                ok = 0;
                break;
            }
        }
    }
    Senal_Cambia(g_mapa.senal_final, ok);
    if (ok == 1 && a != 0) {
        if (Senal_EstaPuesta(g_mapa.senal_final) != antes) {
            Sonido_TocaSkey();
        }
    }
}

/* 0x80027E98: pone el estado de Kain y las variables de la partida en sus
 * valores iniciales (tamano 0x21C, dano = 15, vida_max = 0x78, vida = 0x5A). */
void Kain_PoneValoresIniciales(void)
{
    Kain *k;
    Kain *j;

    g_kain->tipo_hechizo = CONJURO_PROPIO;
    k = g_kain;
    k->estado = KAIN_ANDA;
    k->velocidad = 0x21C;
    k->velocidad_normal = 0x21C;
    if (g_concept_intacto != 0) {
        g_kain->forma = FORMA_ESPADA;
    }
    g_vista_alto = 0xF0;
    j = g_kain;
    g_teleport_cuenta = -1;
    g_destino = DESTINO_PILARES;
    g_rapidas_elegida[RAPIDA_HECHIZOS] = g_rapidas_elegida[RAPIDA_OBJETOS] = g_rapidas_elegida[RAPIDA_FORMAS]
        = HUECO_NINGUNO;
    g_vista_x = 0;
    g_vista_y = 0;
    g_vista_px = 0;
    g_vista_py = 0;
    g_repel = 0;
    g_plano_zona = 0;
    g_marca_kain_cuenta = 0;
    g_plano_kain_x = 0;
    g_plano_kain_y = 0;
    j->dano = 15;
    j->vida_max = 0x78;
    j->tipo_hechizo = CONJURO_NINGUNO;
    j->defensa = 0;
    j->vida = 0x5A;
    j->energia_max = 0;
    j->energia = 0;
    g_kain->espera_normal = 1;
    g_tiempo_cantidad = 100;
    g_tormenta_cuenta = 20;
    g_tormenta_dura = 30;
    g_tormenta = 1;
    g_kain->espera = 1;
    g_kain->lento = 0;
    g_kain->espera_cuenta = 0;
    g_tormenta_luz = 16;
}

/* 0x80027FFC: reinicia a Kain (Memoria_Borra con 0xB8; vida 20 de 50, velocidad
 * = velocidad_normal = 0x21C, FORMA_PROLOGO, casilla (0, 0) y luego (0x18,
 * 0x1F) con Kain_PoneEnCasilla) y las variables de la partida, como
 * Kain_PoneValoresIniciales. Llama a Hechizo_VaciaPropio y
 * Hechizo_BorraPoligono y deja g_mando_bloqueado = 1. */
void Kain_EmpiezaPrologo(void)
{
    Kain *j;

    Memoria_Borra(g_kain, 0xB8);
    g_kain->velocidad = 0x21C;
    g_kain->velocidad_normal = 0x21C;
    g_kain->estado = KAIN_ANDA;
    g_kain->forma = FORMA_PROLOGO;
    j = g_kain;
    g_vista_alto = 0xF0;
    g_vista_x = 0;
    g_vista_y = 0;
    g_vista_px = 0;
    g_vista_py = 0;
    g_repel = 0;
    g_teleport_cuenta = -1;
    g_plano_zona = 0;
    g_destino = DESTINO_NUPRAPTOR;
    g_marca_kain_cuenta = 0;
    g_plano_kain_x = 0;
    g_plano_kain_y = 0;
    g_rapidas_elegida[RAPIDA_HECHIZOS] = g_rapidas_elegida[RAPIDA_OBJETOS] = g_rapidas_elegida[RAPIDA_FORMAS]
        = HUECO_NINGUNO;
    j->y = 0;
    j->x = 0;
    Kain_PoneEnCasilla(0x18, 0x1F);
    g_kain->dano = 5;
    g_kain->vida_max = 0x32;
    g_kain->vida = 0x14;
    g_kain->defensa = 0;
    g_kain->energia_max = 0;
    g_kain->energia = 0;
    g_kain->tipo_hechizo = CONJURO_NINGUNO;
    g_kain->espera_normal = 1;
    g_kain->espera = 1;
    g_kain->lento = 0;
    g_kain->espera_cuenta = 0;
    Hechizo_VaciaPropio();
    Hechizo_BorraPoligono();
    g_mando_bloqueado = 1;
}

/* 0x80028160: coloca a Kain al entrar en la zona vecina en la direccion (dx,
 * dy): pasa al borde contrario del mapa de 80 x 80 casillas (0 o 0x4F). En
 * diagonal, si la casilla de llegada no esta libre (g_mapa.tipos) se queda con
 * una sola de las dos direcciones. Mueve la camara a esa casilla
 * (g_camara_antes_x a g_camara_py, en pixeles y en punto fijo), marca la
 * casilla con NUMERO_KAIN en g_ocupacion y llama a Camara_Coloca. */
void Kain_EntraEnVecina(int dx, int dy)
{
    int x, y;

    x = g_kain->x;
    y = g_kain->y;
    if (dx > 0) {
        x = 0;
    } else if (dx < 0) {
        x = 0x4F;
    }
    if (dy > 0) {
        y = 0;
    } else if (dy < 0) {
        y = 0x4F;
    }
    if (dx != 0 && dy != 0) {
        if (g_mapa.tipos[x][y] != CASILLA_LIBRE) {
            if (g_mapa.tipos[x][g_kain->y] == CASILLA_LIBRE) {
                dy = 0;
            } else if (g_mapa.tipos[g_kain->x][y] == CASILLA_LIBRE) {
                dx = 0;
            }
        }
        if (dx > 0) {
            x = 0;
        } else if (dx < 0) {
            x = 0x4F;
        }
        if (dy > 0) {
            y = 0;
        } else if (dy < 0) {
            y = 0x4F;
        }
    }
    if (dx != 0) {
        g_camara_antes_px = (x - 3) << 5;
        g_camara_px = (x - 3) << 5;
        g_camara_antes_x = (x - 3) << 21;
        g_camara_x = (x - 3) << 21;
    }
    if (dy != 0) {
        g_camara_antes_py = (y - 3) << 5;
        g_camara_py = (y - 3) << 5;
        g_camara_antes_y = (y - 3) << 21;
        g_camara_y = (y - 3) << 21;
    }
    g_kain->px = x << 21;
    g_kain->py = y << 21;
    g_kain->x = x;
    g_kain->y = y;
    g_ocupacion[g_kain->x][g_kain->y] = NUMERO_KAIN;
    Camara_Coloca();
}

/* 0x80028358: mira si Kain puede saltar 3 casillas (4, si largo no es 0) hacia
 * donde mira: solo en recto, sin hechizo ni otro movimiento (empuje, estado).
 * Las casillas de en medio y la ultima no pueden ser de ciertos tipos
 * (g_mapa.tipos, la ultima con mas), ni tener un objeto (g_ocupacion) ni una
 * entrada especial. Si puede, reserva la ultima con NUMERO_KAIN, deja libre la
 * suya, guarda el largo en salto y devuelve 1; si no, salto = 0 y devuelve 0. */
int Kain_PreparaSalto(int largo)
{
    int n;
    int i;
    int x;
    int y;
    int t;

    n = 3;
    if (g_jefe != JEFE_NINGUNO) {
        return 0;
    }
    if (g_kain->dir & 1) {
        return 0;
    }
    if (g_kain->empuje != 0) {
        return 0;
    }
    if (g_kain->estado >= KAIN_GOLPEA) {
        return 0;
    }
    if (largo) {
        n = 4;
    }
    g_kain->salto = n;
    for (i = 1; i < n; i++) {
        x = g_kain->x + i * g_paso_x[g_kain->dir];
        y = g_kain->y + i * g_paso_y[g_kain->dir];
        if (x < 0 || x >= 80 || y < 0 || y >= 80) {
            g_kain->salto = 0;
            return 0;
        }
        t = g_mapa.tipos[x][y];
        switch (t) {
        case CASILLA_PARED:
        case CASILLA_TRASLADA_HIERE:
        case CASILLA_VUELO_PILARES:
        case CASILLA_TRASLADA:
        case CASILLA_REJA ... CASILLA_MANCHA:
        case CASILLA_TIMEA:
        case CASILLA_TIMEB:
        case CASILLA_GUARDAR ... CASILLA_VUELO_MAPA5:
        case CASILLA_ZONA:
            g_kain->salto = 0;
            return 0;
        }
        if (t == CASILLA_PARED || t == CASILLA_REJA || t == CASILLA_ZONA || g_ocupacion[x][y] != 0
            || g_mapa.especial[x][y] != 0xFF) {
            g_kain->salto = 0;
            return 0;
        }
    }
    x = g_kain->x + i * g_paso_x[g_kain->dir];
    y = g_kain->y + i * g_paso_y[g_kain->dir];
    if (x < 0 || x >= 80 || y < 0 || y >= 80) {
        g_kain->salto = 0;
        return 0;
    }
    t = g_mapa.tipos[x][y];
    switch (t) {
    case CASILLA_PARED ... CASILLA_QUEMA:
    case CASILLA_RECHAZA ... CASILLA_REJA_BAJA:
    case CASILLA_REJA ... CASILLA_MANCHA:
    case CASILLA_TIMEA:
    case CASILLA_TIMEB:
    case CASILLA_GUARDAR ... CASILLA_VUELO_MAPA5:
    case CASILLA_ZONA:
        g_kain->salto = 0;
        return 0;
    }
    if (g_ocupacion[x][y] == 0 && g_mapa.especial[x][y] == 0xFF) {
        g_kain->suelo_x = 0;
        g_kain->suelo_y = 0;
        g_kain->casilla = CASILLA_LIBRE;
        g_kain->entra_casilla = 0;
        g_ocupacion[x][y] = NUMERO_KAIN;
        g_ocupacion[g_kain->x][g_kain->y] = 0;
        return 1;
    }
    g_kain->salto = 0;
    return 0;
}

/* 0x80028684: lo que hace el suelo de la casilla (x, y) segun su tipo en
 * g_mapa.tipos:
 * - CASILLA_TIMEA, CASILLA_TIMEB y desde CASILLA_VIDEO: hacen una transicion
 *   (Juego_HaceTransicion).
 * - Desde CASILLA_EMPUJA: empujan a Kain (suelo_x, suelo_y) en una de 8 direcciones, con 3 fuerzas.
 * - CASILLA_RESBALA: el empuje aumenta hacia donde se pulsa y, si no, se gasta.
 * - Los demas: sin empuje. Con FORMA_LOBO y en pleno salto (KAIN_HECHIZO) nada
 *   empuja a Kain. */
void Kain_PisaSuelo(int x, int y)
{
    int t;
    int v;
    unsigned char d;

    t = g_mapa.tipos[x][y];
    switch (t) {
    case CASILLA_VIDEO ... CASILLA_VIDEO_ULTIMA:
        Juego_HaceTransicion(t - CASILLA_VIDEO);
        break;
    case CASILLA_TIMEA:
        Juego_HaceTransicion(VIDEO_TIMEA);
        break;
    case CASILLA_TIMEB:
        Juego_HaceTransicion(VIDEO_TIMEB);
        break;
    case CASILLA_EMPUJA ... CASILLA_EMPUJA_ULTIMA: {
        long vx[3][9] = { /* fuerza en x de cada clase en las 8 direcciones */
            { 0, 181, 256, 181, 0, -181, -256, -181, 0 },
            { 0, 362, 512, 362, 0, -362, -512, -362, 0 },
            { 0, 542, 768, 542, 0, -541, -768, -542, 0 },
        };
        long vy[3][9] = {
            { -256, -181, 0, 181, 256, 181, 0, -181, 0 },
            { -512, -362, 0, 362, 512, 362, 0, -362, 0 },
            { -768, -542, 0, 542, 768, 542, 0, -542, 0 },
        };
        int f;
        int c;

        f = (t - CASILLA_EMPUJA) >> 3;
        c = (t - CASILLA_EMPUJA) & 7;
        if (g_kain->estado == KAIN_HECHIZO && g_kain->forma == FORMA_LOBO) {
            g_kain->suelo_y = 0;
            g_kain->suelo_x = 0;
            break;
        }
        g_kain->suelo_x = vx[f][c] << 7;
        g_kain->suelo_y = vy[f][c] << 7;
        break;
    }
    case CASILLA_RESBALA:
        d = Mando_Direccion(g_botones);
        g_kain->resbala = 1;
        if (g_kain->estado == KAIN_HECHIZO && g_kain->forma == FORMA_LOBO) {
            g_kain->suelo_y = 0;
            g_kain->suelo_x = 0;
            break;
        }
        v = g_paso_x[d];
        if (v > 0) {
            g_kain->suelo_x += 0x1400;
        } else if (v < 0) {
            g_kain->suelo_x -= 0x1400;
        } else if (g_kain->suelo_x > 0) {
            g_kain->suelo_x -= 0x500;
        } else if (g_kain->suelo_x < 0) {
            g_kain->suelo_x += 0x500;
        }
        v = g_paso_y[d];
        if (v > 0) {
            g_kain->suelo_y += 0x1400;
        } else if (v < 0) {
            g_kain->suelo_y -= 0x1400;
        } else if (g_kain->suelo_y > 0) {
            g_kain->suelo_y -= 0x500;
        } else if (g_kain->suelo_y < 0) {
            g_kain->suelo_y += 0x500;
        }
        break;
    default:
        g_kain->suelo_x = 0;
        g_kain->suelo_y = 0;
        g_kain->resbala = 0;
        break;
    }
}

/* 0x800289D8: lo que pasa al entrar Kain en la casilla (x, y) segun su tipo
 * en g_mapa.tipos. Devuelve 0 si puede pasar; si no, el tipo de lo que hay. */
int Kain_PruebaCasilla(int x, int y)
{
    int c;
    int v;
    Objeto *o;

    c = g_mapa.tipos[x][y];
    g_kain->casilla_antes = g_kain->casilla;
    g_kain->casilla = c;
    if (c != CASILLA_LIBRE) {
        if (x != g_kain->x || y != g_kain->y) {
            g_kain->entra_casilla = 1;
        } else {
            g_kain->entra_casilla = 0;
        }
        switch (c) {
        case CASILLA_RECHAZA:
            if (g_kain->salto != 0) {
                return 0;
            }
            if (g_kain->forma == FORMA_NIEBLA) {
                return c;
            }
            if (g_parpadeo != 0) {
                return c;
            }
            g_kain->accion = ACCION_EMPUJADO;
            g_kain->estado = KAIN_EMPUJADO;
            g_kain->paso = 0;
            g_kain->dir_empuje = Casilla_DaDireccion(g_kain->x, g_kain->y, x, y);
            if (g_kain->empuje != 0) {
                return c;
            }
            g_kain->empuje = 7;
            g_kain->vida -= 5;
            Sonido_TocaHeridaKain();
            Kain_CompruebaVida();
            if (g_kain->empuje != 0) {
                return c;
            }
            g_kain->entra_casilla = 0;
            return 0;
        case CASILLA_REJA_BAJA:
        case CASILLA_REJA:
            if (g_kain->forma == FORMA_NIEBLA) {
                return 0;
            }
            return c;
        case CASILLA_ZONA:
            Zona_BuscaDelante();
        case CASILLA_PARED:
        case CASILLA_PARED_BAJA:
            return c;
        case CASILLA_ATRAPA_NIEBLA:
            if (g_kain->forma == FORMA_NIEBLA) {
                g_kain->px = ((x << 5) + 16) << 16;
                g_kain->py = ((y << 5) + 16) << 16;
                g_kain_sujeto = 1;
            }
            return 0;
        case CASILLA_MANCHA:
            break;
        default:
            return 0;
        }
    } else {
        g_kain->entra_casilla = 0;
    }
    if (x == g_kain->x && y == g_kain->y) {
        return 0;
    }
    Inventario_RecogeDelSuelo(x, y);
    v = g_ocupacion[x][y];
    if (v == NUMERO_KAIN && g_kain->salto != 0) {
        return NUMERO_KAIN;
    }
    if (v != 0 && v != NUMERO_KAIN) {
        o = &g_mapa.objetos[v - 1];
        if (o->estado != OBJETO_CAE && o->tipo == PERSONAJE_OSITO) {
            o->dir = DIR_ABAJO;
            o->dir_anim = DIR_ABAJO;
            o->estado = OBJETO_CAE;
            o->anim = ANIM_CAE;
            o->paso = 1;
            o->vida = -1;
            g_kain_sujeto = 1;
        } else if ((o->banderas & BANDERA_REVIENTA) && g_kain->forma != FORMA_NIEBLA && g_parpadeo == 0 &&
                   o->tipo != PERSONAJE_BOLA_PINCHOS && o->tipo != PERSONAJE_BOLA_PINCHOS_ROJA) {
            Kain_RecibeGolpe(o, 0);
            if (o->tipo != PERSONAJE_BANE) {
                o->vida = 0;
                Objeto_RecibeAtaque(o, CUERPO_REVIENTA, 150, 0);
            }
        }
        return HAY_ENEMIGO;
    }
    return 0;
}

/* 0x80028DC4: sigue a Kain con la camara cuando repite pasa de 8: compara su
 * posicion en pixeles con la de la camara (g_camara_px y g_camara_py) mas el
 * margen de su direccion (9 si empuje no es 0 o vida <= 0) y, si se aleja 6
 * pixeles o mas, mueve g_camara_x y g_camara_y en (velocidad >> 4) * (repite -
 * 8) << (g_camara_prisa + 8). Luego llama a Camara_Recorta. Comparte las tablas de
 * margenes con Camara_Coloca. */
void Camara_SigueAKain(void)
{
    unsigned char mx[10] = { 0x78, 0x3C, 0x3C, 0x3C, 0x78, 0xB4, 0xB4, 0xB4, 0x78, 0xA0 };
    unsigned char my[10] = { 0xB4, 0xB4, 0x78, 0x3C, 0x3C, 0x3C, 0x78, 0xB4, 0x78, 0x78 };
    long x;
    long y;
    long d;
    long n;
    long v;

    x = g_kain->px;
    y = g_kain->py;
    d = g_kain->dir;
    if (g_kain->empuje != 0) {
        d = 9;
    }
    n = g_kain->repite;
    if (n >= 9) {
        v = (g_kain->velocidad >> 4) * (n - 8);
        if (g_kain->vida <= 0) {
            d = 9;
        }
        x >>= 16;
        y >>= 16;
        x -= g_camara_px;
        y -= g_camara_py;
        x -= mx[d];
        y -= my[d];
        if (abs(x) >= 6) {
            if (x < 0) {
                g_camara_x -= v << (g_camara_prisa + 8);
            } else {
                g_camara_x += v << (g_camara_prisa + 8);
            }
        }
        if (abs(y) >= 6) {
            if (y < 0) {
                g_camara_y -= v << (g_camara_prisa + 8);
            } else {
                g_camara_y += v << (g_camara_prisa + 8);
            }
        }
        g_camara_px = g_camara_x >> 16;
        g_camara_py = g_camara_y >> 16;
    }
    Camara_Recorta();
}

/* 0x80028FF0: coloca la camara: resta a la posicion de Kain un margen en
 * pixeles que depende de su direccion (9 si vida <= 0) y lo guarda en
 * g_camara_x y g_camara_y (<< 16, sin bajar de 0), en pixeles en g_camara_px y
 * g_camara_py y en casillas en g_vista_x y g_vista_y, sin pasar de 80 -
 * g_casillas_vista. Luego llama a Camara_Recorta. */
void Camara_Coloca(void)
{
    unsigned char mx[10] = { 0x78, 0x3C, 0x3C, 0x3C, 0x78, 0xB4, 0xB4, 0xB4, 0x78, 0xA0 };
    unsigned char my[10] = { 0xB4, 0xB4, 0x78, 0x3C, 0x3C, 0x3C, 0x78, 0xB4, 0x78, 0x78 };
    long d;

    d = g_kain->dir;
    if (g_kain->vida <= 0) {
        d = 9;
    }
    g_camara_x = g_kain->px - (mx[d] << 16);
    if (g_camara_x < 0) {
        g_camara_x = 0;
    }
    g_camara_y = g_kain->py - (my[d] << 16);
    if (g_camara_y < 0) {
        g_camara_y = 0;
    }
    g_camara_px = g_camara_x >> 16;
    g_camara_py = g_camara_y >> 16;
    g_vista_x = g_camara_x >> 21;
    g_vista_y = g_camara_y >> 21;
    if (g_vista_x + g_casillas_vista >= 80) {
        g_vista_x = 79 - g_casillas_vista;
    }
    if (g_vista_y + g_casillas_vista >= 80) {
        g_vista_y = 79 - g_casillas_vista;
    }
    Camara_Recorta();
}

/* 0x800291AC: no deja que la vista (g_camara_px, g_camara_py) se salga del mapa:
 * de 0 a 0x9E0 pixeles, las 80 casillas de 32 menos una, con un margen que depende
 * de g_escala (la vista tiene 0xF0000 / g_escala pixeles). Si corrige una de las
 * dos, pone tambien g_camara_x o g_camara_y, que son lo mismo x 0x10000. */
void Camara_Recorta(void)
{
    int ancho;
    int margen;

    ancho = 0xF0000 / g_escala;
    margen = (ancho - 0xF0) >> 1;
    if (g_camara_px - margen < 0) {
        g_camara_px = margen;
        g_camara_x = margen << 16;
    } else if (ancho + g_camara_px - margen > 0x9E0) {
        g_camara_px = 0x9E0 - ancho + margen;
        g_camara_x = g_camara_px << 16;
    }
    if (g_camara_py - margen < 0) {
        g_camara_py = margen;
        g_camara_y = margen << 16;
    } else if (ancho + g_camara_py - margen > 0x9E0) {
        g_camara_py = 0x9E0 - ancho + margen;
        g_camara_y = g_camara_py << 16;
    }
}

/* 0x80029290: Kain avanza solo un paso en la direccion en que mira (dir): 0x600
 * por la direccion con salto, o la mitad sin el, y la vista con el. Sin salto
 * solo anda mientras no sale de su casilla. Si la casilla tiene la marca
 * NUMERO_KAIN en g_ocupacion (la que pone Kain_DaPaso), quita salto y devuelve
 * 20 (si no, 0); si ademas ya no tiene magia (energia), corta el audio, llama a
 * Kain_CambiaForma(FORMA_LOBO) y Hechizo_ApagaTodos. Al final mueve la camara
 * (Camara_SigueAKain), salvo con g_kain_sujeto. */
int Kain_AvanzaSolo(void)
{
    long x, y;
    long dx, dy;
    unsigned char d;
    int cx, cy;
    int r;

    x = g_kain->px;
    y = g_kain->py;
    d = g_kain->dir;
    r = 0;
    if (g_kain->salto != 0) {
        dx = g_avance_x[d] * 0x600;
        dy = g_avance_y[d] * 0x600;
    } else {
        dx = (g_avance_x[d] * 0x600) >> 1;
        dy = (g_avance_y[d] * 0x600) >> 1;
    }
    x += dx;
    y += dy;
    x >>= 16;
    y >>= 16;
    cy = y >> 5;
    cx = x >> 5;
    if (g_kain->salto != 0 || (cx == g_kain->x && cy == g_kain->y)) {
        g_kain->x = cx;
        g_kain->y = cy;
        g_camara_x += dx;
        g_camara_px = g_camara_x >> 16;
        g_camara_y += dy;
        g_camara_py = g_camara_y >> 16;
        g_kain->px += dx;
        g_kain->py += dy;
        if (g_ocupacion[cx][cy] == NUMERO_KAIN) {
            g_kain->salto = 0;
            r = 20;
            if (g_kain->energia <= 0) {
                if (g_audio_activo != 0) {
                    Audio_Pausa();
                }
                Kain_CambiaForma(FORMA_LOBO);
                Hechizo_ApagaTodos();
            }
        }
    }
    if (g_kain_sujeto == 0) {
        Camara_SigueAKain();
    }
    return r;
}

/* 0x8002949C: Kain da un paso en la direccion dir (DIR_). Con empuje (empujado) va en la direccion
 * dir_empuje y el doble de rapido.
 * - Suma a su posicion el paso velocidad en esa direccion mas lo que le empuja el
 *   suelo (suelo_x, suelo_y), salvo con g_kain_sujeto. Si sale del mapa de 80 x 80
 *   casillas pasa a la seccion vecina (Mapa_PasaAVecina) y devuelve 1.
 * - Si la casilla no deja pasar (Kain_PruebaCasilla no da 0), prueba a resbalar: en diagonal, por
 *   las dos direcciones de al lado (giro); en recto, por la casilla vecina del lado en que esta mas
 *   cerca, y si esta libre va en esa direccion. Si tampoco se puede, repone casilla y
 *   entra_casilla. Con CASILLA_ZONA (o con empuje) no prueba.
 * - Zona_Busca busca un bloque de los que se empujan: con -1 (lo empuja) Kain
 *   anda a pixel por paso, como el bloque; con 0 (no hay) o -1 mueve a Kain y la
 *   vista (g_camara_px y g_camara_py, recortada como en Camara_Recorta) y atiende
 *   la casilla nueva (Casilla_Activa).
 * - Con -1 o -2 (le falta nivel) cuenta en tropiezos, hasta 11, los pasos
 *   seguidos contra el bloque y pone KAIN_EMPUJA.
 * Devuelve 1 si ha cambiado de direccion o de casilla. */
int Kain_DaPaso(int dir)
{
    unsigned char anim[9] = { 0, 1, 2, 3, 4, 3, 2, 1, 0 };
    unsigned char lados[9][3] = { { 7, 0, 1 }, { 0, 1, 2 }, { 1, 2, 3 }, { 2, 3, 4 },
                                  { 3, 4, 5 }, { 4, 5, 6 }, { 5, 6, 7 }, { 6, 7, 0 } };
    int px, py;
    int cx, cy;
    int c;
    unsigned char d;
    int r;
    int ancho, margen;
    int hecho = 0;
    int dx = 0;
    int dy = 0;
    int cambia = 0;

    px = g_kain->px;
    py = g_kain->py;
    if (g_kain->empuje != 0) {
        dir = g_kain->dir_empuje;
    }
    if (g_kain_sujeto == 0) {
        dx = g_avance_x[dir] * g_kain->velocidad + g_kain->suelo_x;
        dy = g_avance_y[dir] * g_kain->velocidad + g_kain->suelo_y;
    }
    if (g_kain->empuje > 0) {
        dx <<= 1;
        dy <<= 1;
    }
    if (g_kain->estado != KAIN_GOLPEA && g_kain->estado != KAIN_HECHIZO) {
        if (dir == DIR_NINGUNA) {
            if (g_kain->golpe < 5) {
                g_kain->estado = KAIN_QUIETO;
                g_kain->accion = ACCION_QUIETO;
                g_kain->paso = 0;
            }
        } else if (g_kain->golpe < 5 && g_kain->empuje <= 0) {
            g_kain->anim = anim[dir];
            if (dir != g_kain->dir) {
                cambia = 1;
            }
            g_kain->dir = dir;
        }
    }
    px += dx;
    py += dy;
    px >>= 16;
    py >>= 16;
    cx = px >> 5;
    cy = py >> 5;
    if (cx < 0 || cx >= 80 || cy < 0 || cy >= 80) {
        int sx = 0;
        int sy = 0;

        if (cx < 0) {
            sx = -1;
        } else if (cx >= 80) {
            sx = 1;
        }
        if (cy < 0) {
            sy = -1;
        } else if (cy >= 80) {
            sy = 1;
        }
        Mapa_PasaAVecina(sx, sy);
        return 1;
    }
    c = Kain_PruebaCasilla(cx, cy);
    if (c != CASILLA_LIBRE) {
        g_kain->suelo_x = 0;
        g_kain->suelo_y = 0;
        if (g_kain->empuje == 0 && c != CASILLA_ZONA) {
            int i = 0;
            unsigned char giro[2] = { 1, 7 };
            unsigned char antes, tipo, entra;

            antes = g_kain->casilla_antes;
            tipo = g_kain->casilla;
            entra = g_kain->entra_casilla;
            if (dir & 1) {
                while (i < 2) {
                    d = (dir + giro[i++]) & 7;
                    dx = g_avance_x[d] * g_kain->velocidad + g_kain->suelo_x;
                    dy = g_avance_y[d] * g_kain->velocidad + g_kain->suelo_y;
                    px = g_kain->px;
                    py = g_kain->py;
                    px += dx;
                    py += dy;
                    px >>= 16;
                    py >>= 16;
                    cx = px >> 5;
                    cy = py >> 5;
                    c = Kain_PruebaCasilla(cx, cy);
                    if (c == CASILLA_LIBRE) {
                        break;
                    }
                }
            } else {
                if (dir & 2) {
                    if ((py & 0x1F) < 16) {
                        cy--;
                        d = dir == DIR_DERECHA ? DIR_ARRIBA : (dir + 2) & 7;
                    } else {
                        cy++;
                        d = dir == DIR_DERECHA ? DIR_ABAJO : (dir + 6) & 7;
                    }
                } else {
                    if ((px & 0x1F) < 16) {
                        cx--;
                        d = dir == DIR_ABAJO ? DIR_IZQUIERDA : (dir + 6) & 7;
                    } else {
                        cx++;
                        d = dir == DIR_ABAJO ? DIR_DERECHA : (dir + 2) & 7;
                    }
                }
                c = Kain_PruebaCasilla(cx, cy);
                if (c == CASILLA_LIBRE) {
                    dx = g_avance_x[d] * g_kain->velocidad + g_kain->suelo_x;
                    dy = g_avance_y[d] * g_kain->velocidad + g_kain->suelo_y;
                    px = g_kain->px;
                    py = g_kain->py;
                    px += dx;
                    py += dy;
                    px >>= 16;
                    py >>= 16;
                    cx = px >> 5;
                    cy = py >> 5;
                    c = Kain_PruebaCasilla(cx, cy);
                }
            }
            if (c != CASILLA_LIBRE) {
                g_kain->casilla_antes = antes;
                g_kain->casilla = tipo;
                g_kain->entra_casilla = entra;
            } else {
                dir = d;
            }
        }
    }
    r = Zona_Busca(px, py, lados[dir][1], 0);
    if (g_kain->empuje != 0 && r != 0) {
        r = 1;
    }
    if (r == -1) {
        dx = g_paso_x[dir] << 16;
        dy = g_paso_y[dir] << 16;
        px = g_kain->px;
        py = g_kain->py;
        px += dx;
        py += dy;
        cy = py >> 21;
        cx = px >> 21;
    }
    if ((g_kain->x != cx || g_kain->y != cy) && c == CASILLA_LIBRE) {
        cambia = 1;
    }
    if (c == CASILLA_LIBRE && (r == -1 || r == 0)) {
        ancho = 0xF0000 / g_escala;
        g_camara_x += dx;
        g_camara_y += dy;
        g_camara_px = g_camara_x >> 16;
        g_camara_py = g_camara_y >> 16;
        g_kain->px += dx;
        g_kain->py += dy;
        margen = (ancho - 0xF0) >> 1;
        if (g_camara_px - margen < 0) {
            g_camara_px = margen;
            g_camara_x = margen << 16;
        } else if (ancho + g_camara_px - margen > 0x9E0) {
            g_camara_px = 0x9E0 - ancho + margen;
            g_camara_x = g_camara_px << 16;
        }
        if (g_camara_py - margen < 0) {
            g_camara_py = margen;
            g_camara_y = margen << 16;
        } else if (ancho + g_camara_py - margen > 0x9E0) {
            g_camara_py = 0x9E0 - ancho + margen;
            g_camara_y = g_camara_py << 16;
        }
        g_ocupacion[g_kain->x][g_kain->y] = 0;
        g_kain->x = cx;
        g_kain->y = cy;
        if (g_muriendo == 0) {
            g_ocupacion[cx][cy] = NUMERO_KAIN;
        }
        if (g_casillas_quietas == 0) {
            hecho = Casilla_Activa(cx, cy, 0);
        }
    }
    if ((r == -2 || r == -1) && g_kain->forma < FORMA_LOBO && hecho == 0) {
        g_kain->tropiezos++;
        if (g_kain->tropiezos < 11) {
            if (r == 0) {
                return cambia;
            }
        } else {
            g_kain->tropiezos = 11;
        }
        if (g_kain->estado != KAIN_EMPUJA && dir != DIR_NINGUNA) {
            g_kain->estado = KAIN_EMPUJA;
            g_kain->accion = ACCION_EMPUJA;
        }
    } else {
        g_kain->tropiezos = 0;
    }
    return cambia;
}

/* 0x80029DAC: lo que hace el suelo que pisa Kain, segun el tipo casilla de su
 * casilla (de g_mapa.tipos, lo pone Kain_PruebaCasilla) si acaba de entrar en ella
 * (entra_casilla). El dano va en dano_suelo y al final se lo quita de la vida
 * (Sonido_TocaHeridaKain suena y Kain_CompruebaVida mira si muere):
 * - CASILLA_AGUA: 10 (o el que ya tuviera, si no se mueve); CASILLA_QUEMA: 30;
 *   CASILLA_HIERE: 10; CASILLA_RECHAZA: 1; CASILLA_TRASLADA_HIERE: 10 y el
 *   destello de Kain_EmpiezaDestello; CASILLA_TRASLADA: solo el destello;
 *   CASILLA_CHARCO: 5 si se mueve. De casi todos se libra con FORMA_NIEBLA o
 *   con g_parpadeo (el parpadeo) en marcha; de CASILLA_HIERE y
 *   CASILLA_TRASLADA_HIERE, tambien con FORMA_LOBO si salta, golpea o empuja.
 * - CASILLA_VUELO_PILARES y CASILLA_VUELO_MAPA5: Kain_EmpiezaVueloForzado una
 *   vez (g_vuelo_pilares y g_vuelo_mapa5).
 * - CASILLA_ALTAR: la primera vez (ALTAR_NO), la voz 0xCE y 10 mas en D_800A8208.
 * - CASILLA_GUARDAR: si no es FORMA_POSEIDO, Partida_MenuGuarda.
 * - CASILLA_BALIZA: apunta la casilla en la lista de iconos del mapa
 *   (Plano_DibujaBalizas) si no estaba en ella, cambia el dibujo del suelo (36
 *   menos) y suena Sonido_TocaUnlock; caben 25.
 * - otro: dano_suelo = 0. */
void Kain_SufreSuelo(void)
{
    if (g_kain->casilla != CASILLA_LIBRE && g_kain->entra_casilla != 0) {
        switch (g_kain->casilla) {
        case CASILLA_AGUA:
            if (g_kain->forma == FORMA_NIEBLA || g_parpadeo != 0) {
                break;
            }
            if (Mando_Direccion(g_botones) != DIR_NINGUNA || g_kain->dano_suelo == 0) {
                g_kain->dano_suelo = 10;
            }
            break;
        case CASILLA_QUEMA:
            if (g_parpadeo != 0) {
                break;
            }
            if (Mando_Direccion(g_botones) != DIR_NINGUNA || g_kain->dano_suelo == 0) {
                g_kain->dano_suelo = 30;
            }
            break;
        case CASILLA_HIERE:
            if (g_kain->forma != FORMA_NIEBLA && g_parpadeo == 0
                && (g_kain->forma != FORMA_LOBO
                    || (g_kain->estado != KAIN_GOLPEA && g_kain->estado != KAIN_HECHIZO
                        && g_kain->estado != KAIN_EMPUJA))) {
                g_kain->dano_suelo = 10;
            } else {
                g_kain->dano_suelo = 0;
            }
            break;
        case CASILLA_RECHAZA:
            if (g_kain->forma != FORMA_NIEBLA && g_parpadeo == 0 && g_kain->salto == 0) {
                g_kain->dano_suelo = 1;
            }
            break;
        case CASILLA_TRASLADA_HIERE:
            if (g_destello != 0) {
                g_kain->dano_suelo = 0;
                break;
            }
            if (g_kain->forma != FORMA_NIEBLA && g_parpadeo == 0
                && (g_kain->forma != FORMA_LOBO
                    || (g_kain->estado != KAIN_GOLPEA && g_kain->estado != KAIN_HECHIZO
                        && g_kain->estado != KAIN_EMPUJA))) {
                g_kain->dano_suelo = 10;
            } else {
                g_kain->dano_suelo = 0;
            }
            if (g_kain->forma == FORMA_LOBO
                && (g_kain->estado == KAIN_GOLPEA || g_kain->estado == KAIN_HECHIZO || g_kain->estado == KAIN_EMPUJA)) {
                break;
            }
            /* sigue en el 9 */
        case CASILLA_TRASLADA:
            Kain_EmpiezaDestello();
            break;
        case CASILLA_VUELO_PILARES:
            if (g_vuelo_pilares == 0) {
                Kain_EmpiezaVueloForzado(&g_vuelo_pilares);
            }
            break;
        case CASILLA_VUELO_MAPA5:
            if (g_vuelo_mapa5 == 0) {
                Kain_EmpiezaVueloForzado(&g_vuelo_mapa5);
            }
            break;
        case CASILLA_CHARCO:
            if (g_kain->forma != FORMA_NIEBLA && g_kain->salto == 0 && g_parpadeo == 0
                && Mando_Direccion(g_botones) != DIR_NINGUNA) {
                g_kain->dano_suelo = 5;
            }
            break;
        case CASILLA_ALTAR:
            if (g_altar == ALTAR_NO) {
                Voz_Encola(0xCE);
                g_altar = ALTAR_PISA;
                g_mando_bloqueado = 1;
                D_800A8208 += 10;
            }
            break;
        case CASILLA_GUARDAR:
            if (g_kain->forma == FORMA_POSEIDO) {
                break;
            }
            Sonido_TocaClic();
            Partida_MenuGuarda();
            g_kain->dano_suelo = 0;
            break;
        case CASILLA_BALIZA: {
            unsigned char nueva = 1;
            int i;
            int x, y;
            short *suelo;

            for (i = 0; i < g_num_balizas + 1; i++) {
                if (g_balizas_x[i] == g_kain->x && g_balizas_y[i] == g_kain->y
                    && g_balizas_seccion[i] == g_seccion && g_balizas_estado[i] != 0) {
                    nueva = 0;
                    break;
                }
            }
            if (nueva) {
                x = g_kain->x;
                y = g_kain->y;
                g_balizas_x[g_num_balizas] = g_kain->x;
                g_balizas_y[g_num_balizas] = g_kain->y;
                g_balizas_estado[g_num_balizas] = 2;
                g_balizas_seccion[g_num_balizas] = g_seccion;
                suelo = &g_mapa.suelo[x][y];
                *suelo -= 36;
                Sonido_TocaUnlock();
                g_num_balizas++;
                if (g_num_balizas >= 25) {
                    g_num_balizas = 24;
                    printf("BAD ASS MINOR BAT ERROR!\n");
                }
            }
            break;
        }
        default:
            g_kain->dano_suelo = 0;
            break;
        }
        if (g_kain->dano_suelo != 0) {
            Sonido_TocaHeridaKain();
            g_kain->vida -= g_kain->dano_suelo;
            Kain_CompruebaVida();
        }
    } else if (g_kain->casilla != CASILLA_LIBRE) {
        g_kain->dano_suelo = 0;
    }
}

/* 0x8002A418: direccion (DIR_) que marcan las cruces del mando a (PAD_CRUZ), o
 * DIR_NINGUNA si no hay ninguna valida o si Kain no puede moverse (vida a 0 o
 * con g_destello). Con empuje devuelve siempre la direccion guardada en
 * dir_empuje. */
inline int Mando_Direccion(unsigned long botones)
{
    /* por cada combinacion de la cruz: arriba 1, derecha 2, abajo 4 e izquierda 8 */
    long dir[16] = {
        DIR_NINGUNA, DIR_ARRIBA, DIR_DERECHA, DIR_ARRIBA_DERECHA,
        DIR_ABAJO, DIR_NINGUNA, DIR_ABAJO_DERECHA, DIR_NINGUNA,
        DIR_IZQUIERDA, DIR_ARRIBA_IZQUIERDA, DIR_NINGUNA, DIR_NINGUNA,
        DIR_ABAJO_IZQUIERDA, DIR_NINGUNA, DIR_NINGUNA, DIR_NINGUNA
    };
    unsigned int n;

    n = (botones & PAD_CRUZ) >> 12;
    if (g_kain->empuje != 0) {
        return g_kain->dir_empuje;
    }
    if (g_kain->vida <= 0 || g_destello != 0) {
        return DIR_NINGUNA;
    }
    return dir[n];
}

/* 0x8002A4C0: un paso del movimiento de Kain (la llama Juego_Ejecuta): cambia
 * g_tiempo_turno entre 0 y 1, llama a Kain_Mueve y Objeto_AvanzaTodos y, con
 * g_kain_golpea, si el cuadro actual esta marcado en g_kain_marcas, da el golpe:
 * Kain_GolpeaAlrededor con golpe de 5 en adelante y Kain_GolpeaDelante con menos. */
void Kain_Avanza(void)
{
    g_tiempo_turno ^= 1;
    Kain_Mueve();
    Objeto_AvanzaTodos();
    if (g_kain_golpea != 0 && g_kain_marcas[g_kain->cuadro] != 0 && g_kain->espera_cuenta == 0) {
        Sonido_TocaArmaKain();
        if (g_kain->golpe >= 5) {
            Kain_GolpeaAlrededor();
        } else {
            Kain_GolpeaDelante();
        }
    }
    if (g_efecto_kain->estado == MARCHA_SI) {
        Hechizo_AnimaPropio();
    }
}

/* 0x8002A5A8: mira las tres casillas de delante de Kain (de frente, a un lado y
 * al otro: giros 0, 1 y 6 de `b`) y repite en las tres filas siguientes. En
 * cada casilla: si es CASILLA_PARED la da por tapada (`a` a 0, con
 * Sonido_TocaChoque una sola vez); si no, busca el objeto que hay (g_ocupacion)
 * y le aplica Kain_GolpeaObjeto, y con FORMA_ESPADA_FUEGO llama a Luz_Enciende
 * en las dos primeras filas. Tambien pasa por Zona_Busca / Zona_Golpea. Al
 * final ilumina 5x5 casillas alrededor de Kain (Luz_Ilumina): color (31, 24,
 * 16) con FORMA_ESPADA_FUEGO, y uno de los cinco de `c`, segun energia, con
 * FORMA_ESPADA_ALMAS. */
void Kain_GolpeaDelante(void)
{
    int sonido = 1;
    int k = 0;
    unsigned char dir = g_kain->dir;
    int x = g_kain->x;
    int y = g_kain->y;
    long a[3] = { 1, 1, 1 };
    long b[3] = { 0, 1, 6 };
    int i;
    int cx;
    int cy;
    int v;
    int r;
    Objeto *o;
    do {
        for (i = 0; i < 3; i++) {
            dir = (dir + b[i]) & 7;
            cx = x + g_paso_x[dir];
            cy = y + g_paso_y[dir];
            if (cx >= 0 && cx < 80 && cy >= 0 && cy < 80) {
                if (g_mapa.tipos[cx][cy] == CASILLA_PARED) {
                    if (sonido != 0) {
                        Sonido_TocaChoque();
                        sonido = 0;
                    }
                    a[i] = 0;
                }
                if (a[i] != 0) {
                    v = g_ocupacion[cx][cy];
                    if (v != 0) {
                        o = &g_mapa.objetos[v - 1];
                        if (Objeto_TocaCuadroKain(o) != 0 && (o->banderas & BANDERA_OCUPA)) {
                            sonido = 0;
                            if (o->estado < OBJETO_CAE) {
                                Kain_GolpeaObjeto(o, 0);
                            }
                        }
                    }
                    if (g_kain->forma == FORMA_ESPADA_FUEGO && k < 2 && (r = Luz_BuscaApagada(cx, cy)) != 0) {
                        Luz_Enciende(r - 1);
                    }
                }
                r = Zona_Busca(cx << 5, cy << 5, g_kain->dir, 1);
                if (r != 0) {
                    Zona_Golpea(r - 1);
                }
            }
        }
        k++;
        dir = g_kain->dir;
        x += g_paso_x[g_kain->dir];
        y += g_paso_y[g_kain->dir];
    } while (k < 3);
    if (g_kain->forma == FORMA_ESPADA_FUEGO) {
        Luz_Ilumina(5, 5, g_kain->x - 2, g_kain->y - 2, 0x1F, 0x18, 0x10, ALUMBRA_CUADRO, 0);
    } else if (g_kain->forma == FORMA_ESPADA_ALMAS && g_kain->energia != 0) {
        int n;
        unsigned char c[5][3] = { { 0x1F, 5, 0x1F }, { 5, 5, 0x1F }, { 5, 0x1F, 5 },
                              { 0x1F, 0x1F, 5 }, { 0x1F, 5, 5 } };

        n = (g_kain->energia - 1) / 80;
        Luz_Ilumina(5, 5, g_kain->x - 2, g_kain->y - 2, c[n][0], c[n][1], c[n][2], ALUMBRA_CUADRO, 0);
    }
}

/* 0x8002A990: para las 7 primeras direcciones (g_paso_x, g_paso_y) revisa la
 * casilla vecina de Kain: si tiene un objeto en juego (BANDERA_OCUPA) y vivo
 * (estado menor que OBJETO_CAE), llama a Kain_GolpeaObjeto(o, 0); la primera
 * vez que encuentra CASILLA_PARED llama a Sonido_TocaChoque; y si en esa
 * casilla hay una zona de g_mapa.zonas (Zona_Busca), llama a Zona_Golpea con
 * ella. */
void Kain_GolpeaAlrededor(void)
{
    int i;
    int primero;
    int x;
    int y;
    int v;
    int r;
    Objeto *o;

    i = 0;
    primero = 1;
    for (; i < 7; i++) {
        x = g_kain->x + g_paso_x[i];
        y = g_kain->y + g_paso_y[i];
        if (x >= 0 && x < 80 && y >= 0 && y < 80) {
            v = g_ocupacion[x][y];
            if (v != 0) {
                o = &g_mapa.objetos[v - 1];
                if ((o->banderas & BANDERA_OCUPA) && o->estado < OBJETO_CAE) {
                    Kain_GolpeaObjeto(o, 0);
                }
            }
            if (g_mapa.tipos[x][y] == CASILLA_PARED && primero) {
                Sonido_TocaChoque();
                primero = 0;
            }
            r = Zona_Busca((g_kain->px >> 16) + g_paso_x[i] * 32,
                              (g_kain->py >> 16) + g_paso_y[i] * 32, i, 1);
            if (r != 0) {
                Zona_Golpea(r - 1);
            }
        }
    }
}

/* 0x8002AB2C: golpe de Kain al objeto o, o su muerte (con a distinto de 0 no le quita vida; solo
 * mira si le queda). El dano sale de g_formas_dano, por arma y golpe del combo, mas dano_extra; con
 * FORMA_ESPADA_ALMAS lo limita energia, y con FORMA_POSEIDO es dano. Algunos objetos lo evitan
 * (BANDERA_INVULNERABLE, BANDERA_METAL, Malek siempre y Azimuth mientras salta) y a otros se les
 * pasa ademas a su propia funcion (Nupraptor_RecibeGolpe, Elzevir_LlamaAyudante,
 * DeJoule_RecibeGolpe). Lo deja persiguiendo a Kain (destino_x, destino_y), menos a Bane. Si se
 * queda sin vida, elige como cae segun el arma (Objeto_RecibeAtaque) o lo pone en OBJETO_ATURDIDO u
 * OBJETO_CAE; si no, lo sacude cuando el golpe del combo llega a su golpe_minimo. Siempre quita
 * g_beguile. */
void Kain_GolpeaObjeto(Objeto *o, int a)
{
    int d;
    int n;

    if (a == 0) {
        if (o->banderas & BANDERA_INVULNERABLE) {
            return;
        }
        if ((o->banderas & BANDERA_METAL) && o->estado == 1 && g_kain->forma != FORMA_ESPADA_ALMAS) {
            Sonido_TocaChoque();
            return;
        }
        if (g_jefe != JEFE_NINGUNO) {
            if (g_jefe == JEFE_MALEK && o->tipo == PERSONAJE_MALEK) {
                if (g_malek_fase == 1) {
                    return;
                }
                if (g_kain->golpe >= 3 && o->estado != OBJETO_ATACA3) {
                    o->empuje = 15;
                    o->dir_empuje = g_kain->dir;
                    o->estado = OBJETO_EMPUJADO;
                    return;
                }
                Sonido_TocaGolpeObjeto(o);
                return;
            }
            if (g_jefe == JEFE_AZIMUTH && o->tipo == PERSONAJE_AZIMUTH && o->desvanece != 0 && o->paso >= 13) {
                return;
            }
        }
        if (g_kain->forma == FORMA_POSEIDO) {
            d = g_kain->dano;
        } else if (g_kain->forma == FORMA_ESPADA_ALMAS) {
            d = 5;
            if (g_kain->golpe == 0) {
                if (g_kain->energia >= o->vida) {
                    g_kain->energia -= o->vida;
                    d = o->vida;
                } else {
                    d = g_kain->energia;
                    g_kain->energia = 0;
                }
            }
        } else {
            d = g_formas_dano[g_kain->forma][g_kain->golpe] + g_kain->dano_extra;
            if (g_kain->forma == FORMA_LOBO && g_tramo_dia == TRAMO_NOCHE && g_luna == LUNA_LLENA) {
                d *= 8;
            }
        }
        Sonido_TocaGolpeObjeto(o);
        o->vida -= d;
        if (o->tipo != PERSONAJE_BANE) {
            o->con_destino = 1;
            o->destino_x = g_kain->px >> 16;
            o->destino_y = g_kain->py >> 16;
            o->insiste_cuenta = o->insiste;
            o->reposa_cuenta = o->prepara_cuenta = o->traslado_cuenta = 0;
        }
        if (g_jefe == JEFE_NUPRAPTOR && g_destello == 0) {
            Nupraptor_RecibeGolpe(o, d);
        } else if (g_jefe == JEFE_ELZEVIR && o->tipo == PERSONAJE_ELZEVIR) {
            Elzevir_LlamaAyudante();
        } else if (g_jefe == JEFE_ELZEVIR && g_kain->forma == FORMA_ESPADA_FUEGO
                   && (o->tipo == PERSONAJE_MUNECO || o->tipo == PERSONAJE_MUNECO_MARRON)) {
            g_elzevir_ayudantes--;
            Objeto_RecibeAtaque(o, CUERPO_ARDE, 400, 10);
        } else if (g_jefe == JEFE_DEJOULE && o->tipo == PERSONAJE_DEJOULE) {
            DeJoule_RecibeGolpe(o, d);
        }
    }
    if (o->vida <= 0) {
        if (g_kain->forma == FORMA_PROLOGO) {
            Sonido_TocaVictoria();
        }
        if (o->clase != CLASE_JEFE && g_kain->forma == FORMA_ESPADA_FUEGO && a == 0) {
            Objeto_RecibeAtaque(o, CUERPO_ARDE, 400, 10);
            Sonido_TocaEn(SONIDO_BURN, 0x400, o->x, o->y);
            if (o->banderas & BANDERA_DESPELLEJA) {
                Sonido_TocaFlay(o->x, o->y);
            }
        } else if (o->clase != CLASE_JEFE && g_kain->forma == FORMA_ESPADA_ALMAS && a == 0) {
            Objeto_RecibeAtaque(o, CUERPO_TROZOS, 100, 0);
        } else {
            o->paso = 1;
            o->espera_cuenta = 0;
            o->dir_anim = DIR_ABAJO;
            o->dir = DIR_ABAJO;
            if (o->aturdido != 0 && o->estado != OBJETO_ATURDIDO) {
                o->estado = OBJETO_ATURDIDO;
                o->anim = ANIM_ATURDIDO;
            } else {
                Sonido_TocaMuerteObjeto(o);
                o->estado = OBJETO_CAE;
                o->anim = ANIM_CAE;
            }
            if (o->sangre != SANGRE_NINGUNA) {
                if (g_kain->armadura == ARMADURA_CARNE && g_kain->forma != FORMA_POSEIDO) {
                    Objeto_RecibeAtaque(o, CUERPO_SANGRA_A_KAIN, Azar_Entre(15, 25), 10);
                } else {
                    Objeto_RecibeAtaque(o, CUERPO_SANGRA, Azar_Entre(15, 25), 10);
                }
            }
        }
    } else if (g_jefe != JEFE_NUPRAPTOR) {
        if (g_kain->forma == FORMA_MAZA && g_kain->golpe != 0 && o->clase != CLASE_JEFE && o->aturdido != 0) {
            Hechizo_AturdeObjeto(o);
            if (o->vida <= 0) {
                o->quitado = QUITADO_CUERPO;
            }
        } else if (o->tipo != PERSONAJE_ESPANTAPAJAROS && !(o->tipo >= PERSONAJE_CAMA
                   && o->tipo <= PERSONAJE_CAMA_ULTIMA)) {
            if (g_kain->golpe >= o->golpe_minimo) {
                n = g_kain->golpe - o->golpe_minimo;
                o->paso = 1;
                Objeto_PoneEmpujado(o);
                if (n != 0) {
                    Objeto_RecibeAtaque(o, CUERPO_SANGRA, 10, 5);
                    o->velocidad = 0;
                }
            }
            if (o->tipo == PERSONAJE_BANE) {
                o->empuje = 7;
                o->dir_empuje = (o->dir + 4) & 7;
            }
        }
        Sonido_TocaGolpeObjeto(o);
    }
    if (g_beguile != 0) {
        g_beguile = 0;
        g_formas_gastan &= ~GASTA_DISFRAZ;
    }
}

/* 0x8002B1E8: si g_kain esta dentro de las 79 primeras casillas en x e y,
 * llama a Kain_ActivaDelante. */
inline void Kain_IntentaActivar(void)
{
    if (g_kain->x < 0x4F && g_kain->y < 0x4F) {
        Kain_ActivaDelante();
    }
}

/* 0x8002B238: mueve a Kain segun el mando. Primero lo que le hace el suelo
 * (Kain_PisaSuelo) y las cuentas lento y espera_cuenta; despues la direccion
 * pedida (Mando_Direccion, o la que ya llevaba con salto): apunta cuantas
 * vueltas seguidas se repite y, si puede moverse (Kain_DaPaso), atiende la
 * casilla de delante (Kain_ActivaDelante). Con el boton g_boton_accion pulsado
 * intenta agarrar un objeto (Kain_AgarraFuente, Kain_Agarra) segun el arma
 * (forma), o llama a Kain_OyeCercano. Luego avanza la animacion y marca
 * g_kain_golpea si es un golpe. Al final coloca el poligono de Kain (reflejado
 * si mira a la izquierda) y su luz (Luz_PoneEnSprite); en el mapa 1 guarda
 * ademas su casilla. */
void Kain_Mueve(void)
{
    int dir;
    POLY_GT4 *p;
    FichaCuadro *f;

    Kain_PisaSuelo(g_kain->x, g_kain->y);
    Camara_GuardaAnterior();
    g_kain_golpea = 0;
    if (g_kain->lento != 0) {
        g_kain->lento--;
        if (g_kain->lento == 0) {
            g_kain->velocidad = 0x21C;
            g_kain->espera = g_kain->espera_normal;
        }
    }
    if (g_kain->espera_cuenta != 0) {
        g_kain->espera_cuenta--;
    } else {
        g_kain->espera_cuenta = g_kain->espera;
    }
    dir = Mando_Direccion(g_botones);
    if (g_kain->salto != 0) {
        dir = g_kain->dir;
    }
    if (dir == g_kain->dirMando) {
        if (g_kain->repite++ > 40) {
            g_kain->repite = 40;
        }
    } else {
        g_kain->repite = 0;
        g_kain->dirMando = dir;
    }
    if (g_kain->forma != FORMA_MURCIELAGO) {
        if (g_kain->estado == KAIN_ANDA || g_kain->estado == KAIN_EMPUJA
            || ((g_kain->suelo_x != 0 || g_kain->suelo_y != 0)
                && !(g_kain->estado >= KAIN_CAMBIA && g_kain->estado <= KAIN_DE_DISFRAZ))) {
            if (Kain_DaPaso(dir) != 0 && !(g_kain->dir & 1)) {
                Kain_IntentaActivar();
            }
        }
    }
    if (g_kain_sujeto == 0) {
        Camara_SigueAKain();
    }
    if (g_boton_nuevo != 0 && (g_botones & g_boton_accion)
        && !(g_kain->estado >= KAIN_GOLPEA && g_kain->estado <= KAIN_HECHIZO)) {
        if (g_kain->forma < FORMA_NIEBLA && !(g_kain->estado >= KAIN_CAMBIA && g_kain->estado <= KAIN_DE_DISFRAZ)) {
            if (g_kain->forma != FORMA_LOBO) {
                Kain_AgarraFuente();
                Kain_Agarra();
            } else if (g_kain->estado != KAIN_HECHIZO && g_kain->salto == 0) {
                g_kain->paso = 0;
                Kain_AgarraFuente();
                Kain_Agarra();
            }
        }
        if (g_kain->forma == FORMA_DISFRAZ || g_beguile != 0) {
            Kain_OyeCercano();
        }
    }
    if (g_kain->estado >= KAIN_CAMBIA && g_kain->estado <= KAIN_DE_DISFRAZ) {
        g_kain_bits = 8;
        Kain_AnimaCambio();
    } else {
        Kain_Anima();
        if (g_kain->estado == KAIN_GOLPEA || (g_kain->forma == FORMA_POSEIDO && g_kain->estado == KAIN_HECHIZO)) {
            g_kain_golpea = 1;
        }
    }
    p = &g_kain->prim;
    f = &g_kain->fichas[g_kain->cuadro];
    Poligono_ColocaCuadroGT4(p, g_kain->px, g_kain->py, f);
    g_kain->pantalla_x = p->x0;
    g_kain->pantalla_y = p->y0;
    if (g_kain->dir >= DIR_ABAJO_IZQUIERDA) {
        Poligono_VolteaGT4(p, f->x, f->ancho);
    }
    Luz_PoneEnSprite(p, g_kain->x, g_kain->y);
    if (g_num_mapa == 1) {
        g_fuera_x = g_kain->x;
        g_fuera_y = g_kain->y;
    }
}
