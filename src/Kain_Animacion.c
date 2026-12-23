/* 0x80037464-0x80039510: la animacion de Kain y su paso a otro cuerpo. */
#include "funciones.h"

unsigned char g_kain_lista_empujado[2][2] = { { 1 }, { 1 } }; /* orden de los cuadros de Kain cuando lo empujan, uno
                                                               * solo */
unsigned char g_kain_lista_quieto[2][2] = { { 1 }, { 1 } }; /* orden de los cuadros de Kain quieto, uno solo */
long g_disparo_paso = 0; /* paso de Kain en el que salio el ultimo disparo de los cuerpos 36 y 37, para no repetirlo */

/* Pone a Kain otra hoja de cuadros, si no la tiene ya. */
#define FICHAS(F, P) \
    if (g_kain->fichas != (F)) { \
        g_kain->fichas = (F); \
        g_kain->pixeles = (P); \
    }
/* Cuadro de la secuencia accion (Kain_CalculaCuadros) en la que va por el paso. */
#define CUADRO() \
    n = g_kain_primero[g_kain->anim][g_kain->accion]; \
    g_kain->cuadro = g_kain_orden[g_kain->accion][g_kain->paso] + n - 1
/* Paso siguiente de una secuencia de N. */
#define AVANZA(N) \
    m = (N); \
    g_kain->paso++; \
    g_kain->paso %= m

/* 0x80037464: avanza la animacion de Kain: el cuadro sale de g_hachas_cuadros
 * (fila anim, columna paso) menos 2, y paso pasa al siguiente modulo 104.
 * Despues llama a Kain_DaPaso con Mando_Direccion(g_botones). */
inline void Kain_AnimaHachas(void)
{
    unsigned char dir;

    g_kain->cuadro = g_hachas_cuadros[g_kain->anim][g_kain->paso] - 2;
    g_kain->paso++;
    g_kain->paso %= 104;
    dir = Mando_Direccion(g_botones);
    Kain_DaPaso(dir);
}

/* 0x8003751C: avanza un cuadro la animacion de Kain (cuadro y paso) segun lo que hace (estado); con
 * espera_cuenta no hace nada, salvo si lo empujan (empuje) o si salta (KAIN_HECHIZO con
 * FORMA_LOBO). Al acabar la secuencia vuelve a KAIN_ANDA.
 * - FORMA_POSEIDO: en KAIN_EMPUJADO lo empujan (Kain_DaPaso); en los demas, con cuerpo_lanza y sin
 *   ya_lanzo, en el cuadro justo de cada hechizo (tipo_efecto) lanza su proyectil
 *   (Efecto_LanzaPoseido; el 34, uno en cada una de las 8 direcciones).
 * - Las demas: KAIN_AGARRA, agarra a agarrado y desde el paso 15 lo golpea (Objeto_RecibeAtaque);
 *   KAIN_GOLPEA, golpe del combo golpe (el 5 anda); KAIN_HECHIZO, con FORMA_LOBO, el avance de
 *   Kain_AvanzaSolo; KAIN_EMPUJADO, lo empujan; KAIN_MUERE, muere (voz 0x137 en el paso 3) y pasa a
 *   KAIN_MUERTO, que ya no se mueve. */
void Kain_Anima(void)
{
    int i;
    int n;
    int m;
    Objeto *o;

    if (g_kain->espera_cuenta != 0 && !(g_kain->estado == KAIN_HECHIZO && g_kain->forma == FORMA_LOBO)
        && g_kain->empuje <= 0) {
        return;
    }
    if (g_kain->forma == FORMA_POSEIDO) {
        if (g_kain_pasos[g_kain->accion] == 0) {
            g_kain->estado = KAIN_ANDA;
            g_kain->accion = ACCION_ANDA;
            g_kain->paso = 0;
        }
        switch (g_kain->estado) {
        case KAIN_ANDA:
            g_kain->accion = ACCION_ANDA;
            FICHAS(g_kain_fichas, g_bufer_pixeles)
            CUADRO();
            AVANZA(g_kain_pasos[g_kain->accion]);
            g_kain->empuje = 0;
            break;
        case KAIN_EMPUJADO:
            CUADRO();
            if (g_kain->empuje > 0) {
                Kain_DaPaso(g_kain->dir_empuje);
                g_kain->empuje--;
            } else {
                g_kain->accion = ACCION_ANDA;
                g_kain->estado = KAIN_ANDA;
            }
            break;
        case KAIN_GOLPEA:
        default:
            FICHAS(g_kain_fichas, g_bufer_pixeles)
            CUADRO();
            AVANZA(g_kain_pasos[g_kain->accion]);
            if (g_kain->cuerpo_lanza != 0 && g_kain->ya_lanzo == 0) {
                if (g_kain->tipo_efecto == PROYECTIL_TENTACULOS && g_kain->cuadro == g_kain->anim * 27 + 18) {
                    Efecto_LanzaPoseido(0);
                } else if (g_kain->tipo_efecto == PROYECTIL_CUCHILLO_BLANCO
                           && g_kain->cuadro == g_kain->anim * 29 + 22) {
                    Efecto_LanzaPoseido(0);
                } else if (g_kain->tipo_efecto == PROYECTIL_CUCHILLO_MORADO
                           && g_kain->cuadro == g_kain->anim * 29 + 22) {
                    Efecto_LanzaPoseido(0);
                } else if (g_kain->tipo_efecto == PROYECTIL_ESPECTRO_NARANJA
                           && g_kain->cuadro == g_kain->anim * 28 + 18) {
                    Efecto_LanzaPoseido(0);
                } else if (g_kain->tipo_efecto == PROYECTIL_DEMONIO_GRIS && g_kain->cuadro == g_kain->anim * 38 + 15) {
                    Efecto_LanzaPoseido(0);
                } else if (g_kain->tipo_efecto == PROYECTIL_ESPECTRO && g_kain->cuadro == g_kain->anim * 45 + 19) {
                    Efecto_LanzaPoseido(0);
                } else if (g_kain->tipo_efecto == PROYECTIL_PUA && g_kain->cuadro == g_kain->anim * 20 + 17) {
                    for (i = 0; i < 8; i++) {
                        Efecto_LanzaPoseido(i);
                    }
                } else if (g_kain->tipo_efecto == PROYECTIL_SANGRE && g_kain->cuadro == g_kain->anim * 31 + 21) {
                    Efecto_LanzaPoseido(0);
                } else if (g_kain->tipo_efecto == PROYECTIL_MUNECO && g_kain->cuadro == g_kain->anim * 28 + 18) {
                    Efecto_LanzaPoseido(0);
                } else if (g_kain->tipo_efecto == PROYECTIL_CUCHILLO_ROJO && g_kain->cuadro == g_kain->anim * 29 + 23
                           && g_kain->paso != g_disparo_paso) {
                    g_disparo_paso = g_kain->paso;
                    Efecto_LanzaPoseido(0);
                    g_kain->ya_lanzo = 0;
                } else if (g_kain->tipo_efecto == PROYECTIL_CUCHILLO_MARRON && g_kain->cuadro == g_kain->anim * 29 + 22
                           && g_kain->paso != g_disparo_paso) {
                    g_disparo_paso = g_kain->paso;
                    Efecto_LanzaPoseido(0);
                    g_kain->ya_lanzo = 0;
                }
            }
            if (g_kain->paso == 0) {
                g_kain->estado = KAIN_ANDA;
            }
            break;
        }
    } else {
        switch (g_kain->estado) {
        case KAIN_ANDA:
            g_kain->accion = ACCION_ANDA;
            FICHAS(g_kain_fichas, g_bufer_pixeles)
            CUADRO();
            AVANZA(g_kain_pasos[g_kain->accion]);
            g_kain->golpe = 0;
            g_kain->empuje = 0;
            g_hachas_cuenta = 0;
            return;
        case KAIN_AGARRA:
            FICHAS(g_kain_fichas, g_bufer_pixeles)
            if (g_kain->paso >= 15 || g_kain->forma == FORMA_LOBO) {
                o = g_kain->agarrado;
                if (o->estado < OBJETO_CAE) {
                    if (o->efecto != CUERPO_ENTERO) {
                        break;
                    }
                    Objeto_RecibeAtaque(o, CUERPO_BEBIDO, 150, 5);
                }
                if (g_kain->agarrado->efecto == CUERPO_ENTERO) {
                    if (g_kain->forma != FORMA_LOBO) {
                        CUADRO();
                        AVANZA(g_kain_pasos[g_kain->accion]);
                    }
                    if (g_kain->paso == 0 || g_kain->forma == FORMA_LOBO) {
                        g_kain->estado = KAIN_ANDA;
                    }
                }
            } else {
                CUADRO();
                AVANZA(g_kain_pasos[g_kain->accion]);
                if (g_kain->paso == 0) {
                    g_kain->estado = KAIN_ANDA;
                }
            }
            break;
        case KAIN_GOLPEA:
            FICHAS(g_kain_fichas, g_bufer_pixeles)
            if (g_kain->golpe < 5) {
                n = g_kain_primero[g_kain->anim][ACCION_GOLPEA];
                g_kain->cuadro = g_golpes_cuadros[g_kain->forma][g_kain->golpe][g_kain->paso] + n - 1;
                AVANZA(g_golpes_pasos[g_kain->forma][g_kain->golpe]);
            } else {
                Kain_AnimaHachas();
            }
            if (g_kain->paso == 0) {
                g_kain->estado = KAIN_ANDA;
                g_kain->golpe = 0;
            }
            return;
        case KAIN_HECHIZO:
            if (g_kain->forma == FORMA_LOBO) {
                n = g_kain_primero[g_kain->anim][ACCION_HECHIZO];
                g_kain->cuadro = g_golpes_cuadros[FORMA_LOBO][1][g_kain->paso] + n - 1;
                if (g_kain->paso == 16 && g_kain->golpe != 2) {
                    if (Kain_AvanzaSolo()) {
                        g_kain->golpe = 2;
                    }
                } else {
                    if (g_kain->golpe == 2 && g_kain->paso < 28) {
                        Kain_AvanzaSolo();
                    }
                    AVANZA(g_golpes_pasos[g_kain->forma][1]);
                    if (g_kain->paso == 0) {
                        g_kain->golpe = 0;
                        g_kain->estado = KAIN_ANDA;
                        g_kain->entra_casilla = 1;
                    }
                }
            } else {
                FICHAS(g_forma_fichas, g_forma_pixeles)
                n = g_conjuro_primero[g_kain->tipo_hechizo][g_kain->anim];
                g_kain->cuadro = g_conjuro_cuadros[g_kain->tipo_hechizo][g_kain->paso] + n - 1;
                AVANZA(g_conjuro_pasos[g_kain->tipo_hechizo]);
                if (g_kain->paso == 0) {
                    g_kain->estado = KAIN_ANDA;
                }
            }
            break;
        case KAIN_EMPUJADO:
            FICHAS(g_kain_fichas, g_bufer_pixeles)
            CUADRO();
            if (g_kain->empuje > 0) {
                Kain_DaPaso(g_kain->dir_empuje);
                g_kain->empuje--;
            } else {
                g_kain->estado = KAIN_ANDA;
                g_kain->accion = ACCION_GOLPEA;
            }
            break;
        case KAIN_MUERE:
            FICHAS(g_kain_fichas, g_bufer_pixeles)
            n = g_kain_primero[DIR_ABAJO][g_kain->accion];
            g_kain->cuadro = g_kain_orden[g_kain->accion][g_kain->paso] + n - 1;
            AVANZA(g_kain_pasos[g_kain->accion]);
            g_kain->golpe = 0;
            if (g_kain->paso == 0) {
                g_kain->estado = KAIN_MUERTO;
            }
            if (g_kain->paso == 3) {
                Voz_Encola(0x137);
            }
            break;
        case KAIN_MUERTO:
            FICHAS(g_kain_fichas, g_bufer_pixeles)
            break;
        default:
            FICHAS(g_kain_fichas, g_bufer_pixeles)
            CUADRO();
            AVANZA(g_kain_pasos[g_kain->accion]);
            g_kain->golpe = 0;
            if (g_kain->paso == 0) {
                g_kain->estado = KAIN_ANDA;
            }
            break;
        }
        g_hachas_cuenta = 0;
    }
}

/* 0x800386A0: avanza la animacion de transformacion de Kain (KAIN_A_LOBO a KAIN_A_DISFRAZ hacia
 * delante, KAIN_DE_LOBO a KAIN_DE_DISFRAZ al reves) con los cuadros de g_cambio_cuadros. Al
 * terminar pone la forma nueva (forma) y sus fichas, y avisa a la musica y a las teclas de
 * g_vuelo_pilares y g_vuelo_mapa5. */
void Kain_AnimaCambio(void)
{
    unsigned char vuelve;
    int t;
    int n;
    unsigned char u;

    vuelve = 0;
    if (g_kain->estado >= KAIN_DE_LOBO) {
        t = g_kain->estado - KAIN_DE_LOBO + 1;
    } else {
        t = g_kain->estado - KAIN_A_LOBO + 1;
    }
    n = g_cambio_pasos[t];
    u = t;
    if (g_kain->espera_cuenta != 0) {
        return;
    }
    if (g_kain->estado == KAIN_A_LOBO || g_kain->estado == KAIN_A_NIEBLA ||
        g_kain->estado == KAIN_A_MURCIELAGO || g_kain->estado == KAIN_A_DISFRAZ) {
        g_kain->cuadro = g_cambio_cuadros[u][g_kain->paso] - 1;
    } else {
        g_kain->cuadro = g_cambio_cuadros[u][n - 1 - g_kain->paso] - 1;
    }
    g_kain->paso++;
    g_kain->paso %= n;
    if (g_kain->paso != 0) {
        return;
    }
    g_kain->anim = g_forma_anim;
    g_kain->dir = g_forma_dir;
    if (g_kain->forma >= FORMA_LOBO) {
        if (g_kain->forma == FORMA_MURCIELAGO) {
            vuelve = 1;
        }
        g_kain->forma = g_forma_antes;
        g_kain->armadura = g_armadura_antes;
        if (g_kain->armadura == ARMADURA_ESPECTRAL) {
            g_armadura_espectral = 1;
        }
    } else {
        switch (g_kain->estado) {
        case KAIN_A_NIEBLA:
            g_kain->forma = FORMA_NIEBLA;
            break;
        case KAIN_A_MURCIELAGO:
            Sonido_TocaEn(SONIDO_BATS, 0x400, g_kain->x, g_kain->y);
            g_kain->forma = FORMA_MURCIELAGO;
            g_volando = 1;
            g_kain->estado = KAIN_ANDA;
            break;
        case KAIN_A_LOBO:
            g_kain->forma = FORMA_LOBO;
            break;
        case KAIN_A_DISFRAZ:
            g_kain->forma = FORMA_DISFRAZ;
            break;
        }
    }
    if (g_kain->forma != FORMA_MURCIELAGO) {
        g_kain->fichas = g_kain_fichas;
        g_kain->pixeles = g_bufer_pixeles;
        g_kain->estado = KAIN_ANDA;
        g_carga_animada = 0;
        Sprite_CargaKain();
        if (g_kain->forma != FORMA_HACHA && g_kain->forma != FORMA_ESPADA_ALMAS && g_kain->forma < FORMA_LOBO) {
            Sprite_LeeConjuro(g_kain->tipo_hechizo);
        }
        Kain_Anima();
        if (g_vuelo_forzado == 0) {
            g_kain_bits = 4;
        }
        if (g_audio_activo != 0) {
            if (vuelve) {
                g_mando_bloqueado = 0;
            } else {
                Audio_Reanuda();
            }
        }
    }
    if (g_hechizo >= 0) {
        Marcador_DibujaElegido();
    }
    if (g_vuelo_pilares == 2) {
        g_vuelo_pilares = 1;
        g_vuelo_forzado = 0;
        g_kain->paso = 1;
        g_kain->forma = FORMA_ESPADA;
        Kain_CambiaForma(FORMA_MURCIELAGO);
    } else if (g_vuelo_mapa5 == 2) {
        g_vuelo_mapa5 = 1;
        g_vuelo_forzado = 0;
        g_kain->paso = 1;
        g_kain->forma = FORMA_ESPADA;
        Kain_CambiaForma(FORMA_MURCIELAGO);
    }
}

/* 0x80038A5C: rellena una fila con los datos de la plantilla n: por cada
 * uno de sus 9 numeros (g_tipos_animaciones), los cuadros que tiene
 * (g_personajes_pasos) y donde empieza su lista (g_personajes_orden). Despues
 * suma los cuadros de las partes para saber en que cuadro del sprite empieza
 * cada una (g_personajes_primero: 5 grupos de 6 y tres mas al final). Las
 * plantillas 99 a 113 no siguen la cuenta: usan los valores fijos 1, 1, 1, 1, 1
 * y 2. */
void Objeto_CalculaCuadros(int n, int fila)
{
    int i;
    int j;
    int s;

    for (i = 0; i < 9; i++) {
        g_personajes_pasos[fila][i] = g_animaciones[i + 9][g_tipos_animaciones[n][i]];
        g_personajes_orden[fila][i] = g_tipos_animaciones[n][i] * g_listas_bytes[i] + g_listas[i];
    }
    if (n < 99 || n > 113) {
        for (i = 0, s = 0; i < 5; i++) {
            for (j = 0; j < 6; j++) {
                g_personajes_primero[fila][i][j] = s;
                s += g_animaciones[j][g_tipos_animaciones[n][j]];
            }
        }
    } else {
        for (i = 0; i < 5; i++) {
            g_personajes_primero[fila][i][ANIM_ANDA] = 1;
            g_personajes_primero[fila][i][ANIM_ATACA] = 1;
            g_personajes_primero[fila][i][ANIM_ATACA2] = 1;
            g_personajes_primero[fila][i][ANIM_ATACA3] = 1;
            g_personajes_primero[fila][i][ANIM_QUIETO] = 1;
            g_personajes_primero[fila][i][ANIM_EMPUJADO] = 2;
        }
        s = 2;
    }
    g_personajes_primero[fila][DIR_ABAJO][ANIM_SITIO] = s;
    s += g_animaciones[6][g_tipos_animaciones[n][ANIM_SITIO]];
    g_personajes_primero[fila][DIR_ABAJO][ANIM_ATURDIDO] = s;
    s += g_animaciones[7][g_tipos_animaciones[n][ANIM_ATURDIDO]];
    g_personajes_primero[fila][DIR_ABAJO][ANIM_CAE] = s;
}

/* 0x80038CB0: con los 10 niveles del hechizo actual de Kain
 * (g_formas_animaciones [forma]) rellena g_kain_pasos (de g_kain_anim_pasos) y
 * g_kain_orden (nivel * g_kain_listas_bytes + g_kain_listas), y en
 * g_kain_primero las sumas acumuladas de g_kain_anim_cuadros para los 7
 * primeros (5 veces), dejando el total en g_kain_primero[4][7] y el total mas
 * g_animaciones[4] en g_kain_primero[4][8]. */
void Kain_CalculaCuadros(void)
{
    int i;
    int j;
    int t;

    for (i = 0; i < 10; i++) {
        g_kain_pasos[i] = g_kain_anim_pasos[i][g_formas_animaciones[g_kain->forma][i]];
        g_kain_orden[i] = g_formas_animaciones[g_kain->forma][i] * g_kain_listas_bytes[i] + g_kain_listas[i];
    }
    for (i = 0, t = 0; i < 5; i++) {
        for (j = 0; j < 7; j++) {
            g_kain_primero[i][j] = t;
            t += g_kain_anim_cuadros[j][g_formas_animaciones[g_kain->forma][j]];
        }
    }
    g_kain_primero[DIR_ABAJO][7] = t;
    t += g_animaciones[4][g_formas_animaciones[g_kain->forma][7]];
    g_kain_primero[DIR_ABAJO][ACCION_MUERE] = t;
}

/* 0x80038E58: Kain pasa a ser el objeto o (FORMA_POSEIDO; con doble, con el doble de vida y de
 * fuerza). Guarda a Kain (mapa, seccion, posicion, vida, arma y cuentas; Kain_VuelveASuCuerpo lo
 * restaura), lo mueve al sitio de o y le copia direccion, vida de su plantilla, cuadro y cuentas.
 * Si o dispara (BANDERA_LANZA), los datos de su proyectil pasan a la entrada 10 de g_hechizo_datos
 * y su casilla de dibujo depende del tipo. Por ultimo copia sus dos paletas en la VRAM (MoveImage a
 * (0x300, 0xD0) y (0x300, 0xD1)) y las marcas, fichas y pixeles de su sprite a los de Kain. La usan
 * Hechizo_PoseeDoble y Hechizo_PoseeObjeto. */
void Kain_EntraEnObjeto(Objeto *o, int doble)
{
    RECT r;
    unsigned char t[9] = { 0, 1, 2, 3, 4, 3, 2, 1, 0 };
    int tam;
    Hechizo *h;

    tam = g_plantillas_bytes[o->plantilla];
    g_cuerpo_px = g_kain->px;
    g_cuerpo_py = g_kain->py;
    g_cuerpo_seccion = g_seccion;
    g_cuerpo_mapa = g_num_mapa;
    g_cuerpo_vida = g_kain->vida;
    g_cuerpo_forma = g_kain->forma;
    g_cuerpo_velocidad = g_kain->velocidad;
    g_cuerpo_espera_paso = g_kain->espera;
    g_cuerpo_lento = g_kain->lento;
    g_cuerpo_espera_cuenta = g_kain->espera_cuenta;
    Kain_PoneEnPunto(o->px, o->py);
    g_kain->forma = FORMA_POSEIDO;
    g_kain->anim = t[(o->dir_golpe + 4) & 7];
    g_kain->dir = (o->dir_golpe + 4) & 7;
    g_kain->vida = g_mapa.plantillas[o->plantilla].vida;
    g_kain->dano = o->fuerza;
    g_kain->cuadro = o->cuadro;
    g_kain->paso = o->paso;
    g_kain->espera = o->espera;
    g_kain->lento = o->lento;
    g_kain->espera_cuenta = o->espera_cuenta;
    g_kain->estado = KAIN_ANDA;
    g_kain->accion = ACCION_ANDA;
    g_efecto_kain->estado = MARCHA_NO;
    g_efecto_kain->paso = 0;
    g_efecto_kain->cuadro = -1;
    g_beguile = 0;
    g_repel = 0;
    if (g_enerbank != 0) {
        g_enerbank = 0;
        g_kain->energia = 0;
    }
    if (o->velocidad_caza != 0) {
        g_kain->velocidad = o->velocidad_caza;
    } else {
        g_kain->velocidad = 0x21C;
    }
    Efecto_QuitaDeKain();
    if (o->banderas & BANDERA_LANZA) {
        h = &g_hechizo_datos[10];
        h->velocidad = o->disparo_velocidad;
        h->acel_x = o->disparo_acel_x;
        h->acel_y = o->disparo_acel_y;
        h->busca = o->disparo_busca;
        h->duracion = o->disparo_duracion;
        h->persigue = o->disparo_persigue;
        if (o->ataque == ATAQUE_DISPARA) {
            h->dano = o->fuerza;
        } else {
            h->dano = o->fuerza2;
        }
        h->banderas = o->disparo_banderas;
        if (doble != 0) {
            h->banderas |= PEGA_ENERGIA;
        }
        g_kain->cuerpo_lanza = 1;
        g_cuerpo_tipo_efecto = g_kain->tipo_efecto;
        switch (o->tipo) {
        case PERSONAJE_TENTACULOS:
            g_kain->tipo_efecto = PROYECTIL_TENTACULOS;
            break;
        case PERSONAJE_CUCHILLOS_BLANCO:
            g_kain->tipo_efecto = PROYECTIL_CUCHILLO_BLANCO;
            break;
        case PERSONAJE_CUCHILLOS_MORADO:
            g_kain->tipo_efecto = PROYECTIL_CUCHILLO_MORADO;
            break;
        case PERSONAJE_ESPECTRO_NARANJA:
            g_kain->tipo_efecto = PROYECTIL_ESPECTRO_NARANJA;
            break;
        case PERSONAJE_DEMONIO_GRIS:
            g_kain->tipo_efecto = PROYECTIL_DEMONIO_GRIS;
            break;
        case PERSONAJE_ESPECTRO_MORADO:
            g_kain->tipo_efecto = PROYECTIL_ESPECTRO;
            break;
        case PERSONAJE_ESPECTRO_GRIS:
            g_kain->tipo_efecto = PROYECTIL_ESPECTRO;
            break;
        case PERSONAJE_LANZASANGRE:
            g_kain->tipo_efecto = PROYECTIL_SANGRE;
            break;
        case PERSONAJE_PUAS:
            g_kain->tipo_efecto = PROYECTIL_PUA;
            break;
        case PERSONAJE_MUNECO_DISPARA:
            g_kain->tipo_efecto = PROYECTIL_MUNECO;
            break;
        case PERSONAJE_CUCHILLOS_ROJO:
            g_kain->tipo_efecto = PROYECTIL_CUCHILLO_ROJO;
            break;
        case PERSONAJE_CUCHILLOS_MARRON:
            g_kain->tipo_efecto = PROYECTIL_CUCHILLO_MARRON;
            break;
        }
    }
    if (doble != 0) {
        g_kain->dano <<= 1;
        g_kain->vida <<= 1;
    }
    r.x = (g_hechizo == HECHIZO_SPWRACK) << 8;
    r.y = o->plantilla + 0xF0;
    r.w = 0x100;
    r.h = 1;
    MoveImage(&r, 0x300, 0xD0);
    r.x = 0x100;
    r.y = o->plantilla + 0xF0;
    r.w = 0x100;
    r.h = 1;
    MoveImage(&r, 0x300, 0xD1);
    memcpy(g_kain_marcas, g_personajes_sprite[o->plantilla].marcas, 0x200);
    memcpy(g_kain_fichas, g_personajes_sprite[o->plantilla].fichas, 500 * sizeof(FichaCuadro));
    memcpy(g_bufer_pixeles, g_personajes_sprite[o->plantilla].pixeles, tam);
    g_kain->fichas = g_kain_fichas;
    g_kain->pixeles = g_bufer_pixeles;
    Kain_CalculaCuadrosAjenos(g_mapa.personajes[o->plantilla]);
    g_cuerpo_cuadros = g_plantillas_cuadros[o->plantilla];
    g_cuerpo_banderas = o->banderas;
    g_cuerpo_bit = o->bit;
    Marcador_DibujaElegido();
    g_cuerpo_tipo = o->tipo;
}
