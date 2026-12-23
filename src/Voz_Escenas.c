/* 0x80070670-0x800752B4: la cola de voces y las escenas habladas. */
#include "funciones.h"

/* 0x80070670: con las voces activas (g_volumen_voz), mete v en la cola circular
 * g_voces (cabeza g_voces_ultima, cola g_voces_primera) salvo que sea igual al
 * ultimo metido. Si la cola estaba vacia (y sin g_audio_parado ni g_audio_tipo)
 * llama antes a Audio_Desvanece(0, 0, 2). Si se llena, no avanza la cabeza.
 * gcc la copia dentro de las otras cuatro (81 veces). */
inline void Voz_Encola(int v)
{
    int old;
    unsigned char h;

    old = g_voces_ultima;
    if (g_volumen_voz == 0) {
        return;
    }
    if (g_voces_primera != old && g_voces[(old - 1) & 0xF] == v) {
        return;
    }
    if (g_audio_parado == 0 && g_audio_tipo == AUDIO_MUSICA && g_voces_primera == old) {
        Audio_Desvanece(0, 0, 2);
    }
    h = g_voces_ultima;
    g_voces_ultima = (h + 1) & 0xF;
    g_voces[h] = v;
    if (g_voces_ultima == g_voces_primera) {
        g_voces_ultima = old;
    }
}

/* 0x8007076C: gasta un aviso pendiente de g_voces_sin_oir: segun n (0 a 3) y los
 * estados g_tiempo y g_tramo_dia borra su bit y mete su voz en la cola. */
void Voz_EncolaAviso(int n)
{
    switch (n) {
    case COMENTA_VIDA_MAX:
        if (!(g_voces_sin_oir & 0x20)) {
            return;
        }
        g_voces_sin_oir &= ~0x20;
        Voz_Encola(0x158);
        break;
    case COMENTA_ENERGIA_MAX:
        if (!(g_voces_sin_oir & 0x40)) {
            return;
        }
        g_voces_sin_oir &= ~0x40;
        Voz_Encola(0x159);
        break;
    case COMENTA_TIEMPO:
        if ((g_voces_sin_oir & 1) && g_tiempo == TIEMPO_LLUVIA) {
            g_voces_sin_oir &= ~1;
            Voz_Encola(0xAF);
        } else if ((g_voces_sin_oir & 2) && g_tiempo == TIEMPO_NIEVE) {
            g_voces_sin_oir &= ~2;
            Voz_Encola(0xB0);
        } else if ((g_voces_sin_oir & 4) && g_tiempo == TIEMPO_FUEGO) {
            g_voces_sin_oir &= ~4;
            Voz_Encola(0x14F);
        } else {
            return;
        }
        break;
    case COMENTA_HORA:
        if ((g_voces_sin_oir & 8) && g_tramo_dia == TRAMO_NOCHE) {
            g_voces_sin_oir &= ~8;
            Voz_Encola(0xAD);
        } else if ((g_voces_sin_oir & 0x10) && g_tramo_dia == TRAMO_DIA) {
            g_voces_sin_oir &= ~0x10;
            Voz_Encola(0xAE);
        } else {
            return;
        }
        break;
    default:
        return;
    }
}

/* 0x80070A04: al entrar en una seccion (Mapa_CargaSeccion y Juego_Ejecuta) mete en
 * la cola las voces que le tocan, si su bit sigue puesto, y lo apaga: cada una
 * suena una sola vez. Los bits estan en g_voces_sin_oir, g_voces_sin_oir2 (mapa 5) y
 * g_voces_sin_oir3. En algunas empieza ademas una escena de Voz_SigueEscena
 * (g_voz_escena) y prepara sus objetos. */
void Voz_EncolaDeSeccion(void)
{
    int i;
    Objeto *o;

    switch (g_num_mapa) {
    case 1:
        if (g_seccion == 66 && g_beguile_hay == 0 && (g_voces_sin_oir & 0x8000)) {
            Voz_Encola(0x148);
            g_voces_sin_oir &= ~0x8000;
        } else if ((g_voces_sin_oir & 0x400) && g_tramo_dia != TRAMO_NOCHE) {
            Voz_Encola(0x27);
            g_voces_sin_oir &= ~0x400;
        }
        break;
    case 5:
        switch (g_seccion) {
        case 2:
            if (g_voces_sin_oir2 & 0x8) {
                Voz_Encola(0xE);
                g_voces_sin_oir2 &= ~0x8;
            }
            break;
        case 7:
            if (g_voces_sin_oir2 & 0x1) {
                Voz_Encola(0x8E);
                Voz_Encola(0x23);
                Voz_Encola(0x8F);
                Voz_Encola(0x24);
                g_voces_sin_oir2 &= ~0x1;
            }
            break;
        case 11:
            if (g_voces_sin_oir2 & 0x400) {
                g_voz_escena = 1;
                Objeto_PreparaEscena(&g_mapa.objetos[0]);
                Objeto_PoneCuadroInicial(&g_mapa.objetos[0]);
                Voz_Encola(0xF);
                Voz_Encola(0x51);
                g_voces_sin_oir2 &= ~0x400;
            }
            break;
        case 17:
            if (g_voces_sin_oir2 & 0x800) {
                g_voz_escena = 2;
                Objeto_PreparaEscena(&g_mapa.objetos[0]);
                Objeto_PoneCuadroInicial(&g_mapa.objetos[0]);
                Voz_Encola(0x8D);
                Voz_Encola(0x22);
                g_voces_sin_oir2 &= ~0x800;
            }
            break;
        case 20:
            if (g_voces_sin_oir2 & 0x4) {
                Voz_Encola(0x81);
                Voz_Encola(0x82);
                Voz_Encola(0x1F);
                g_voces_sin_oir2 &= ~0x4;
            }
            break;
        case 21:
            if (g_voces_sin_oir2 & 0x10) {
                Voz_Encola(0x10E);
                g_voces_sin_oir2 &= ~0x10;
            }
            break;
        case 30:
            if (g_voces_sin_oir2 & 0x1000) {
                g_voz_escena = 3;
                Objeto_PreparaEscena(&g_mapa.objetos[0]);
                g_mapa.objetos[0].modo = MODO_SITIO;
                Objeto_PreparaEscena(&g_mapa.objetos[1]);
                g_mapa.objetos[1].modo = MODO_NADA;
                Voz_Encola(0xCC);
                g_voces_sin_oir2 &= ~0x1000;
            }
            break;
        case 31:
            if (g_voces_sin_oir2 & 0x200) {
                Voz_Encola(0x10B);
                Voz_Encola(0xC1);
                Voz_Encola(0x10C);
                Voz_Encola(0xC2);
                Voz_Encola(0x10D);
                Voz_Encola(0xC3);
                g_voces_sin_oir2 &= ~0x200;
            }
            break;
        }
        break;
    case 6:
        if (g_voces_sin_oir & 0x800) {
            Voz_Encola(0x26);
            g_voces_sin_oir &= ~0x800;
            Plano_DescubreSecciones(OBJETIVO_PILARES);
            Plano_PoneObjetivo(OBJETIVO_PILARES);
            g_fuera_seccion = 70;
            g_fuera_x = 13;
            g_fuera_y = 17;
        }
        break;
    case 10:
        Voz_Encola(0x13);
        break;
    case 14: {
        unsigned char filas[11] = { 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1 }; /* filas de la cuadricula con voz */

        if (filas[g_seccion / 10] != 0) {
            Voz_Encola(0xCD);
        }
        break;
    }
    case 15:
        if (g_seccion == 20 && (g_voces_sin_oir2 & 0x20)) {
            Voz_Encola(0xCB);
            g_voces_sin_oir2 &= ~0x20;
        }
        break;
    case 20:
        if (g_seccion == 0) {
            if (g_voces_sin_oir3 & 0x40000) {
                Voz_Encola(0xB4);
                g_voces_sin_oir3 &= ~0x40000;
            }
        } else if (g_seccion == 2) {
            if (g_voces_sin_oir3 & 0x80000) {
                Voz_Encola(0xB8);
                g_voces_sin_oir3 &= ~0x80000;
            }
        } else if (g_seccion == 44) {
            if (g_voces_sin_oir3 & 0x100000) {
                Voz_Encola(0x5B);
                Voz_Encola(0xBA);
                g_voces_sin_oir3 &= ~0x100000;
            }
        }
        break;
    case 24:
        if (g_voces_sin_oir3 & 0x20000) {
            Voz_Encola(0xD);
            Voz_Encola(0xCA);
            g_voces_sin_oir3 &= ~0x20000;
        }
        break;
    case 31:
        if (g_seccion == 0) {
            g_voz_escena = 4;
            Objeto_PreparaEscena(&g_mapa.objetos[0]);
            g_mapa.objetos[0].modo = MODO_NADA;
            g_mapa.objetos[1].modo = MODO_NADA;
            g_mapa.objetos[2].modo = MODO_NADA;
            g_mapa.objetos[3].modo = MODO_NADA;
            Voz_Encola(0x7E);
            g_voz_sin_musica = 1;
        }
        break;
    case 41:
        if (g_seccion == 12 || g_seccion == 2 || g_seccion == 11 || g_seccion == 1) {
            o = g_mapa.objetos;
            for (i = 0; i < 32; i++, o++) {
                if (o->estado == OBJETO_LIBRE) {
                    break;
                }
                o->dir = DIR_ABAJO;
                o->dir_anim = DIR_ABAJO;
            }
        }
        if (g_seccion == 12) {
            o = g_mapa.objetos;
            Objeto_PoneCuadroInicial(o++);
            Objeto_PoneCuadroInicial(o++);
            Objeto_PoneCuadroInicial(o++);
            if (g_voces_sin_oir2 & 0x40) {
                Voz_Encola(0xCF);
                g_voces_sin_oir2 &= ~0x40;
            } else if ((g_voces_sin_oir2 & 0x80) && Inventario_TieneObjeto(23)) {
                Voz_Encola(0x91);
                Voz_Encola(0xD0);
                Voz_Encola(0x92);
                Voz_Encola(0xD1);
                g_transicion = VIDEO_ACT12;
                g_transicion_cuenta = 180;
                g_voces_sin_oir2 &= ~0x80;
            }
        }
        break;
    case 44:
        g_puede_volar = 0;
        if (g_seccion == 41 && (g_voces_sin_oir & 0x10000)) {
            Voz_Encola(0x93);
            g_voces_sin_oir &= ~0x10000;
        } else if (g_seccion == 31 && (g_voces_sin_oir & 0x20000)) {
            Voz_Encola(0x95);
            g_voces_sin_oir &= ~0x20000;
        }
        break;
    case 47:
        if ((g_voces_sin_oir & 0x4000) && !(g_videos_sin_ver & (1 << VIDEO_TIMEA))) {
            Voz_Encola(0x99);
            g_voces_sin_oir &= ~0x4000;
        }
        break;
    case 63:
        if (g_seccion == 0) {
            unsigned char n = EQUIPO_HACHA;

            if (!(g_videos_sin_ver & (1 << VIDEO_ACT4)) && (g_voces_sin_oir3 & 0x4000000)) {
                Voz_Encola(0x13F);
                g_voces_sin_oir3 &= ~0x4000000;
                Plano_PoneObjetivo(OBJETIVO_NUPRAPTOR);
            } else if (Inventario_TieneObjeto(27) && (g_voces_sin_oir3 & 0x200000)) {
                Voz_Encola(0x2);
                g_voces_sin_oir3 &= ~0x200000;
            } else if (Inventario_TieneEquipo(n) && (g_voces_sin_oir3 & 0x400000)
                       && (g_videos_sin_ver & (1 << VIDEO_ACT7))) {
                Voz_Encola(0x3);
                g_voces_sin_oir3 &= ~0x400000;
            } else if (Inventario_TieneObjeto(29) && (g_voces_sin_oir3 & 0x800000) && !Inventario_TieneObjeto(24)
                       && !Inventario_TieneObjeto(22) && !Inventario_TieneObjeto(28)) {
                Voz_Encola(0x5);
                Voz_Encola(0x144);
                g_voces_sin_oir3 &= ~0x800000;
            } else if (Inventario_TieneObjeto(24) && Inventario_TieneObjeto(22)
                       && Inventario_TieneObjeto(28) && (g_voces_sin_oir3 & 0x1000000) && !Inventario_TieneObjeto(25)) {
                Voz_Encola(0x6);
                g_voces_sin_oir3 &= ~0x1000000;
            } else if (Inventario_TieneObjeto(25) && (g_voces_sin_oir3 & 0x2000000)
                       && (g_videos_sin_ver & (1 << VIDEO_ACT11))) {
                Voz_Encola(0x7);
                Voz_Encola(0x48);
                Voz_Encola(0x8);
                g_voces_sin_oir3 &= ~0x2000000;
            }
        }
        break;
    case 70:
        if (g_seccion == 1 && (g_voces_sin_oir & 0x2000)) {
            Voz_Encola(0x130);
            Voz_Encola(0x131);
            Voz_Encola(0x132);
            Voz_Encola(0x133);
            g_voces_sin_oir &= ~0x2000;
        } else if (g_seccion == 10 && (g_voces_sin_oir & 0x200)) {
            Voz_Encola(0x134);
            g_voces_sin_oir &= ~0x200;
        }
        break;
    }
}

/* 0x8007405C: en la casilla (36, 43) de la seccion 0 del mapa 63 (Juego_Ejecuta),
 * por cada objeto de la lista de g_inventario que Kain trae (27, 25, 24, 22, 28 y
 * 21) y no habia dejado (su bit de g_piezas_faltan): mete sus voces en la cola,
 * enciende un bit con Senal_Cambia (0x32E a 0x333) y suma 1 a g_piezas. */
void Kain_DejaPiezas(void)
{
    if (Inventario_TieneObjeto(27) && (g_piezas_faltan & 1)) {
        Voz_Encola(0x3F);
        Voz_Encola(0x3E);
        Voz_Encola(0x140);
        Senal_Cambia(0x32E, SENAL_ENCIENDE);
        g_piezas_faltan &= ~1;
        g_piezas++;
    }
    if (Inventario_TieneObjeto(25) && (g_piezas_faltan & 2)) {
        Voz_Encola(0x40);
        Voz_Encola(0x3E);
        Senal_Cambia(0x32F, SENAL_ENCIENDE);
        g_piezas_faltan &= ~2;
        g_piezas++;
    }
    if (Inventario_TieneObjeto(24) && (g_piezas_faltan & 4)) {
        Voz_Encola(0x41);
        Voz_Encola(0x3E);
        Voz_Encola(0x47);
        Senal_Cambia(0x330, SENAL_ENCIENDE);
        g_piezas_faltan &= ~4;
        g_piezas++;
    }
    if (Inventario_TieneObjeto(22) && (g_piezas_faltan & 8)) {
        Voz_Encola(0x42);
        Voz_Encola(0x3E);
        Senal_Cambia(0x332, SENAL_ENCIENDE);
        g_piezas_faltan &= ~8;
        g_piezas++;
    }
    if (Inventario_TieneObjeto(28) && (g_piezas_faltan & 0x10)) {
        Voz_Encola(0x43);
        Voz_Encola(0x3E);
        Senal_Cambia(0x331, SENAL_ENCIENDE);
        g_piezas_faltan &= ~0x10;
        g_piezas++;
    }
    if (Inventario_TieneObjeto(21) && (g_piezas_faltan & 0x20)) {
        Voz_Encola(0x44);
        Voz_Encola(0x3E);
        Senal_Cambia(0x333, SENAL_ENCIENDE);
        g_piezas_faltan &= ~0x20;
        g_piezas++;
    }
}

/* 0x80074E74: pasos de las escenas con voces, segun g_voz_escena (0, ninguna).
 * Espera a que no suene ni quede ninguna voz en la cola:
 * - 1, 2, 3 y 10: acaban la escena: encienden un bit de Senal_Cambia y dan el
 *   primer objeto (con el 3, tambien el segundo) a Objeto_Retira.
 * - 4, 15, 16, 17 y 5: la conversacion de los cuatro guardianes en la seccion 0 del mapa 31, con
 *   las voces 0x1E, 0x16B, 0xB, 0xC y 0x7F; el modo de cada uno pasa a MODO_SITIO al hablar y a
 *   MODO_NADA al callar. El 17 trae ademas al cuarto (Objeto_CreaCopia) a la casilla (0x17, 0x30).
 * - 6: prepara una cancion (g_transicion = VIDEO_ACT10, g_transicion_cuenta = 30); 7: espera a que
 *   se vea VIDEO_ACT10 (g_videos_sin_ver). */
void Voz_SigueEscena(void)
{
    if ((g_audio_tipo != AUDIO_MUSICA || g_voces_primera != g_voces_ultima) && g_volumen_voz != 0) {
        return;
    }
    switch (g_voz_escena) {
    case 1:
        g_voz_escena = 0;
        g_mando_bloqueado = 0;
        Senal_Cambia(0x469, SENAL_ENCIENDE);
        Objeto_Retira(&g_mapa.objetos[0]);
        break;
    case 2:
        g_voz_escena = 0;
        g_mando_bloqueado = 0;
        Senal_Cambia(0x46C, SENAL_ENCIENDE);
        Objeto_Retira(&g_mapa.objetos[0]);
        break;
    case 3:
        g_voz_escena = 0;
        g_mando_bloqueado = 0;
        Senal_Cambia(0x46B, SENAL_ENCIENDE);
        Objeto_Retira(&g_mapa.objetos[0]);
        Objeto_Retira(&g_mapa.objetos[1]);
        break;
    case 4:
        g_voz_escena = 15;
        g_mapa.objetos[1].modo = MODO_SITIO;
        Voz_Encola(0x1E);
        break;
    case 5:
        g_voz_escena = 6;
        g_mapa.objetos[0].modo = MODO_NADA;
        g_mapa.objetos[1].modo = MODO_NADA;
        g_mapa.objetos[2].modo = MODO_NADA;
        g_mapa.objetos[3].modo = MODO_NADA;
        Objeto_Retira(&g_mapa.objetos[0]);
        Voz_Encola(0x7F);
        break;
    case 6:
        g_voz_escena = 7;
        g_transicion = VIDEO_ACT10;
        g_mando_bloqueado = 0;
        g_transicion_cuenta = 30;
        break;
    case 7:
        if (!(g_videos_sin_ver & (1 << VIDEO_ACT10))) {
            g_voz_escena = 0;
            g_voz_sin_musica = 0;
        }
        break;
    case 10:
        g_voz_escena = 0;
        if (g_mapa.objetos[0].senal != 0) {
            Senal_Cambia(g_mapa.objetos[0].senal, SENAL_ENCIENDE);
        }
        Objeto_Retira(&g_mapa.objetos[0]);
        break;
    case 15:
        g_voz_escena = 16;
        g_mapa.objetos[1].modo = MODO_NADA;
        g_mapa.objetos[2].modo = MODO_SITIO;
        Voz_Encola(0x16B);
        break;
    case 16:
        g_voz_escena = 17;
        g_mapa.objetos[2].modo = MODO_NADA;
        g_mapa.objetos[0].modo = MODO_SITIO;
        Voz_Encola(0xB);
        break;
    case 17:
        g_voz_escena = 5;
        Objeto_BuscaHueco();
        g_mapa.objetos->plantilla_crea = 3;
        Objeto_CreaCopia(g_hueco, g_mapa.objetos, 0x17, 0x30, g_hueco_numero);
        g_mapa.objetos[g_hueco_numero - 1].modo = MODO_SITIO;
        g_mapa.objetos[g_hueco_numero - 1].estado = OBJETO_SITIO;
        g_mapa.objetos[g_hueco_numero - 1].anim = ANIM_SITIO;
        Voz_Encola(0xC);
        break;
    }
}
