#include "funciones.h"

long g_evento_contador0; /* evento de la BIOS para el contador 0 */

/* 0x80012FD0: el juego entero; main la llama y no vuelve. Prepara los graficos
 * (Juego_PreparaGraficos), el contador 0 y las imagenes fijas, y repite:
 * pantalla de inicio (Audio_Prepara y Juego_MuestraInicio) y partida, hasta que
 * g_fin_partida deja de ser 0. Cada vuelta de la partida:
 * - Kain_AtiendeMando mira el mando y Kain_Avanza da un paso a Kain y a los objetos;
 * - cada 600 vueltas (3000 con g_stoptime) avanza el reloj (Reloj_Avanza);
 * - rotan los colores de las texturas del mapa (Paleta_GiraTramo) y, cada 9 vueltas,
 *   los de Paleta_GiraFila220;
 * - cada 31 vueltas gasta o recupera energia (Kain_GastaEnergia) y resta 1 de vida por el
 *   paso del tiempo; con menos de 30 suena Sonido_TocaLatidoKain, cada vez mas agudo;
 * - la luz (Luz_AcercaAlFondo), el suelo (Mapa_DibujaBajas), lo alto
 *   (Mapa_DibujaAltas), lo que hay en el mapa (Escena_Dibuja) y las particulas
 *   (Particula_MueveTiempo);
 * - Audio_Atiende atiende el audio, y g_transicion_cuenta, la voz pendiente;
 * - sin vida, Kain_Muere; las transiciones, con Juego_HaceTransicion (la 14 y la 15 van
 *   antes de los creditos, Creditos_Muestra). */
void Juego_Ejecuta(void)
{
    short t1 = 8;
    short t2 = 30;
    short n = 20;
    short t3 = 20;
    short t4 = 2;
    short t5 = 2;
    int latido = 0;
    int reloj = 600;
    int i;
    unsigned int voz;
    int tipo;

    EnterCriticalSection();
    g_evento_contador0 = OpenEvent(RCntCNT0, EvSpINT, EvMdNOINTR, 0);
    EnableEvent(g_evento_contador0);
    SetRCnt(RCntCNT0, 2000, RCntMdINTR);
    ExitCriticalSection();
    Azar_LlenaTabla();
    g_bufer = g_bufer == g_buferes ? g_buferes + 1 : g_buferes;
    g_bufer = g_bufer == g_buferes ? g_buferes + 1 : g_buferes;
    g_poligono_libre = g_bufer->mapa.altas;
    Mapa_CalculaPaginas();
    Mapa_PoneValoresIniciales();
    Juego_CalculaPaginas();
    Juego_PreparaPoligonos();
    g_bufer = g_bufer == g_buferes ? g_buferes + 1 : g_buferes;
    g_bufer = g_bufer == g_buferes ? g_buferes + 1 : g_buferes;
    SetDispMask(1);
    Pantalla_PreparaBuferes();
    PutDrawEnv(&g_bufer->draw);
    PutDispEnv(&g_bufer->disp);
    Video_PoneExtra(EXTRA_ACTIVIS);
    Video_PoneExtra(EXTRA_LOGO);
    Video_PoneExtra(EXTRA_SKLOGO);
    Pantalla_MuestraFija(FIJA_CONCEPT);
    Sonido_CargaTodos();
    Pantalla_MuestraFija(FIJA_KAINLOG2);
    Imagen_Carga(&g_imagen_tim, "BIGSPELS.TIM", COLORES_8BITS, MEZCLA_MITAD, 0x300, 0, 0x80, 0xC8, 0x300, 0xDC);
    Imagen_Carga(&g_imagen_tim, "POWERUP.TIM", COLORES_8BITS, MEZCLA_MITAD, 0x3C0, 0, 0x80, 0xC8, 0x300, 0xD3);
    Pantalla_PreparaCarga();
    Inventario_Vacia();
    Inventario_PreparaRapida();
    Pantalla_PreparaMVP();
    Partida_PreparaPoligonos();
    Pantalla_PreparaVelo();
    Reloj_PoneTramo();
    Hechizo_PreparaBeguile();
    Marcador_PreparaSprites();
    Sprite_CargaGlobmiss();
    Pantalla_BorraBuferes();
    while (1) {
        Audio_Prepara();
        while (Juego_MuestraInicio() == 0) {
        }
        if (g_partida_cargada == 0) {
            Juego_HaceTransicion(VIDEO_ACT1);
        }
        while (g_fin_partida == 0) {
            Kain_AtiendeMando();
            if (--reloj == -1) {
                reloj = 600;
                if (g_stoptime != 0) {
                    reloj = 3000;
                }
                Reloj_Avanza();
                g_kain->cuartos_jugados++;
                if (g_mapa.interior == 0 && g_num_mapa != 70
                    && (g_num_mapa != 1 || (g_seccion != 70 && g_seccion != 71))) {
                    Voz_EncolaAviso(COMENTA_HORA);
                }
            }
            g_vueltas++;
            if (g_vueltas == 3601) {
                g_vueltas = 0;
            }
            Senal_AvanzaRelojes();
            for (i = 0; i < 8; i++) {
                if (g_giro_cuenta[i][0] != 0) {
                    g_giro_cuenta[i][0]--;
                    if (g_giro_cuenta[i][0] == 0) {
                        g_giro_cuenta[i][0] = g_mapa.giros[i][2];
                        Paleta_GiraTramo(i, 0);
                        if (g_fuente_secando != 0) {
                            if (g_fuente_secando % 5 == 0) {
                                Paleta_SecaPoco();
                            }
                            g_fuente_secando--;
                        }
                    }
                }
                if (g_giro_cuenta[i][1] != 0) {
                    g_giro_cuenta[i][1]--;
                    if (g_giro_cuenta[i][1] == 0) {
                        g_giro_cuenta[i][1] = g_mapa.giros[i][3];
                        Paleta_GiraTramo(i, 1);
                    }
                }
            }
            if (g_lluvia_hiere != 0 && g_kain->resiste_lluvia == 0) {
                g_kain->vida -= 2;
                Kain_CompruebaVida();
                Sonido_TocaHeridaKain();
            } else if (g_nieve_hiere != 0 && g_kain->resiste_nieve == 0) {
                g_kain->vida -= 2;
                Kain_CompruebaVida();
                g_nieve_hiere = 0;
                Sonido_TocaHeridaKain();
            }
            if (--t1 == -1) {
                Paleta_GiraFila220();
                t1 = 8;
                if (g_armadura_brillo != 0) {
                    g_armadura_brillo--;
                    if (g_armadura_brillo == 0) {
                        g_armadura_brillo = 8;
                    }
                }
            }
            if (--t2 == -1) {
                t2 = 30;
                if (--n == -1) {
                    n = 20;
                }
                if (g_kain->forma < FORMA_PROLOGO && g_kain->estado < KAIN_MUERTO) {
                    Kain_GastaEnergia(n);
                }
                if (g_muriendo == 0 && --t3 == -1) {
                    t3 = 20;
                    if (g_kain->forma < FORMA_PROLOGO) {
                        g_kain->vida--;
                        Kain_CompruebaVida();
                    }
                }
                if (--t4 == -1 && Mando_Direccion(g_botones) == DIR_NINGUNA) {
                    t4 = 2;
                    g_kain->entra_casilla = 1;
                }
            }
            if (g_kain->vida > 0 && g_kain->vida < 30 && g_kain->forma != FORMA_PROLOGO
                && g_kain->forma != FORMA_POSEIDO) {
                if (--latido < 0) {
                    Sonido_TocaLatidoKain();
                    latido = g_kain->vida * 4;
                    if (latido < 16) {
                        latido = 16;
                    }
                }
            }
            if (g_veneno != 0 && g_barra_veneno != -1) {
                Kain_SufreVeneno();
            }
            if (g_altar != ALTAR_NO) {
                if (g_altar == ALTAR_PISA) {
                    Kain_OfreceEnAltar();
                } else if (g_altar == ALTAR_ACABA) {
                    g_altar_cuenta--;
                    if (g_altar_cuenta == 0) {
                        g_kain_oculto = 0;
                        g_altar = ALTAR_NO;
                        g_kain->estado = KAIN_ANDA;
                        Kain_VuelveASuCuerpo();
                    }
                } else if (g_altar == ALTAR_HECHO) {
                    if (g_kain->casilla != CASILLA_ALTAR) {
                        g_altar = ALTAR_NO;
                        g_altar_cuenta = 0;
                    }
                }
            }
            if (g_velo_cuenta == 0 && g_kain->forma != FORMA_PROLOGO && g_kain->forma != FORMA_POSEIDO) {
                Marcador_Atiende();
            }
            g_bufer = g_bufer == g_buferes ? g_buferes + 1 : g_buferes;
            if (g_kain->vida > 0) {
                Juego_AtiendeBotones();
            }
            g_poligono_libre = g_bufer->mapa.altas;
            Luz_CuentaParpadeo();
            ClearOTagR(g_bufer->ot0, 0x204);
            ClearOTagR(g_bufer->ot1, 0x204);
            ClearOTagR(g_bufer->ot2, 0x204);
            for (i = 0; i < 30; i++) {
                ClearOTag(&g_bufer->ot_uno[i], 1);
            }
            Luz_AcercaAlFondo();
            Luz_IluminaCercanas();
            Mapa_DibujaBajas(&g_bufer->mapa, g_bufer->ot0, g_bufer->ot1, g_bufer->ot2);
            Mapa_DibujaAltas(&g_bufer->mapa, g_bufer);
            Kain_SufreSuelo();
            Audio_Atiende();
            DrawSync(0);
            VSync(0);
            PutDrawEnv(&g_bufer->draw);
            PutDispEnv(&g_bufer->disp);
            DrawOTag(&g_bufer->ot0[0x203]);
            DrawOTag(&g_bufer->ot2[0x203]);
            Kain_Avanza();
            if (g_suelo_dibujado != 0) {
                Escena_Dibuja(g_bufer == g_buferes);
                DrawOTag(&g_bufer->ot1[0x203]);
                if (g_tiempo != TIEMPO_NADA) {
                    Particula_MueveTiempo(g_bufer == g_buferes);
                    if (g_mapa.interior == 0) {
                        Voz_EncolaAviso(COMENTA_TIEMPO);
                    }
                }
                if (g_muriendo != 0) {
                    Kain_Muere();
                }
            }
            if (g_velo_cuenta != 0) {
                Pantalla_QuitaVelo();
            }
            if (--t5 == -1) {
                t5 = 2;
                Paleta_LateRojo();
            }
            if (g_transicion_cuenta != 0) {
                if (g_transicion_cuenta == 1 && g_kain->forma != FORMA_MURCIELAGO) {
                    Voz_EncolaDeSeccion();
                    if (g_audio_parado != 0 && g_audio_tipo == AUDIO_MUSICA && g_voces_primera != g_voces_ultima) {
                        Audio_PoneVolumen(g_apaga_volumen, g_apaga_volumen);
                        voz = g_voces[g_voces_primera];
                        if (voz >= VOZ_FICHA) {
                            voz -= VOZ_FICHA;
                            tipo = AUDIO_FICHA;
                        } else {
                            tipo = AUDIO_VOZ;
                        }
                        Audio_Empieza(voz, tipo);
                    } else if (g_audio_tipo == AUDIO_MUSICA && g_voces_primera == g_voces_ultima) {
                        Audio_Empieza(g_mapa.musica, AUDIO_MUSICA);
                    }
                    g_transicion_cuenta = 0;
                }
                if (g_transicion_cuenta >= 2) {
                    if (g_transicion_cuenta == 2) {
                        Juego_HaceTransicion(g_transicion);
                        g_transicion_cuenta = 0;
                    } else {
                        g_transicion_cuenta--;
                    }
                }
            }
            if (g_num_mapa == 63 && g_seccion == 0 && g_kain->x == 36 && g_kain->y == 43) {
                Kain_DejaPiezas();
            }
            if (g_fin_partida != 0) {
                if (g_audio_activo != 0) {
                    Audio_Pausa();
                }
                Creditos_Muestra(CREDITOS_PARTIDA);
            }
            if (g_final != FINAL_NO) {
                if (g_final == FINAL_VICTORY1) {
                    Juego_HaceTransicion(VIDEO_ACT18);
                } else {
                    Juego_HaceTransicion(VIDEO_ACT17);
                }
            }
        }
        Juego_PreparaGraficos();
    }
}
