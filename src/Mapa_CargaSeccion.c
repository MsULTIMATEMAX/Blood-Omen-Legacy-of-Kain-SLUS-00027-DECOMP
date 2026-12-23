#include "funciones.h"

/* 0x800189AC: carga la seccion de un mapa y la deja lista para jugar.
 * 1. Si no es la que ya hay (o modo es CARGA_TODO), forma "GAME/Mmmmmmss.CMP", lo carga en
 *    g_bufer_trabajo y lo descomprime encima de g_mapa. En el mapa 1 marca la seccion como conocida
 *    (g_secciones_vistas).
 * 2. Carga los grupos de texturas (GRPnnnnn.CTM) que cambian en los 8 huecos, o todos si modo no es
 *    CARGA_NORMAL, y sus paletas.
 * 3. Prepara los objetos, los sprites, la luz y las paginas de textura. Con VUELVE_INVENTARIO no
 *    toca los sprites y solo repite esto si g_partida_cargada. En las secciones 21, 31 y 41 del
 *    mapa 44 cuenta las visitas (g_batalla_modo).
 * 4. Repite en el mapa 1 los cambios que Kain hizo en su suelo (la lista que
 *    llena Kain_SufreSuelo: casilla con otro dibujo, 36 menos).
 * 5. Cancion: con CANCION_APUNTA solo la apunta en g_cancion; si no, sigue la cola de voces,
 *    empieza la del mapa si ha cambiado (o con CANCION_SIEMPRE) o reanuda la que sonaba.
 * 6. Si hay particulas y el mapa pide otras, las cambia (Particula_PreparaTiempo). */
void Mapa_CargaSeccion(int mapa, int seccion, int modo, int musica)
{
    char nombre[80];
    int nueva = 0;
    int pausa = 0;
    char plantilla[80] = "GAME/M0000000.CMP";
    int pos = 5;
    int i;
    unsigned int n;
    int tipo;
    int a, b, c, d, e, f; /* cifras de los nombres */
    unsigned char *p;

    Pantalla_LimpiaTablas();
    Senal_AcabaRelojes();
    g_kain->casilla = CASILLA_LIBRE;
    g_fuente_secando = 0;
    g_bufer = g_bufer == g_buferes ? g_buferes + 1 : g_buferes;
    if (g_audio_activo != 0) {
        Audio_Pausa();
    }
    g_carga_animada = g_carga_en_viaje == 0;
    if (mapa != g_num_mapa || seccion != g_seccion || modo == CARGA_TODO) {
        nueva = 1;
        g_num_mapa = mapa;
        g_seccion = seccion;
        if (mapa == 1) {
            g_fuera_seccion = seccion;
            p = &g_secciones_vistas[seccion];
            if (*p == 0) {
                *p = 1;
            }
        }
        a = mapa % 10000 / 1000;
        b = mapa % 1000 / 100;
        c = mapa % 100 / 10;
        d = mapa % 10;
        e = seccion % 100 / 10;
        f = seccion % 10;
        plantilla[pos + 2] = a + '0';
        plantilla[pos + 3] = b + '0';
        plantilla[pos + 4] = c + '0';
        plantilla[pos + 5] = d + '0';
        plantilla[pos + 6] = e + '0';
        plantilla[pos + 7] = f + '0';
        strcpy(nombre, plantilla);
        Pill_CargaArchivo(nombre, g_bufer_trabajo, 0);
        g_pill_tamano -= 4;
        Lzss_Descomprime(g_bufer_trabajo + 4, g_pill_tamano, (unsigned char *)&g_mapa);
        if (g_jefe != JEFE_NINGUNO) {
            g_jefe = JEFE_NINGUNO;
            Imagen_Carga(&g_imagen_tim, "POWERUP.TIM", COLORES_8BITS, MEZCLA_MITAD, 0x3C0, 0, 0x80, 0xC8, 0x300, 0xD3);
        }
    }
    for (i = 0; i < 8; i++) {
        g_giro_cuenta[i][0] = g_mapa.giros[i][2];
        g_giro_cuenta[i][1] = g_mapa.giros[i][3];
        if (g_mapa.texturas[i] != -1) {
            if (g_huecos_grupo[i] != g_mapa.texturas[i] || modo != CARGA_NORMAL
                || (i < 2 && g_escala != 0x980 && g_escala_anterior == 0x980)) {
                if (pausa == 0 && g_vuelve_de != VUELVE_INVENTARIO) {
                    Particula_QuitaTodas();
                }
                pausa = 1;
                strcpy(nombre, "GRP00000.CTM");
                a = g_mapa.texturas[i] % 10000 / 1000;
                b = g_mapa.texturas[i] % 1000 / 100;
                c = g_mapa.texturas[i] % 100 / 10;
                d = g_mapa.texturas[i] % 10;
                nombre[4] = a + '0';
                nombre[5] = b + '0';
                nombre[6] = c + '0';
                nombre[7] = d + '0';
                Mapa_CargaTextura(nombre, g_huecos_x[i], g_huecos_y[i], 0x100, 0x100,
                                  0x300, i + 0xC8, i, g_vuelve_de == VUELVE_INVENTARIO);
                g_huecos_clut[i] = getClut(0x300, i + 0xC8);
                if (strcmp("GRP00063.CTM", nombre) == 0) {
                    g_hueco_fuente = i;
                    Mapa_SecaFuente();
                }
                if (strcmp("GRP00454.CTM", nombre) == 0) {
                    g_hueco_charcos = i;
                }
            }
        }
        if (g_mapa.texturas[i] != -1 || modo != CARGA_NORMAL) {
            g_huecos_grupo[i] = g_mapa.texturas[i];
        }
    }
    g_buferes[0].draw.tpage = GetTPage(COLORES_16BITS, MEZCLA_MITAD, 0x280, 0);
    g_buferes[1].draw.tpage = GetTPage(COLORES_16BITS, MEZCLA_MITAD, 0x280, 0);
    Paleta_CopiaSemitransparentes();
    Sprite_CargaCartas();
    if (g_vuelve_de != VUELVE_INVENTARIO) {
        g_sprites_libre = g_sprites_inicio;
        Sprite_CargaPersonajes();
        Sprite_CargaEfectos();
    }
    if (g_vuelve_de == VUELVE_NO) {
        int j;

        Efecto_PreparaTodos();
        Mapa_AplicaSenales();
        Objeto_MarcaCasillas();
        Jefe_Prepara(mapa, seccion);
        for (j = 0; j < 8; j++) {
            g_huecos_pagina[j] = GetTPage(COLORES_8BITS, g_huecos_modo[j], g_huecos_x[j], g_huecos_y[j]);
        }
        Sonido_CargaTrueno(modo);
        Luz_Rellena(0);
        Objeto_RevisaQuitados();
        if (mapa == 0x2C && (seccion == 0x15 || seccion == 0x1F || seccion == 0x29)) {
            if (seccion != 0x29 || g_batalla != 0) {
                g_batalla_modo++;
            } else {
                g_batalla_modo = 0;
            }
            if (g_batalla_modo >= 3) {
                g_batalla_modo = 2;
            }
            Batalla_Prepara();
            g_batalla = 1;
        } else {
            g_batalla = 0;
            D_800A7C61 = 0;
        }
    } else {
        g_vuelve_de = VUELVE_NO;
        if (g_partida_cargada != 0) {
            int j;

            Efecto_PreparaTodos();
            Mapa_AplicaSenales();
            Objeto_MarcaCasillas();
            Jefe_Prepara(mapa, seccion);
            for (j = 0; j < 8; j++) {
                g_huecos_pagina[j] = GetTPage(COLORES_8BITS, g_huecos_modo[j], g_huecos_x[j], g_huecos_y[j]);
            }
            Sonido_CargaTrueno(1);
            Reloj_PoneColorLuz();
            Luz_Rellena(0);
            Objeto_RevisaQuitados();
        }
    }
    Recogida_QuitaHechas();
    Zona_AbreHechas();
    Casilla_MarcaHechas();
    Zona_MarcaTodas();
    Jefe_CargaImagen();
    Mapa_MiraTeleport(mapa, seccion);
    if (g_stoptime != 0) {
        Hechizo_FrenaObjetos(FRENA_TODOS, 0);
    }
    Objeto_QuitaSegunHora();
    for (i = 0; i < g_num_balizas + 1; i++) {
        if (g_balizas_seccion[i] == g_seccion && g_balizas_estado[i] != 0 && nueva != 0 && mapa == 1) {
            g_mapa.suelo[g_balizas_x[i]][g_balizas_y[i]] -= 0x24;
        }
    }
    if (g_kain->forma != FORMA_MURCIELAGO) {
        Voz_EncolaDeSeccion();
    } else {
        g_transicion_cuenta = 1;
    }
    if (musica != CANCION_APUNTA) {
        if (g_voces_primera != g_voces_ultima && g_audio_tipo == AUDIO_MUSICA && g_volumen_voz != 0) {
            n = g_voces[g_voces_primera];
            tipo = AUDIO_VOZ;
            g_apaga_volumen = 0;
            g_apaga_paso = 0;
            if (n >= VOZ_FICHA) {
                n -= VOZ_FICHA;
                tipo = AUDIO_FICHA;
            }
            Audio_Empieza(n, tipo);
            g_cancion = g_mapa.musica;
        } else if ((musica == CANCION_SIEMPRE || g_mapa.musica != g_cancion) && g_carga_en_viaje == 0) {
            if (g_voces_primera == g_voces_ultima) {
                Audio_Empieza(g_mapa.musica, AUDIO_MUSICA);
            } else {
                Audio_Reanuda();
            }
        } else if (g_audio_activo != 0 && g_mapa.musica == g_cancion) {
            Audio_Reanuda();
        }
    } else {
        g_cancion = g_mapa.musica;
    }
    if (g_partida_cargada != 0) {
        g_partida_cargada = 0;
    }
    if (g_carga_animada != 0) {
        g_carga_animada = 0;
    }
    if (g_kain->golpe >= 5) {
        g_kain->estado = KAIN_ANDA;
        g_kain->accion = ACCION_ANDA;
        g_kain->paso = 0;
    }
    if (g_tiempo != TIEMPO_NADA && g_tiempo != g_mapa.particulas) {
        int m;

        g_tiempo = g_mapa.particulas;
        m = g_mapa.particulas;
        if (m == TIEMPO_NADA) {
            g_tormenta_dura = 0;
        } else {
            Particula_PreparaTiempo(m, 8, g_tiempo_cantidad);
        }
    }
    Mando_Lee();
}
