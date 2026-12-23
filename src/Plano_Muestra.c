#include "funciones.h"

unsigned char g_marca_kain_periodo; /* cuadros que dura cada parpadeo de la marca de Kain */

/* 0x8003F9CC: pantallas de imagen y de mapa, segun modo:
 * - PLANO_IMAGEN: una imagen (Pantalla_MuestraVP con b; si no, Pantalla_MuestraBatalla) y termina.
 * - PLANO_ZONA: el mapa de la zona en pequeno (Plano_DibujaZona), un trozo de 30 x 30 casillas que
 *   empieza centrado en Kain y se mueve con las cruces.
 * - PLANO_VIAJE: el mapa de secciones (Plano_DibujaParte) para elegir un sitio: izquierda y derecha
 *   pasan al siguiente destino ya visto (g_destinos_vistos; tablas sig y ant), arriba y abajo
 *   recorren los iconos de Plano_DibujaBalizas (g_baliza). El mapa va de 3 en 3 pixeles hasta que
 *   lo elegido (g_plano_centro_x, g_plano_centro_y) queda en el centro.
 * - PLANO_SECCIONES: el mapa de secciones, que se mueve con las cruces.
 * En los tres mapas dibuja la marca g_marca_kain en (g_plano_kain_x, g_plano_kain_y), que se hace
 * mas ancha y mas estrecha, hasta que se pulsa la X (PADRdown). Al salir de los dos ultimos vuelve
 * a cargar "POWERUP.TIM", que el mapa ha tapado. Devuelve 0 si en PLANO_VIAJE estaba elegido
 * DESTINO_NINGUNO (lo cambia por DESTINO_PILARES) y si no 1. */
unsigned char Plano_Muestra(int modo, int b)
{
    int x, y;
    short px, py;
    unsigned char n;

    x = g_kain->x - 15;
    y = g_kain->y - 15;
    g_plano_elige = 0;
    if (y < 0) {
        y = 0;
    } else if (y + 30 >= 80) {
        y = 49;
    }
    if (x < 0) {
        x = 0;
    } else if (x + 30 >= 80) {
        x = 49;
    }
    if (g_audio_activo != 0) {
        Audio_Pausa();
    }
    if (modo != PLANO_ZONA && modo != PLANO_SECCIONES) {
        Marcador_DibujaFranja();
    }
    PutDrawEnv(&g_bufer->draw);
    PutDispEnv(&g_bufer->disp);
    if (modo != PLANO_IMAGEN) {
        if (modo == PLANO_ZONA) {
            Plano_PreparaZona();
        } else if (modo == PLANO_VIAJE) {
            g_plano_elige = 1;
            Plano_Prepara();
            Plano_DibujaParte(1);
        } else if (modo == PLANO_SECCIONES) {
            Plano_Prepara();
            Plano_DibujaParte(0);
        }
    } else {
        if (b != 0) {
            Pantalla_MuestraVP();
        } else {
            Pantalla_MuestraBatalla();
        }
    }
    if (modo != PLANO_IMAGEN) {
        if (modo == PLANO_ZONA) {
            Pantalla_CambiaBufer2();
        } else {
            Pantalla_CambiaBufer();
        }
        Pantalla_CopiaVisible();
        do {
            Mando_Lee();
            if (modo == PLANO_SECCIONES) {
                if (g_botones & PADLright) {
                    g_plano_x += 5;
                    if (g_plano_x > 180) {
                        g_plano_x = 180;
                    }
                } else if (g_botones & PADLleft) {
                    g_plano_x -= 5;
                    if (g_plano_x < 0) {
                        g_plano_x = 0;
                    }
                }
                if (g_botones & PADLup) {
                    g_plano_y -= 5;
                    if (g_plano_y < 0) {
                        g_plano_y = 0;
                    }
                } else if (g_botones & PADLdown) {
                    g_plano_y += 5;
                    if (g_plano_y > 210) {
                        g_plano_y = 210;
                    }
                }
                Plano_DibujaParte(0);
            } else if (modo == PLANO_VIAJE) {
                if (g_plano_viaje_x < g_plano_centro_x - 160) {
                    g_plano_viaje_x += 3;
                    g_plano_x += 3;
                    if (g_plano_viaje_x > g_plano_centro_x - 160) {
                        g_plano_viaje_x = g_plano_centro_x - 160;
                    }
                    if (g_plano_viaje_x > 180) {
                        g_plano_viaje_x = 180;
                    }
                    if (g_plano_x > 180) {
                        g_plano_x = 180;
                    }
                } else if (g_plano_viaje_x > g_plano_centro_x - 160) {
                    g_plano_viaje_x -= 3;
                    g_plano_x -= 3;
                    if (g_plano_viaje_x < g_plano_centro_x - 160) {
                        g_plano_viaje_x = g_plano_centro_x - 160;
                    }
                    if (g_plano_viaje_x < 0) {
                        g_plano_viaje_x = 0;
                    }
                    if (g_plano_x < 0) {
                        g_plano_x = 0;
                    }
                }
                if (g_plano_viaje_y > g_plano_centro_y - 120) {
                    g_plano_viaje_y -= 3;
                    g_plano_y -= 3;
                    if (g_plano_viaje_y < g_plano_centro_y - 120) {
                        g_plano_viaje_y = g_plano_centro_y - 120;
                    }
                    if (g_plano_viaje_y < 0) {
                        g_plano_viaje_y = 0;
                    }
                    if (g_plano_y < 0) {
                        g_plano_y = 0;
                    }
                } else if (g_plano_viaje_y < g_plano_centro_y - 120) {
                    g_plano_viaje_y += 3;
                    g_plano_y += 3;
                    if (g_plano_viaje_y > g_plano_centro_y - 120) {
                        g_plano_viaje_y = g_plano_centro_y - 120;
                    }
                    if (g_plano_viaje_y > 210) {
                        g_plano_viaje_y = 210;
                    }
                    if (g_plano_y > 210) {
                        g_plano_y = 210;
                    }
                }
                Plano_DibujaParte(1);
            }
            if (modo == PLANO_ZONA) {
                if (g_botones & PADLup) {
                    y -= 2;
                    if (y < 0) {
                        y = 0;
                    }
                }
                if (g_botones & PADLdown) {
                    y += 2;
                    if (y + 30 >= 80) {
                        y = 49;
                    }
                }
                if (g_botones & PADLleft) {
                    x -= 2;
                    if (x < 0) {
                        x = 0;
                    }
                }
                if (g_botones & PADLright) {
                    x += 2;
                    if (x + 30 >= 80) {
                        x = 49;
                    }
                }
                Pantalla_BorraVista();
                Plano_DibujaZona(x, y);
            } else if (modo == PLANO_VIAJE) {
                if ((g_botones & PADLright) && !(g_botones_antes & PADLright)) {
                    char sig[9] = { DESTINO_MALEK, DESTINO_ORACULO, DESTINO_EDEN, DESTINO_AVERNUS, DESTINO_WILLENDORF,
                                    DESTINO_VORADOR, DESTINO_NINGUNO, DESTINO_NUPRAPTOR, DESTINO_PILARES };

                    n = sig[g_destino];
                    if (g_elige_baliza != 0) {
                        g_balizas_estado[g_baliza] &= ~4;
                    } else {
                        while (g_destinos_vistos[n] == 0) {
                            g_destino = n;
                            n = sig[g_destino];
                        }
                        g_destino = n;
                    }
                    g_elige_destino = 1;
                    g_elige_baliza = 0;
                } else if ((g_botones & PADLleft) && !(g_botones_antes & PADLleft)) {
                    char ant[9] = { DESTINO_PILARES, DESTINO_NUPRAPTOR, DESTINO_MALEK, DESTINO_ORACULO, DESTINO_EDEN,
                                    DESTINO_AVERNUS, DESTINO_WILLENDORF, DESTINO_NINGUNO, DESTINO_VORADOR };

                    n = ant[g_destino];
                    if (g_elige_baliza != 0) {
                        g_balizas_estado[g_baliza] &= ~4;
                    } else {
                        while (g_destinos_vistos[n] == 0) {
                            g_destino = n;
                            n = ant[g_destino];
                        }
                        g_destino = n;
                    }
                    g_elige_destino = 1;
                    g_elige_baliza = 0;
                } else if ((g_botones & PADLup) && !(g_botones_antes & PADLup)) {
                    g_balizas_estado[g_baliza] &= ~4;
                    if (g_num_balizas != 0) {
                        g_elige_destino = 0;
                        g_elige_baliza = 1;
                        g_baliza--;
                        if (g_baliza < 0) {
                            g_baliza = g_num_balizas - 1;
                        }
                        g_balizas_estado[g_baliza] |= 4;
                    }
                } else if ((g_botones & PADLdown) && !(g_botones_antes & PADLdown)) {
                    g_balizas_estado[g_baliza] &= ~4;
                    if (g_num_balizas != 0) {
                        g_elige_destino = 0;
                        g_elige_baliza = 1;
                        g_baliza++;
                        if (g_baliza > g_num_balizas - 1) {
                            g_baliza = 0;
                        }
                        g_balizas_estado[g_baliza] |= 4;
                    }
                }
                Plano_DibujaParte(1);
            }
            if (modo != PLANO_IMAGEN) {
                if (modo == PLANO_ZONA) {
                    px = g_plano_kain_x;
                    py = g_plano_kain_y;
                } else if (modo == PLANO_VIAJE) {
                    px = g_plano_kain_x - g_plano_viaje_x;
                    py = g_plano_kain_y - g_plano_viaje_y;
                    Plano_DibujaBalizas();
                    Plano_LateObjetivo(1);
                } else if (modo == PLANO_SECCIONES) {
                    px = g_plano_kain_x - g_plano_x;
                    py = g_plano_kain_y - g_plano_y;
                    Plano_LateObjetivo(0);
                }
                g_marca_kain_cuenta++;
                g_marca_kain_periodo = modo == PLANO_ZONA ? 6 : 20;
                if (g_marca_kain_cuenta > g_marca_kain_periodo) {
                    g_marca_kain_cuenta = 0;
                }
                if (g_marca_kain_cuenta > g_marca_kain_periodo / 2) {
                    g_marca_kain.x0 = px - 6;
                    g_marca_kain.y0 = py - 16;
                    g_marca_kain.x1 = px + 6;
                    g_marca_kain.y1 = py - 16;
                    g_marca_kain.x2 = px - 6;
                    g_marca_kain.y2 = py;
                    g_marca_kain.x3 = px + 6;
                    g_marca_kain.y3 = py;
                } else {
                    g_marca_kain.x0 = px - 4;
                    g_marca_kain.y0 = py - 16;
                    g_marca_kain.x1 = px + 4;
                    g_marca_kain.y1 = py - 16;
                    g_marca_kain.x2 = px - 4;
                    g_marca_kain.y2 = py;
                    g_marca_kain.x3 = px + 4;
                    g_marca_kain.y3 = py;
                }
                if (modo == PLANO_ZONA) {
                    PutDrawEnv(&g_bufer->mapa.draw2);
                    DrawPrim(&g_marca_kain);
                    Pantalla_CambiaBufer2();
                } else {
                    DrawPrim(&g_marca_kain);
                    Pantalla_CambiaBufer();
                }
                Pantalla_CopiaVisible();
            }
        } while (!(g_botones & PADRdown) || (g_botones_antes & PADRdown));
    }
    Luz_Rellena(0);
    if (modo == PLANO_SECCIONES) {
        Imagen_Carga(&g_imagen_tim, "POWERUP.TIM", COLORES_8BITS, MEZCLA_SUMA, 0x3C0, 0, 0x80, 0xC8, 0x300, 0xD3);
    } else if (modo == PLANO_VIAJE) {
        Imagen_Carga(&g_imagen_tim, "POWERUP.TIM", COLORES_8BITS, MEZCLA_SUMA, 0x3C0, 0, 0x80, 0xC8, 0x300, 0xD3);
        if (g_kain->forma != FORMA_HACHA && g_kain->forma != FORMA_ESPADA_ALMAS && g_kain->forma < FORMA_LOBO) {
            Sprite_LeeConjuro(g_kain->tipo_hechizo);
        }
    } else if (modo < PLANO_VIAJE) {
        if (g_audio_activo != 0) {
            Audio_Reanuda();
        }
    }
    if (g_elige_baliza == 0 && g_destino == DESTINO_NINGUNO) {
        if (modo == PLANO_VIAJE) {
            Sonido_TocaClic();
            g_destino = DESTINO_PILARES;
            return 0;
        }
    }
    return 1;
}
