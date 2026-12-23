/* 0x8002D308-0x80030494: los personajes del mapa: moverse, elegir a donde ir y atacar.
 * Objeto_Avanza lleva a cada uno y llama a las demas. */
#include "funciones.h"

/* 0x8002D308: el objeto o da un paso hacia (destino_x, destino_y), o hacia
 * dir_empuje si lo estan empujando (cuenta empuje, con velocidad 0x400).
 * Devuelve 0 si no puede.
 * - Si ya ha llegado (DIR_NINGUNA) pasa a la siguiente de sus 4 zonas (punto), salvo con vision.
 * - rumbos limita las direcciones: 2, solo en diagonal; otro valor, solo rectas.
 * - Objeto_MiraCasilla dice que hay en la casilla de destino. Con 0xF lo hiere
 *   (Objeto_RecibeAtaque) y no lo mueve, menos a los de BANDERA_TRAMPA o BANDERA_INVULNERABLE, el
 *   PERSONAJE_SOMBRA y CLASE_JEFE, que pasan. Bane tambien pasa por CASILLA_CHARCO, que pone el.
 * - Si esta ocupada: en MODO_ZONA, Objeto_VuelveASuZona. PERSONAJE_OSITO pasa a OBJETO_CAE si choca
 *   con Kain (HAY_ENEMIGO) o, si no, a MODO_ACECHA. Los demas, con vision, la rodean: en diagonal
 *   prueba a mover una sola coordenada y, en recto, se va hacia el lado de la casilla en el que
 *   esta; sin vision, siguiente zona.
 * - Al moverse pasa su marca numero a la casilla nueva de g_ocupacion y, si no lo empujan, mira
 *   hacia donde anda. Al acabar el empujon vuelve a OBJETO_ANDA y Bane elige otro destino al azar. */
int Objeto_DaPaso(Objeto *o)
{
    char cuadro[9] = { 0, 1, 2, 3, 4, 3, 2, 1, 0 };
    unsigned char hecho = 0; /* nada lo cambia: siempre sigue */
    int vel;
    unsigned char dir;
    unsigned char x;
    unsigned char y;
    long px;
    long py;
    int r;
    int a;
    int b;

    vel = o->velocidad;
    if (o->empuje > 0) {
        dir = o->dir_empuje;
        vel = 0x400;
    } else {
        r = Objeto_DaDireccion(o->destino_x, o->destino_y, o);
        dir = r;
        if (dir == DIR_NINGUNA) {
            if (o->vision == 0) {
                o->punto = (o->punto + 1) & 3;
                return 1;
            }
            return 0;
        }
        if (o->rumbos != 0) {
            if (o->rumbos == 2) {
                dir = r | 1;
            } else {
                dir = r & 6;
            }
        }
    }
    px = vel * g_avance_x[dir] + o->px;
    py = vel * g_avance_y[dir] + o->py;
    x = (px + g_avance_x[dir]) >> 21;
    y = (py + g_avance_y[dir]) >> 21;
    r = Objeto_MiraCasilla(x, y, o);
    if (r == CASILLA_MANCHA) {
        if (!(o->banderas & (BANDERA_TRAMPA | BANDERA_INVULNERABLE)) && o->tipo != PERSONAJE_SOMBRA
               && o->clase != CLASE_JEFE) {
            o->vida = -1;
            Objeto_RecibeAtaque(o, CUERPO_SE_DESHACE, 200, 0);
            return 1;
        }
    } else if ((r != CASILLA_CHARCO || o->tipo != PERSONAJE_BANE) && r != CASILLA_LIBRE) {
        if (o->con_destino == 0 && o->modo == MODO_ZONA) {
            Objeto_VuelveASuZona(o);
            return 1;
        }
        if (o->tipo == PERSONAJE_OSITO) {
            if (r == HAY_ENEMIGO && g_kain->estado != KAIN_HECHIZO) {
                Elzevir_RevientaAyudante(o, 1);
                Sonido_TocaEn(SONIDO_EXPLODE, 0x400, o->x, o->y);
                return 1;
            }
            o->modo = MODO_ACECHA;
            if (o->mecha == 0) {
                o->mecha = 600;
            }
            return 1;
        }
        if (o->vision != 0) {
            if (dir & 1) {
                if (Objeto_MiraCasilla(o->x, y, o) != 0) {
                    if (Objeto_MiraCasilla(x, o->y, o) != 0) {
                        return 0;
                    }
                    y = o->y;
                    py = o->py;
                } else {
                    x = o->x;
                    px = o->px;
                }
            } else if (dir & 2) {
                if (((py >> 16) & 0x1F) < 0x10) {
                    y--;
                    if (Objeto_MiraCasilla(o->x, y, o) != 0) {
                        return 0;
                    }
                    px = o->px;
                    x = o->x;
                    py = vel * g_avance_y[0] + o->py;
                } else {
                    y++;
                    if (Objeto_MiraCasilla(o->x, y, o) != 0) {
                        return 0;
                    }
                    x = o->x;
                    px = o->px;
                    py = vel * g_avance_y[4] + o->py;
                }
            } else {
                if (((px >> 16) & 0x1F) < 0x10) {
                    x--;
                    if (Objeto_MiraCasilla(x, o->y, o) != 0) {
                        return 0;
                    }
                    py = o->py;
                    y = o->y;
                    px = vel * g_avance_x[6] + o->px;
                } else {
                    x++;
                    if (Objeto_MiraCasilla(x, o->y, o) != 0) {
                        return 0;
                    }
                    py = o->py;
                    y = o->y;
                    px = vel * g_avance_x[2] + o->px;
                }
            }
        } else {
            o->punto = (o->punto + 1) & 3;
            return 1;
        }
    }
    o->px = px;
    o->py = py;
    g_ocupacion[o->x][o->y] = 0;
    o->x = x;
    o->y = y;
    g_ocupacion[x][y] = o->numero;
    if (!hecho) {
        if (o->empuje <= 0) {
            o->dir = dir;
            o->dir_anim = cuadro[dir];
        }
        if (o->empuje > 0) {
            o->empuje--;
            if (o->empuje == 0) {
                o->estado = OBJETO_ANDA;
                if (o->tipo == PERSONAJE_BANE) {
                    a = Azar_Entre(0x17, 0x23);
                    b = Azar_Entre(0x25, 0x2D);
                    o->destino_x = a * 32 + 16;
                    o->destino_y = b * 32 + 16;
                }
            }
        }
    }
    return 1;
}

/* 0x8002D820: que encuentra el objeto o en la casilla (x, y). Devuelve el valor de g_mapa.tipos si
 * no es 0; si g_ocupacion esta vacia, 0 (0x16 fuera del mapa). Con Kain (NUMERO_KAIN): si o tiene
 * BANDERA_REVIENTA y Kain no FORMA_NIEBLA, le hace dano (Kain_RecibeGolpe; salvo parpadeo) y, menos
 * las dos bolas de pinchos y Bane o si Kain salta (KAIN_HECHIZO), o pierde la vida
 * (Objeto_RecibeAtaque); devuelve HAY_ENEMIGO, o HAY_ALIADO con FORMA_DISFRAZ o g_beguile. Su
 * propia marca da 0; otro objeto da 0x14 o 0x15 segun g_batalla (mismo bando) o g_hate. */
int Objeto_MiraCasilla(unsigned char x, unsigned char y, Objeto *o)
{
    int v;
    Objeto *p;

    v = g_mapa.tipos[x][y];
    if (v != 0) {
        return v;
    }
    v = g_ocupacion[x][y];
    if (v != 0) {
    if (v == NUMERO_KAIN && (o->banderas & BANDERA_REVIENTA) && g_kain->forma != FORMA_NIEBLA) {
        if (g_parpadeo != 0) {
            return HAY_ENEMIGO;
        }
        if (o->tipo != PERSONAJE_BOLA_PINCHOS && o->tipo != PERSONAJE_BOLA_PINCHOS_ROJA
               && g_kain->estado != KAIN_HECHIZO) {
            Kain_RecibeGolpe(o, 0);
            if (o->tipo != PERSONAJE_BANE) {
                o->vida = 0;
                Objeto_RecibeAtaque(o, CUERPO_REVIENTA, 150, 0);
            }
        } else {
            Kain_RecibeGolpe(o, 0);
        }
        return HAY_ENEMIGO;
    }
    if (v == NUMERO_KAIN) {
        if (g_kain->forma == FORMA_DISFRAZ || g_beguile != 0) {
            return HAY_ALIADO;
        }
        return HAY_ENEMIGO;
    }
    if (v == o->numero) {
        return 0;
    }
    if (g_batalla != 0) {
        p = &g_mapa.objetos[v - 1];
        if (p->bando != o->bando) {
            return HAY_ENEMIGO;
        }
        return HAY_ALIADO;
    }
    if (g_hate == 0) {
        return HAY_ALIADO;
    }
    if (o->banderas & BANDERA_TRAMPA) {
        return HAY_ALIADO;
    }
    return HAY_ENEMIGO;
    }
    if (x >= 81 || y >= 81) {
        return HAY_BORDE;
    }
    return 0;
}

/* 0x8002DA38: direccion (DIR_) desde el objeto hacia el pixel (x, y), con margen de 4 pixeles, via
 * g_direccion_signos (girada 180 grados si ataque es ATAQUE_NINGUNO). Con MODO_ZONA o MODO_ELZEVIR y
 * con_destino a 0 devuelve la que dejo Objeto_VuelveASuZona en ruta[2].x. La posicion en pixeles es
 * la mitad alta de px y py. */
inline int Objeto_DaDireccion(int x, int y, Objeto *o)
{
    int d;
    int dx;
    int dy;

    if ((o->modo != MODO_ZONA && o->modo != MODO_ELZEVIR) || o->con_destino != 0) {
        d = 0;
        dx = x - (o->px >> 16);
        dy = y - (o->py >> 16);
        if (dx < -4) {
            d = LADO_IZQUIERDA;
        } else if (dx > 4) {
            d = LADO_DERECHA;
        }
        if (dy < -4) {
            d += LADO_ARRIBA;
        } else if (dy > 4) {
            d += LADO_ABAJO;
        }
        if (o->ataque != ATAQUE_NINGUNO) {
            return g_direccion_signos[d];
        }
        d = g_direccion_signos[d];
        d += 4;
        return d & 7;
    }
    return o->ruta[2].x & 7;
}

/* 0x8002DB04: direccion de la casilla (x, y) vista desde obj, segun la tabla
 * g_direccion_signos: 8 a la izquierda, 4 a la derecha, +1 arriba, +2 abajo. */
int Objeto_DaDireccionCasilla(int x, int y, Objeto *obj)
{
    int dir;

    dir = 0;
    x -= obj->px >> 21;
    y -= obj->py >> 21;
    if (x < 0) {
        dir = LADO_IZQUIERDA;
    } else if (x > 0) {
        dir = LADO_DERECHA;
    }
    if (y < 0) {
        dir += LADO_ARRIBA;
    } else if (y > 0) {
        dir += LADO_ABAJO;
    }
    return g_direccion_signos[dir];
}

/* 0x8002DB68: direccion del punto (x1, y1) visto desde (x2, y2), como indice
 * de la tabla g_direccion_signos: 8 si x1 < x2, 4 si x1 > x2, mas 1 si y1 < y2 y
 * 2 si y1 > y2 (0 si son el mismo punto). */
int Casilla_DaDireccion(int x1, int y1, int x2, int y2)
{
    int dir;

    dir = 0;
    x1 -= x2;
    y1 -= y2;
    if (x1 < 0) {
        dir = LADO_IZQUIERDA;
    } else if (x1 > 0) {
        dir = LADO_DERECHA;
    }
    if (y1 < 0) {
        dir += LADO_ARRIBA;
    } else if (y1 > 0) {
        dir += LADO_ABAJO;
    }
    return g_direccion_signos[dir];
}

/* 0x8002DBBC: cambia la direccion o->dir por giro[dir][d], tabla local de 9 x 9 en .rodata (la fila
 * y la columna de DIR_NINGUNA dan siempre DIR_NINGUNA). */
void Objeto_Gira(Objeto *o, int d)
{
    unsigned char giro[9][9] = {
        { 0, 1, 1, 1, 1, 7, 7, 7, 8 },
        { 0, 1, 2, 2, 2, 2, 0, 0, 8 },
        { 1, 1, 2, 3, 3, 3, 3, 1, 8 },
        { 2, 2, 2, 3, 4, 4, 4, 4, 8 },
        { 5, 3, 3, 3, 4, 5, 5, 5, 8 },
        { 6, 6, 4, 4, 4, 5, 6, 6, 8 },
        { 7, 7, 7, 5, 5, 5, 6, 7, 8 },
        { 0, 0, 0, 0, 6, 6, 6, 7, 8 },
        { 8, 8, 8, 8, 8, 8, 8, 8, 8 },
    };

    o->dir = giro[o->dir][d];
}

/* 0x8002DCA4: un paso del objeto o (s es el sprite de su plantilla). Baja sus
 * cuentas y sigue segun su estado:
 * - OBJETO_ANDA: va hacia su destino, segun su modo. Casi todos hacen lo mismo: elegir destino
 *   (Objeto_PersigueSiVe, Objeto_PersigueKain, Objeto_PersigueCercano, Objeto_PersigueSenalado o
 *   Objeto_AcechaEnZona), ver si ataca (Objeto_EligeAtaque o Objeto_EligeGolpe), andar
 *   (Objeto_DaPaso) y empezar el ataque (Objeto_EmpiezaAtaque). Al llegar o chocar pasa a la
 *   casilla siguiente (punto).
 * - OBJETO_ATACA, OBJETO_ATACA2 y OBJETO_ATACA3: en el cuadro marcado en marcas mira a quien da
 *   (Objeto_GolpeaDelante con el alcance de cada ataque o 1).
 * - OBJETO_EMPUJADO: lo empujan (Objeto_PoneEmpujado). OBJETO_SITIO: golpea alrededor
 *   (Objeto_GolpeaAlrededor).
 * - OBJETO_ATURDIDO: espera y, si no le queda vida, pasa a OBJETO_CAE.
 * - OBJETO_CAE: muere. Libera su casilla; al acabar sus cuadros, los munecos, PERSONAJE_ZOMBI_GRIS
 *   y los tres esqueletos rojos vuelven a tener vida al cabo de un rato (levanta al azar), Mortanius
 *   desaparece y los demas acaban en Objeto_Desaparece, algunos con su voz. PERSONAJE_OSITO y el
 *   PERSONAJE_ESQUELETO_VERDE golpean a Kain al caer si esta al lado.
 * Al final atiende fase (Objeto_SaltaAlAzar y Objeto_SaltaJuntoAKain). */
void Objeto_Avanza(Objeto *o, SpriteObjeto *s)
{
    int r;

    if (o->insiste_cuenta > 0) {
        o->insiste_cuenta--;
    }
    if (o->prepara_cuenta != 0) {
        o->prepara_cuenta--;
    }
    if (o->reposa_cuenta != 0) {
        o->reposa_cuenta--;
    }
    if (o->unk46 != 0) {
        o->unk46--;
    }
    if (o->traslado_cuenta != 0) {
        o->traslado_cuenta--;
    }
    switch (o->estado) {
    case OBJETO_EMPUJADO:
        Objeto_PoneEmpujado(o);
        if (o->empuje == 0) {
            o->estado = OBJETO_ANDA;
        }
        break;
    case OBJETO_SITIO:
        o->se_mueve = 1;
        if (s->marcas[o->cuadro] != 0 && (o->banderas & BANDERA_TRAMPA)) {
            Objeto_GolpeaAlrededor(o, 5);
        }
        break;
    case OBJETO_ATURDIDO:
        o->se_mueve = 1;
        if (o->aturdido != 0) {
            if (o->paso == 0) {
                if ((o->aturdido & 3) == 0) {
                    Sonido_TocaLatidoEn(o->x, o->y);
                }
                o->aturdido--;
            }
        } else if (o->vida <= 0) {
            Sonido_TocaMuerteObjeto(o);
            o->estado = OBJETO_CAE;
            o->anim = ANIM_CAE;
            o->paso = 1;
            if (o->con_destino != 0) {
                o->velocidad = g_mapa.plantillas[o->plantilla].velocidad_caza;
            } else {
                o->velocidad = g_mapa.plantillas[o->plantilla].velocidad_paseo;
            }
            o->espera = 1;
            o->dir_anim = DIR_ABAJO;
            o->dir = DIR_ABAJO;
            o->espera_cuenta = 0;
        } else {
            o->estado = OBJETO_ANDA;
            if (o->con_destino != 0) {
                o->velocidad = g_mapa.plantillas[o->plantilla].velocidad_caza;
            } else {
                o->velocidad = g_mapa.plantillas[o->plantilla].velocidad_paseo;
            }
            o->espera = 1;
            o->dir_anim = DIR_ABAJO;
            o->dir = DIR_ABAJO;
            o->espera_cuenta = 0;
            o->aturdido = 50;
        }
        break;
    case OBJETO_CAE:
        o->se_mueve = 1;
        if (g_ocupacion[o->x][o->y] != NUMERO_KAIN) {
            g_ocupacion[o->x][o->y] = 0;
        }
        if ((o->paso == 8 && o->tipo == PERSONAJE_OSITO) || (o->paso == 0x34 && o->tipo == PERSONAJE_ESQUELETO_VERDE)) {
            g_kain_sujeto = 0;
            if (o->tipo == PERSONAJE_OSITO) {
                if (o->x <= g_kain->x + 1 && o->x >= g_kain->x - 1
                    && o->y <= g_kain->y + 1 && o->y >= g_kain->y - 1) {
                    o->dir = (g_kain->dir + 4) & 7;
                    Kain_RecibeGolpe(o, 0);
                    o->dir = DIR_ABAJO;
                }
            } else if (o->tipo == PERSONAJE_ESQUELETO_VERDE) {
                if (Kain_EstaCerca(o->x, o->y, 1)) {
                    o->dir = (g_kain->dir + 4) & 7;
                    Kain_RecibeGolpe(o, 0);
                }
            }
        } else if (o->tipo == PERSONAJE_ELZEVIR && g_elzevir_voces < 2) {
            o->estado = OBJETO_ANDA;
            o->anim = ANIM_ANDA;
            o->vida = 1;
            if ((g_audio_tipo == AUDIO_MUSICA && g_voces_primera == g_voces_ultima) || g_volumen_voz == 0) {
                if (g_elzevir_voces == 0) {
                    Voz_Encola(0x25);
                    g_elzevir_voces = 1;
                } else {
                    g_elzevir_voces = 2;
                }
            }
        }
        if (o->paso == 0) {
            o->paso = g_personajes_pasos[o->plantilla][o->anim] - 1;
            if (o->tipo == PERSONAJE_MUNECO || o->tipo == PERSONAJE_MUNECO_MARRON || o->tipo == PERSONAJE_ZOMBI_GRIS
                || (o->tipo >= PERSONAJE_ESQUELETO_ROJO && o->tipo <= PERSONAJE_ESQUELETO_ROJO_HACHA)) {
                o->levanta = Azar_Entre(30, 180);
                o->paso = g_personajes_pasos[o->plantilla][o->anim] - 1;
                o->vida = g_mapa.plantillas[o->plantilla].vida;
            } else if (o->tipo == PERSONAJE_MORTANIUS) {
                o->paso = g_personajes_pasos[o->plantilla][o->anim] - 1;
                o->estado = OBJETO_FUERA;
                o->quitado = QUITADO_CUERPO;
                o->desvanece = 0x80;
                o->efecto = CUERPO_ENTERO;
                o->sistema = 0x3C;
            } else {
                Objeto_Desaparece(o, QUITADO_CUERPO);
                if (o->tipo == PERSONAJE_AZIMUTH) {
                    g_azimuth_muerta = 1;
                    Voz_Encola(0x52);
                } else if (o->tipo == PERSONAJE_ELZEVIR) {
                    Voz_Encola(0x172);
                    g_elzevir_muerto = 1;
                } else if (o->tipo == PERSONAJE_BANE && g_dejoule_muerta == 0 && g_dejoule_corros == 1) {
                    DeJoule_EnciendeCorro();
                    DeJoule_LanzaCorro();
                } else if (o->tipo == PERSONAJE_OTTMAR && g_num_mapa == 44 && g_seccion == 21) {
                    Voz_Encola(0x97);
                    Voz_Encola(0xD2);
                    Voz_Encola(0x9);
                    Voz_Encola(0x98);
                }
            }
        }
        break;
    case OBJETO_ATACA:
        o->se_mueve = 1;
        if (o->tipo == PERSONAJE_UNSPOKEN && o->paso == 10
            && Kain_EstaCerca(g_unspoken_objeto->x, g_unspoken_objeto->y, 1)) {
            Kain_RecibeGolpe(o, 0);
        }
        if (s->marcas[o->cuadro] != 0 && o->cuadro_nuevo != 0) {
            o->cuadro_nuevo = 0;
            Sonido_TocaArmaObjeto(o, 0);
            Objeto_GolpeaDelante(o, o->alcance);
            o->ha_saltado = 0;
        }
        break;
    case OBJETO_ATACA2:
        o->se_mueve = 1;
        if (s->marcas[o->cuadro] != 0 && o->cuadro_nuevo != 0) {
            o->cuadro_nuevo = 0;
            Sonido_TocaArmaObjeto(o, 1);
            Objeto_GolpeaDelante(o, o->alcance2);
        }
        break;
    case OBJETO_ATACA3:
        o->se_mueve = 1;
        if (s->marcas[o->cuadro] != 0 && o->cuadro_nuevo != 0) {
            o->cuadro_nuevo = 0;
            Sonido_TocaChoque();
            Objeto_GolpeaDelante(o, 1);
        }
        break;
    case OBJETO_ANDA:
        switch (o->modo) {
        case MODO_ACECHA:
            Objeto_AcechaEnZona(o);
            if ((o->tipo == PERSONAJE_ZOMBI || o->tipo == PERSONAJE_ZOMBI_GRIS) && (o->banderas & BANDERA_OCUPA)) {
                if (!(o->banderas & BANDERA_LEVANTADO)) {
                    o->estado = OBJETO_ATACA2;
                    o->anim = ANIM_ATACA2;
                    o->se_mueve = 1;
                } else {
                    r = Objeto_EligeAtaque(o);
                    o->se_mueve = Objeto_DaPaso(o);
                    if (o->con_destino != 0 && r != 0) {
                        Objeto_EmpiezaAtaque(o, r);
                    }
                }
            } else {
                r = Objeto_EligeAtaque(o);
                o->se_mueve = Objeto_DaPaso(o);
                if (o->con_destino != 0 && r != 0) {
                    if (o->tipo == PERSONAJE_OSITO) {
                        if (g_kain->estado != KAIN_HECHIZO) {
                            Elzevir_RevientaAyudante(o, 1);
                            Sonido_TocaEn(SONIDO_EXPLODE, 0x400, o->x, o->y);
                        }
                    } else {
                        Objeto_EmpiezaAtaque(o, r);
                    }
                }
            }
            break;
        case MODO_RUTA:
            Objeto_PersigueSiVe(o);
            o->banderas |= BANDERA_OCUPA;
            r = Objeto_EligeAtaque(o);
            o->se_mueve = Objeto_DaPaso(o);
            if (r != 0) {
                Objeto_EmpiezaAtaque(o, r);
            }
            if (o->dir == DIR_NINGUNA || o->se_mueve == 0) {
                o->punto = (o->punto + 1) & 3;
            }
            break;
        case MODO_ZONA:
            Objeto_PersigueSiVe(o);
            o->banderas |= BANDERA_OCUPA;
            r = Objeto_EligeAtaque(o);
            if (o->x < o->ruta[0].x || o->x > o->ruta[1].x || o->y < o->ruta[0].y || o->y > o->ruta[1].y
                || o->se_mueve == 0) {
                Objeto_VuelveASuZona(o);
            }
            o->se_mueve = Objeto_DaPaso(o);
            if (r != 0) {
                Objeto_EmpiezaAtaque(o, r);
            }
            break;
        case MODO_VA_Y_VIENE:
            Objeto_PersigueSiVe(o);
            if (o->estado != OBJETO_SITIO) {
                o->se_mueve = Objeto_DaPaso(o);
            }
            if (o->con_destino != 0) {
                r = Objeto_EligeAtaque(o);
                if (r != 0) {
                    Objeto_EmpiezaAtaque(o, r);
                }
            } else if (o->ruta[o->punto + 2].y == 0) {
                o->ruta[o->punto + 2].y = o->ruta[o->punto + 2].x;
                o->estado = OBJETO_ANDA;
                o->anim = ANIM_ANDA;
                o->punto ^= 1;
            } else if (Objeto_AlcanzaDestino(o)) {
                if (o->estado != OBJETO_SITIO) {
                    o->estado = OBJETO_SITIO;
                    o->anim = ANIM_SITIO;
                    o->dir = DIR_ABAJO;
                    o->dir_anim = DIR_ABAJO;
                } else {
                    if (o->paso == 0) {
                        o->ruta[o->punto + 2].y--;
                    }
                    o->dir = DIR_ABAJO;
                    o->dir_anim = DIR_ABAJO;
                    o->estado = OBJETO_SITIO;
                    o->anim = ANIM_SITIO;
                }
            }
            break;
        case MODO_SITIO:
            o->estado = OBJETO_SITIO;
            o->anim = ANIM_SITIO;
            o->dir = DIR_ABAJO;
            o->dir_anim = DIR_ABAJO;
            o->se_mueve = 1;
            if (s->marcas[o->cuadro] != 0) {
                Objeto_GolpeaAlrededor(o, 5);
            }
            break;
        case MODO_PERSIGUE:
            o->banderas |= BANDERA_OCUPA;
            Objeto_PersigueKain(o);
            r = Objeto_EligeAtaque(o);
            o->se_mueve = Objeto_DaPaso(o);
            if (r != 0) {
                Objeto_EmpiezaAtaque(o, r);
            }
            if (o->dir == DIR_NINGUNA) {
                o->punto = (o->punto + 1) & 3;
            }
            break;
        case MODO_ANDA:
            o->se_mueve = Objeto_DaPaso(o);
            if (o->estado != OBJETO_CAE) {
                o->estado = OBJETO_ANDA;
                o->anim = ANIM_ANDA;
            }
            o->con_destino = 0;
            break;
        case MODO_SITIO_LIBRE:
            if (g_ocupacion[o->x][o->y] != NUMERO_KAIN) {
                g_ocupacion[o->x][o->y] = 0;
            }
            o->estado = OBJETO_SITIO;
            o->anim = ANIM_SITIO;
            o->dir = DIR_ABAJO;
            o->se_mueve = 1;
            o->dir_anim = DIR_ABAJO;
            break;
        case MODO_NADA:
            o->se_mueve = 0;
            break;
        case MODO_ELZEVIR:
            g_elzevir_espera--;
            if (g_elzevir_espera == 0) {
                g_elzevir_espera = 120;
                o->destino_x = g_kain->px >> 16;
                o->destino_y = g_kain->py >> 16;
                o->con_destino = 1;
                r = Objeto_EligeAtaque(o);
            } else {
                o->destino_x = o->ruta[o->punto].x * 32 + 16;
                o->destino_y = o->ruta[o->punto].y * 32 + 16;
                o->con_destino = 0;
            }
            if (!(o->x > o->ruta[0].x && o->x < o->ruta[1].x && o->y > o->ruta[0].y && o->y < o->ruta[1].y)) {
                Objeto_VuelveASuZona(o);
            }
            o->se_mueve = Objeto_DaPaso(o);
            if (r != 0) {
                Objeto_EmpiezaAtaque(o, r);
            }
            break;
        case MODO_CERCANO:
            Objeto_PersigueCercano(o);
            r = Objeto_EligeGolpe(o);
            o->se_mueve = Objeto_DaPaso(o);
            if (o->con_destino != 0 && r != 0) {
                Objeto_EmpiezaAtaque(o, r);
            }
            break;
        case MODO_SENALADO:
            Objeto_PersigueSenalado(o);
            r = Objeto_EligeGolpe(o);
            o->se_mueve = Objeto_DaPaso(o);
            if (o->con_destino != 0 && r != 0) {
                Objeto_EmpiezaAtaque(o, r);
            }
            break;
        case MODO_SOLO_PASOS:
            o->se_mueve = Objeto_DaPaso(o);
            break;
        }
        break;
    case OBJETO_FUERA:
        break;
    }
    if (o->fase >= FASE_VA_AL_AZAR) {
        Objeto_SaltaAlAzar(o);
    } else if (o->fase != FASE_NINGUNA) {
        Objeto_SaltaJuntoAKain(o);
    }
}

/* 0x8002EB70: como Objeto_PersigueKain, el objeto o elige hacia donde va (destino_x, destino_y).
 * Con g_hate (y sin BANDERA_TRAMPA) va al otro objeto mas cercano o a Kain. Si no, solo persigue a
 * Kain si esta a menos de vision casillas o ya tenia insiste_cuenta; con CLASE_GENTE_CIEGA, solo si
 * la direccion hacia Kain (tabla g_direccion_signos) se acerca a dir. Si no, vuelve a la casilla de
 * su ruta por la que va (punto). */
void Objeto_PersigueSiVe(Objeto *o)
{
    Objeto *p;
    Objeto *b;
    int hay;
    int m;
    int d;
    int i;
    int n;
    int dx;
    int dy;
    int t;

    hay = 0;
    if (g_hate != 0 && !(o->banderas & BANDERA_TRAMPA)) {
        p = g_mapa.objetos;
        m = 200000000;
        for (i = 0; i < 32; i++, p++) {
            if (p == o || p->estado >= OBJETO_CAE || (p->banderas & BANDERA_TRAMPA)) {
                continue;
            }
            d = abs(o->x - p->x) + abs(o->y - p->y);
            if (d < m) {
                m = d;
                b = p;
                hay = 1;
            }
        }
        if (hay) {
            o->destino_x = b->px >> 16;
            o->destino_y = b->py >> 16;
        } else {
            o->destino_x = g_kain->px >> 16;
            o->destino_y = g_kain->py >> 16;
        }
        o->con_destino = 1;
        o->velocidad = o->velocidad_caza;
        return;
    }
    if ((((!((((g_kain->forma == FORMA_DISFRAZ || g_beguile != 0) && !(o->banderas & BANDERA_RECONOCE))
             && (o->clase == CLASE_GENTE || o->clase == CLASE_GENTE_CIEGA))
            || (g_kain->armadura == ARMADURA_HUESO && o->clase == CLASE_NO_MUERTO))
          || g_kain->forma == FORMA_POSEIDO)
         && hay == 0 && abs(g_kain->x - o->x) < o->vision
         && abs(g_kain->y - o->y) < o->vision)
        || o->insiste_cuenta != 0) && g_kain->vida > 0) {
        if (o->clase == CLASE_GENTE_CIEGA) {
            n = 0;
            dx = g_kain->x - (o->px >> 21);
            dy = g_kain->y - (o->py >> 21);
            if (dx < 0) {
                n = LADO_IZQUIERDA;
            } else if (dx > 0) {
                n = LADO_DERECHA;
            }
            if (dy < 0) {
                n += LADO_ARRIBA;
            } else if (dy > 0) {
                n += LADO_ABAJO;
            }
            t = g_direccion_signos[n];
            if (o->dir - t >= 2) {
                return;
            }
        }
        o->con_destino = 1;
        if (o->insiste_cuenta == 0) {
            o->insiste_cuenta = o->insiste;
        }
        o->velocidad = o->velocidad_caza;
        o->destino_x = g_kain->px >> 16;
        o->destino_y = g_kain->py >> 16;
    } else {
        o->con_destino = 0;
        o->velocidad = o->velocidad_paseo;
        o->destino_x = o->ruta[o->punto].x * 32 + 16;
        o->destino_y = o->ruta[o->punto].y * 32 + 16;
    }
}

/* 0x8002EEE0: el objeto o elige hacia donde va (destino_x, destino_y). Con g_hate, al otro objeto
 * de g_mapa.objetos mas cercano (distancia en casillas; vivo y sin BANDERA_TRAMPA) o, si no hay, a
 * Kain. Si no, va hacia Kain mientras viva, salvo que huya (con FORMA_DISFRAZ o g_beguile y sin
 * BANDERA_RECONOCE, y sin clase): entonces se queda en su sitio. El asesino apunta 0x16 y 0x10
 * pixeles mas alla. */
void Objeto_PersigueKain(Objeto *o)
{
    Objeto *p;
    Objeto *b;
    int hay;
    int m;
    int d;
    int i;

    hay = 0;
    if (g_hate != 0) {
        p = g_mapa.objetos;
        m = 200000000;
        for (i = 0; i < 32; i++, p++) {
            if (p == o || p->estado >= OBJETO_CAE || (p->banderas & BANDERA_TRAMPA)) {
                continue;
            }
            d = abs(o->x - p->x) + abs(o->y - p->y);
            if (d < m) {
                m = d;
                b = p;
                hay = 1;
            }
        }
        if (hay) {
            o->destino_x = b->px >> 16;
            o->destino_y = b->py >> 16;
        } else {
            o->destino_x = g_kain->px >> 16;
            o->destino_y = g_kain->py >> 16;
        }
        o->con_destino = 1;
        o->velocidad = o->velocidad_caza;
        return;
    }
    if ((((g_kain->forma == FORMA_DISFRAZ || g_beguile != 0) && !(o->banderas & BANDERA_RECONOCE)) || hay)
        && o->clase == CLASE_GENTE) {
        o->con_destino = 0;
        o->velocidad = o->velocidad_paseo;
        o->destino_x = o->px >> 16;
        o->destino_y = o->py >> 16;
    } else if (g_kain->vida > 0) {
        o->con_destino = 1;
        if (o->insiste_cuenta == 0) {
            o->insiste_cuenta = o->insiste;
        }
        o->velocidad = o->velocidad_caza;
        o->destino_x = g_kain->px >> 16;
        o->destino_y = g_kain->py >> 16;
        if (o->tipo == PERSONAJE_ASESINO) {
            o->destino_x += 0x16;
            o->destino_y += 0x10;
        }
    } else {
        o->con_destino = 0;
        o->velocidad = o->velocidad_paseo;
        o->destino_x = o->px >> 16;
        o->destino_y = o->py >> 16;
    }
}

/* 0x8002F0FC: el objeto o elige destino (destino_x, destino_y, en pixeles): el objeto de
 * g_mapa.objetos mas cercano (sin bando y con estado menor que OBJETO_CAE), o Kain si esta vivo y
 * mas cerca. Con destino, con_destino = 1 y velocidad = velocidad_caza; sin ninguno se queda donde
 * esta (con_destino = 0, velocidad = velocidad_paseo). */
void Objeto_PersigueCercano(Objeto *o)
{
    Objeto *p;
    Objeto *t;
    int found;
    int best;
    int i;
    int d;

    found = 0;
    p = g_mapa.objetos;
    best = 200000000;
    for (i = 0; i < 32; i++, p++) {
        if (p != o && p->bando == 0 && p->estado < OBJETO_CAE) {
            d = abs(o->x - p->x) + abs(o->y - p->y);
            if (d < best) {
                best = d;
                t = p;
                found = 1;
            }
        }
    }
    if (found) {
        d = abs(o->x - g_kain->x) + abs(o->y - g_kain->y);
        if (d < best && g_kain->vida > 0) {
            o->destino_x = g_kain->px >> 16;
            o->destino_y = g_kain->py >> 16;
        } else {
            o->destino_x = t->px >> 16;
            o->destino_y = t->py >> 16;
        }
        o->con_destino = 1;
        o->velocidad = o->velocidad_caza;
    } else if (g_kain->vida > 0) {
        o->destino_x = g_kain->px >> 16;
        o->destino_y = g_kain->py >> 16;
        o->velocidad = o->velocidad_caza;
        o->con_destino = 1;
    } else {
        o->con_destino = 0;
        o->destino_x = o->px >> 16;
        o->destino_y = o->py >> 16;
        o->velocidad = o->velocidad_paseo;
    }
}

/* 0x8002F2B0: busca el objeto de g_mapa.objetos mas cercano a o (en casillas, |dx| + |dy|) entre
 * los que se pueden seguir (bando) y estan en un estado menor que OBJETO_CAE. Si hay alguno, su
 * posicion en pixeles pasa a ser el destino de o (destino_x, destino_y) con velocidad =
 * velocidad_caza y con_destino = 1; si no, el destino es donde ya esta, con velocidad =
 * velocidad_paseo y con_destino = 0. */
void Objeto_PersigueSenalado(Objeto *o)
{
    Objeto *p;
    Objeto *cerca;
    int hay;
    int min;
    int i;
    int d;

    hay = 0;
    p = g_mapa.objetos;
    min = 200000000;
    for (i = 0; i < 0x20; i++, p++) {
        if (p != o && p->bando != 0 && p->estado < OBJETO_CAE) {
            d = abs(o->x - p->x) + abs(o->y - p->y);
            if (d < min) {
                min = d;
                cerca = p;
                hay = 1;
            }
        }
    }
    if (hay) {
        o->destino_x = cerca->px >> 16;
        o->destino_y = cerca->py >> 16;
        o->velocidad = o->velocidad_caza;
        o->con_destino = 1;
    } else {
        o->destino_x = o->px >> 16;
        o->destino_y = o->py >> 16;
        o->velocidad = o->velocidad_paseo;
        o->con_destino = 0;
    }
}

/* 0x8002F3AC: como Objeto_PersigueSiVe, el objeto o elige hacia donde va (destino_x, destino_y),
 * pero este puede estar escondido (sin BANDERA_OCUPA). Con g_hate (y sin BANDERA_TRAMPA) va al otro
 * objeto mas cercano o a Kain. Si no, solo persigue a Kain si esta dentro de su zona (ruta[0] y
 * ruta[1]) o ya tenia insiste_cuenta; si no, vuelve a su casilla (ruta[3]). Cuando iria a por el y
 * sigue escondido, y su casilla esta libre, primero aparece: OBJETO_ATACA2 mirando a su destino,
 * con el sonido de Sonido_TocaZombie, y ocupa la casilla en g_ocupacion. */
void Objeto_AcechaEnZona(Objeto *o)
{
    char cuadro[9] = { 0, 1, 2, 3, 4, 3, 2, 1, 0 };
    Objeto *p;
    Objeto *b;
    int hay;
    int m;
    int d;
    int i;

    o->con_destino = 0;
    hay = 0;
    if (g_hate != 0 && !(o->banderas & BANDERA_TRAMPA)) {
        p = g_mapa.objetos;
        m = 200000000;
        for (i = 0; i < 32; i++, p++) {
            if (p == o || p->estado >= OBJETO_CAE || (p->banderas & BANDERA_TRAMPA)) {
                continue;
            }
            d = abs(o->x - p->x) + abs(o->y - p->y);
            if (d < m) {
                m = d;
                b = p;
                hay = 1;
            }
        }
        if (!(o->banderas & BANDERA_OCUPA) && g_ocupacion[o->x][o->y] == 0) {
            o->banderas |= BANDERA_OCUPA;
            o->con_destino = 1;
            o->insiste_cuenta = o->insiste;
            o->espera_cuenta = 0;
            o->paso = 0;
            o->dir = Objeto_DaDireccion(o->destino_x, o->destino_y, o);
            o->dir_anim = cuadro[o->dir];
            o->estado = OBJETO_ATACA2;
            o->anim = ANIM_ATACA2;
            g_ocupacion[o->x][o->y] = o->numero;
            Sonido_TocaZombie(o->x, o->y);
        }
        if (hay) {
            o->destino_x = b->px >> 16;
            o->destino_y = b->py >> 16;
        } else {
            o->destino_x = g_kain->px >> 16;
            o->destino_y = g_kain->py >> 16;
        }
        o->con_destino = 1;
        o->velocidad = o->velocidad_caza;
        return;
    }
    if ((((!((((g_kain->forma == FORMA_DISFRAZ || g_beguile != 0) && !(o->banderas & BANDERA_RECONOCE))
             && (o->clase == CLASE_GENTE || o->clase == CLASE_GENTE_CIEGA))
            || (g_kain->armadura == ARMADURA_HUESO && o->clase == CLASE_NO_MUERTO))
          || g_kain->forma == FORMA_POSEIDO)
         && hay == 0 && g_kain->x >= o->ruta[0].x && g_kain->y >= o->ruta[0].y
         && g_kain->x <= o->ruta[1].x && g_kain->y <= o->ruta[1].y)
        || o->insiste_cuenta != 0) && g_kain->vida > 0) {
        if (o->banderas & BANDERA_OCUPA) {
            o->con_destino = 1;
            if (o->insiste_cuenta == 0) {
                o->insiste_cuenta = o->insiste;
            }
            o->velocidad = o->velocidad_caza;
            o->destino_x = g_kain->px >> 16;
            o->destino_y = g_kain->py >> 16;
        }
        if (!(o->banderas & BANDERA_OCUPA) && g_ocupacion[o->x][o->y] == 0) {
            o->banderas |= BANDERA_OCUPA;
            o->con_destino = 1;
            o->insiste_cuenta = o->insiste;
            o->espera_cuenta = 0;
            o->paso = 0;
            o->dir = Objeto_DaDireccion(o->destino_x, o->destino_y, o);
            o->dir_anim = cuadro[o->dir];
            o->estado = OBJETO_ATACA2;
            o->anim = ANIM_ATACA2;
            g_ocupacion[o->x][o->y] = o->numero;
            Sonido_TocaZombie(o->x, o->y);
        }
    } else {
        o->con_destino = 0;
        o->velocidad = o->velocidad_paseo;
        o->destino_x = o->ruta[3].x * 32 + 16;
        o->destino_y = o->ruta[3].y * 32 + 16;
    }
}

/* 0x8002FA10: decide si el objeto o usa su primer ataque (devuelve 1) o el
 * segundo (2), o ninguno (0): segun la distancia en casillas a (destino_x, destino_y),
 * los alcances alcance y alcance2 y los tipos ataque y ataque2. */
int Objeto_EligeAtaque(Objeto *o)
{
    int r;
    int d;
    int dy;

    r = 0;
    if (o->con_destino != 0) {
        d = abs(o->x - (o->destino_x >> 5));
        dy = abs(o->y - (o->destino_y >> 5));
        if (d < dy) {
            d = dy;
        }
        if (o->alcance >= d && o->ataque != ATAQUE_NINGUNO) {
            switch (o->ataque) {
            case ATAQUE_CERCA:
                if (Objeto_MiraADestino(o)) {
                    r = 1;
                }
                break;
            case ATAQUE_DISPARA:
                if (Objeto_EstaAlineado(o, 0)) {
                    r = 1;
                }
                break;
            case ATAQUE_CREA:
                if (Objeto_PuedeCrear(o, 0)) {
                    Objeto_CreaCerca(o, 0);
                    r = 1;
                }
                break;
            case ATAQUE_SALTA_A_KAIN:
                if (o->fase == FASE_NINGUNA) {
                    r = 1;
                    o->traslado_brillo = 0xFF00;
                    o->fase = FASE_VA_A_KAIN;
                    o->traslado_cuenta = o->desvanece_dura;
                }
                break;
            case ATAQUE_SALTA_AL_AZAR:
                if (o->fase == FASE_NINGUNA) {
                    r = 1;
                    o->traslado_brillo = 0xFF00;
                    o->fase = FASE_VA_AL_AZAR;
                    o->traslado_cuenta = o->desvanece_dura;
                }
                break;
            default:
                o->ataque = ATAQUE_CERCA;
                break;
            }
        }
        if (o->ataque2 != ATAQUE_NINGUNO && o->alcance2 >= d && (Azar_DeTabla() < o->ataque2_prob || o->alcance < d)) {
            switch (o->ataque2) {
            case ATAQUE_CERCA:
                if (Objeto_MiraADestino(o)) {
                    r = 2;
                }
                break;
            case ATAQUE_DISPARA:
                if (Objeto_EstaAlineado(o, 1)) {
                    r = 2;
                }
                break;
            case ATAQUE_CREA:
                if (Objeto_PuedeCrear(o, 1)) {
                    Objeto_CreaCerca(o, 1);
                    r = 2;
                }
                break;
            case ATAQUE_SALTA_A_KAIN:
                if (o->fase == FASE_NINGUNA && o->ha_saltado == 0) {
                    r = 2;
                    o->traslado_brillo = 0xFF00;
                    o->fase = FASE_VA_A_KAIN;
                    o->traslado_cuenta = o->desvanece_dura;
                }
                break;
            case ATAQUE_SALTA_AL_AZAR:
                if (o->fase == FASE_NINGUNA) {
                    r = 2;
                    o->traslado_brillo = 0xFF00;
                    o->fase = FASE_VA_AL_AZAR;
                    o->traslado_cuenta = o->desvanece_dura;
                }
                break;
            default:
                o->ataque = ATAQUE_CERCA;
                break;
            }
        }
    }
    return r;
}

/* 0x8002FCD8: calcula hacia donde queda (destino_x, destino_y) desde la casilla del
 * objeto o y devuelve 1 si la direccion dir se aparta menos de 4 pasos; si
 * no, o si con_destino es 0, devuelve 0. */
int Objeto_MiraADestino(Objeto *o)
{
    int d;
    int dx;
    int dy;
    int dir;
    int tx;
    int ty;

    if (o->con_destino != 0) {
        tx = o->destino_x >> 5;
        ty = o->destino_y >> 5;
        dx = tx - (o->px >> 21);
        dy = ty - (o->py >> 21);
        d = 0;
        if (dx < 0) {
            d = LADO_IZQUIERDA;
        } else if (dx > 0) {
            d = LADO_DERECHA;
        }
        if (dy < 0) {
            d += LADO_ARRIBA;
        } else if (dy > 0) {
            d += LADO_ABAJO;
        }
        dir = g_direccion_signos[d];
        if (abs(o->dir - dir) < 4) {
            return 1;
        }
    }
    return 0;
}

/* 0x8002FD8C: dice si el objeto o esta alineado con Kain. Segun flag mira
 * ataque2_dato o ataque_dato: con 1 devuelve siempre 1; con 0 calcula la distancia en
 * casillas hasta (destino_x, destino_y) y, si cae en su fila, columna o diagonal
 * (margen de 8), devuelve 1 cuando la direccion dir es la de
 * g_direccion_signos[bits de direccion]. */
int Objeto_EstaAlineado(Objeto *o, int flag)
{
    int m;
    int tx;
    int ty;
    int dx;
    int dy;
    int d;
    int dir;
    int ey;

    if (flag != 0) {
        m = o->ataque2_dato;
    } else {
        m = o->ataque_dato;
    }
    if (m == 1) {
        return 1;
    }
    if (m == 0 && o->dir != DIR_NINGUNA && o->con_destino != 0) {
        tx = o->destino_x >> 5;
        ty = o->destino_y >> 5;
        dx = abs(o->x - tx);
        dy = abs(o->y - ty);
        if (dx < 8 || dy < 8 || abs(dx - dy) < 8) {
            dir = o->dir;
            tx -= o->px >> 21;
            ey = ty - (o->py >> 21);
            d = 0;
            if (tx < 0) {
                d = LADO_IZQUIERDA;
            } else if (tx > 0) {
                d = LADO_DERECHA;
            }
            if (ey < 0) {
                d += LADO_ARRIBA;
            } else if (ey > 0) {
                d += LADO_ABAJO;
            }
            if (dir == g_direccion_signos[d]) {
                return 1;
            }
        }
    }
    return 0;
}

/* 0x8002FEBC: devuelve 1 si o->creados es menor que ataque2_dato (si segundo) o que
 * ataque_dato (si no). */
int Objeto_PuedeCrear(Objeto *o, int segundo)
{
    unsigned char v;
    int r;

    if (segundo) {
        v = o->ataque2_dato;
    } else {
        v = o->ataque_dato;
    }
    r = o->creados < v;
    if (r) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

/* 0x8002FEF4: 1 si el punto a alcance pasos en la direccion dir (g_paso_x,
 * g_paso_y) desde la posicion en pixeles del objeto queda a menos de 3
 * pixeles de (destino_x, destino_y) en x y en y. */
int Objeto_AlcanzaDestino(Objeto *o)
{
    int dx = o->alcance * g_paso_x[o->dir];
    int dy = o->alcance * g_paso_y[o->dir];
    int x = (o->px >> 16) + dx;
    int y = (o->py >> 16) + dy;

    if (abs(x - o->destino_x) < 3 && abs(y - o->destino_y) < 3) {
        return 1;
    }
    return 0;
}

/* 0x8002FF88: si el objeto o tiene con_destino y no esta ya en OBJETO_ATACA u OBJETO_ATACA2, lo
 * pasa al estado a1 + 1 (anim = a1: ANIM_ATACA o ANIM_ATACA2) y arranca las cuentas de lo que
 * espera antes y despues de atacar (prepara y reposa). */
void Objeto_EmpiezaAtaque(Objeto *o, int a1)
{
    if (o->estado == OBJETO_ATACA || o->estado == OBJETO_ATACA2 || o->con_destino == 0) {
        return;
    }
    o->estado = a1 + 1;
    o->anim = a1;
    o->paso = 0;
    o->cuadro_nuevo = 1;
    if (o->prepara != 0 && o->preparado == 0) {
        o->prepara_cuenta = o->prepara;
        o->preparado = 1;
    }
    if (o->reposa != 0) {
        o->reposa_cuenta = o->reposa;
    }
}

/* 0x80030008: el objeto o golpea en las n x n casillas de su alrededor (g_ocupacion). A Kain
 * (NUMERO_KAIN), si Objeto_TocaAKain dice que le alcanza y el no tiene empuje > 0, FORMA_NIEBLA ni
 * g_parpadeo: Kain_RecibeGolpe(o, 0). Con g_hate, tambien a los demas (menos a el mismo, a los que
 * caen, OBJETO_CAE, y a los de BANDERA_TRAMPA): Objeto_QuitaVida y, si o->espera_cuenta es 0,
 * Sonido_TocaGolpeObjeto. */
void Objeto_GolpeaAlrededor(Objeto *o, int n)
{
    Objeto *p;
    int x;
    int y;
    int i;
    int j;
    int v;

    x = o->x - (n >> 1);
    y = o->y - (n >> 1);
    for (j = 0; j < n; j++) {
        for (i = 0; i < n; i++) {
            v = g_ocupacion[x + i][y + j];
            if (v == 0) {
                continue;
            }
            if (Objeto_TocaAKain(o) == 0) {
                if (g_hate == 0 || v == NUMERO_KAIN) {
                    continue;
                }
            }
            if (v == NUMERO_KAIN) {
                if (g_kain->empuje > 0 || g_kain->forma == FORMA_NIEBLA || g_parpadeo != 0) {
                    continue;
                }
                Kain_RecibeGolpe(o, 0);
                continue;
            }
            if (g_hate == 0 || v == o->numero) {
                continue;
            }
            p = &g_mapa.objetos[v - 1];
            if (p->estado == OBJETO_CAE || (p->banderas & BANDERA_TRAMPA)) {
                continue;
            }
            Objeto_QuitaVida(o->fuerza, p);
            if (o->espera_cuenta == 0) {
                Sonido_TocaGolpeObjeto(o);
            }
        }
    }
}

/* 0x800301FC: mira lo que un objeto tiene delante. Recorre `n` filas en su direccion (dir) y en
 * cada una tres casillas (giros 0, 1 y 6) de g_ocupacion. Si esta Kain (NUMERO_KAIN; no vale con
 * empuje > 0, con FORMA_NIEBLA ni con g_parpadeo), y Objeto_TocaAKain lo da por bueno, llama a
 * Kain_RecibeGolpe. Si hay otro objeto (nunca el mismo, numero, ni uno en OBJETO_CAE o con
 * BANDERA_TRAMPA) llama a Objeto_QuitaVida con su fuerza, y a Sonido_TocaGolpeObjeto si
 * espera_cuenta es 0. Con g_batalla distinto de 0 se salta los que tienen el mismo bando; con 0,
 * solo mira a otros objetos si g_hate no es 0. */
void Objeto_GolpeaDelante(Objeto *o, int n)
{
    unsigned char dir = o->dir;
    int x = o->x;
    int y = o->y;
    long giro[3] = { 0, 1, 6 };
    Objeto *p;
    int k;
    int j;
    int v;
    int nx;
    int ny;

    for (k = 0; k < n; k++) {
        for (j = 0; j < 3; j++, dir = (dir + giro[j]) & 7) {
            nx = x + g_paso_x[dir];
            ny = y + g_paso_y[dir];
            v = g_ocupacion[nx][ny];
            if (v != 0) {
                if (v == NUMERO_KAIN) {
                    if (g_kain->empuje <= 0 && g_kain->forma != FORMA_NIEBLA && g_parpadeo == 0) {
                        if (Objeto_TocaAKain(o) != 0) {
                            Kain_RecibeGolpe(o, 0);
                        }
                    }
                } else if (g_batalla != 0) {
                    if (v != o->numero) {
                        p = &g_mapa.objetos[v - 1];
                        if (p->estado != OBJETO_CAE && o->bando != p->bando && !(p->banderas & BANDERA_TRAMPA)) {
                            Objeto_QuitaVida(o->fuerza, p);
                            if (o->espera_cuenta == 0) {
                                Sonido_TocaGolpeObjeto(o);
                            }
                        }
                    }
                } else if (g_hate != 0 && v != o->numero) {
                    p = &g_mapa.objetos[v - 1];
                    if (p->estado != OBJETO_CAE && !(p->banderas & BANDERA_TRAMPA)) {
                        Objeto_QuitaVida(o->fuerza, p);
                        if (o->espera_cuenta == 0) {
                            Sonido_TocaGolpeObjeto(o);
                        }
                    }
                }
            }
        }
        dir = o->dir;
        x += g_paso_x[dir];
        y += g_paso_y[dir];
    }
}
