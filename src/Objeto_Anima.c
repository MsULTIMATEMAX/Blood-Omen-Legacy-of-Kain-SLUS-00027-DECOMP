#include "funciones.h"

/* 0x80036CC4: un paso de la animacion del objeto o. Su cuadro sale de
 * g_personajes_primero (principio de la serie, por ficha plantilla, direccion
 * dir_anim y serie anim) mas g_personajes_orden (cuadro del paso) menos 1.
 * - Parado (con particulas, efecto de 2 o mas, y estado menor que OBJETO_SITIO, o con empuje mayor
 *   que 0): solo pone el cuadro y, con CUERPO_ENTERO o vida, llama a Objeto_DaPaso.
 * - Cada espera + 1 llamadas (cuenta espera_cuenta) avanza paso, que da la vuelta en el numero de
 *   cuadros g_personajes_pasos; al volver a 0 suena (Sonido_TocaTorch, Sonido_TocaSnor o
 *   Sonido_TocaArmaObjeto, segun clase y el tipo) y acaba el estado (OBJETO_ANDA). Con levanta,
 *   paso va hacia atras y al llegar a 0 repone velocidad, velocidad_paseo y velocidad_caza de la
 *   plantilla g_mapa.plantillas.
 * - Casos por tipo: los zombis, el altar (golpe con Kain_CreaDoble en el cuadro 29) y Nupraptor (14
 *   cuadros mas alla).
 * Al final, el paso propio de Elzevir y su ayudante 0xA8, Bane, Malek y William segun g_jefe. */
void Objeto_Anima(Objeto *o)
{
    int n;
    int t;
    int v;
    int a;

    if ((o->efecto >= 2 && o->estado < OBJETO_SITIO) || o->empuje > 0) {
        if (o->efecto != CUERPO_DESPELLEJADO) {
            Objeto_PoneEmpujado(o);
        }
        a = g_personajes_primero[o->plantilla][o->dir_anim][o->anim];
        o->cuadro = a + g_personajes_orden[o->plantilla][o->anim][o->paso] - 1;
        if (o->efecto == CUERPO_ENTERO || o->vida > 0) {
            Objeto_DaPaso(o);
        }
    } else if (o->espera_cuenta == 0) {
        o->espera_cuenta = o->espera;
        if (o->estado == OBJETO_ANDA) {
            o->anim = ANIM_ANDA;
        }
        if (o->se_mueve != 0) {
            v = o->cuadro;
            a = g_personajes_primero[o->plantilla][o->dir_anim][o->anim];
            o->cuadro = a + g_personajes_orden[o->plantilla][o->anim][o->paso] - 1;
            if (v != o->cuadro) {
                o->cuadro_nuevo = 1;
            }
            if (o->estado != OBJETO_FUERA && o->efecto < 2) {
                n = g_personajes_pasos[o->plantilla][o->anim];
                if (o->levanta == 0) {
                    if (o->prepara_cuenta != 0) {
                        o->paso = 1;
                    } else {
                        o->paso++;
                    }
                    if (n != 0) {
                        o->paso = o->paso % n;
                        if (o->paso == 0) {
                            if (o->clase == CLASE_TORCH) {
                                Sonido_TocaTorch(o);
                            } else if (o->clase == CLASE_SNOR) {
                                Sonido_TocaSnor(o);
                            }
                            if (o->banderas & BANDERA_TRAMPA) {
                                switch (o->tipo) {
                                case PERSONAJE_HACHA_ARRIBA:
                                case PERSONAJE_HOJA_POSTE:
                                case PERSONAJE_HACHA_ABAJO:
                                case PERSONAJE_HACHA_IZQUIERDA:
                                case PERSONAJE_HACHA_DERECHA:
                                case PERSONAJE_HACHA_ARRIBA2:
                                case PERSONAJE_HACHA_ABAJO2:
                                case PERSONAJE_HACHA_IZQUIERDA2:
                                case PERSONAJE_HACHA_DERECHA2:
                                    Sonido_TocaArmaObjeto(o, 0);
                                    break;
                                }
                            }
                        }
                    } else {
                        o->paso = 0;
                    }
                    if (o->paso == 0 && o->estado < OBJETO_ATURDIDO && o->fase == FASE_NINGUNA) {
                        if (o->reposa_cuenta != 0) {
                            if (n != 0) {
                                o->paso = n - 1;
                            } else {
                                o->paso = 0;
                            }
                        } else {
                            o->estado = OBJETO_ANDA;
                            o->banderas &= ~BANDERA_YA_DISPARO;
                        }
                    }
                } else {
                    o->levanta--;
                    if (o->levanta <= n) {
                        if (o->tipo == PERSONAJE_ZOMBI_GRIS && o->levanta == n) {
                            Sonido_TocaZombie(o->x, o->y);
                        }
                        o->paso--;
                        o->paso = o->paso % n;
                    }
                    if (o->paso == 0) {
                        o->velocidad = o->velocidad_paseo = g_mapa.plantillas[o->plantilla].velocidad_paseo;
                        o->velocidad_caza = g_mapa.plantillas[o->plantilla].velocidad_caza;
                        o->levanta = 0;
                        o->estado = OBJETO_ANDA;
                    }
                }
            }
        }
        switch (o->tipo) {
        case PERSONAJE_ZOMBI:
        case PERSONAJE_ZOMBI_GRIS:
            if (o->paso == 0 && (o->banderas & BANDERA_OCUPA)) {
                o->banderas |= BANDERA_LEVANTADO;
            }
            break;
        case PERSONAJE_ALTAR:
            if (o->estado == OBJETO_ATACA) {
                if (o->paso == 29) {
                    t = g_kain_cuadros;
                    g_kain_cuadros = g_cuerpo_cuadros;
                    Kain_CreaDoble();
                    g_kain_cuadros = t;
                    g_kain_oculto = 1;
                } else if (o->paso == 36) {
                    g_altar = ALTAR_ACABA;
                    g_altar_cuenta = 120;
                }
            } else if (o->estado == OBJETO_SITIO || o->estado == OBJETO_ANDA) {
                o->cuadro = 0;
                o->dir_anim = DIR_ARRIBA;
                o->anim = ANIM_ANDA;
                o->paso = 0;
            }
            break;
        case PERSONAJE_NUPRAPTOR:
            if (!(g_nupraptor_fase & 1) || g_nupraptor_fase >= 4) {
                o->cuadro += 14;
            }
            break;
        }
    } else {
        o->espera_cuenta--;
    }
    if (g_jefe != JEFE_NINGUNO) {
        if (g_jefe == JEFE_ELZEVIR && o->tipo == PERSONAJE_ELZEVIR && g_elzevir_muerto == 0) {
            Elzevir_Avanza(o);
        } else if (g_jefe == JEFE_ELZEVIR && o->tipo == PERSONAJE_OSITO) {
            Elzevir_AvanzaAyudante(o);
        } else if (g_jefe == JEFE_DEJOULE && o->tipo == PERSONAJE_BANE) {
            Bane_Avanza(o);
        } else if (g_jefe == JEFE_MALEK && o->tipo == PERSONAJE_MALEK && (g_malek_fase == 0 || g_malek_fase == 2)) {
            Malek_Avanza(o);
        } else if (g_jefe == JEFE_WILLIAM) {
            if (g_seccion == 21) {
                if (o->tipo == PERSONAJE_WILLIAM) {
                    William_AvisaCaida(o);
                }
            }
            if (g_seccion == 31) {
                William_Avanza(o);
            }
        }
    }
}
