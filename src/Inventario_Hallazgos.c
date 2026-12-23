/* 0x8004CB1C-0x8004D630: lo que Kain recoge o recibe: hechizos, objetos, equipo y formas. */
#include "funciones.h"

/* 0x8004CB1C: busca en g_mapa.recogidas un objeto activo (salto, sin oculta) en la casilla (x, y) y
 * lo recoge segun su estado: las de vida suben la de Kain (10, 20 o 30, si cabe; Kain_BajaVeneno),
 * RECOGIDA_VIDA_MAX y RECOGIDA_ENERGIA_MAX suben vida_max y energia_max en 10 (hasta 400;
 * Voz_EncolaAviso), las de energia suman de 80 a 400 a la energia (y Marcador_DibujaElegido con
 * RAPIDA_HECHIZOS) y las de tesoro llaman a Inventario_Da. Si se recoge, suena Sonido_TocaRecogida,
 * marca su bit en g_recogidas_hechas, lo deja en RECOGIDA_HECHA y, si tiene senal, llama a
 * Senal_Cambia y Senal_CompruebaFinal(1). Devuelve su estado, o 0xFF si no hay ninguno. */
int Inventario_RecogeDelSuelo(int x, int y)
{
    Recogida *e;
    int r;
    int i;

    e = g_mapa.recogidas;
    r = 0;
    for (i = 0; i < 50; i++, e++) {
        if (e->estado == RECOGIDA_HECHA || x != e->x || y != e->y || e->salto == 0 || e->oculta != 0) {
            continue;
        }
        switch (e->estado) {
        case RECOGIDA_VIDA_10:
            if (g_kain->vida + 10 <= g_kain->vida_max) {
                g_kain->vida += 10;
                Kain_BajaVeneno(10);
                r = 1;
            }
            break;
        case RECOGIDA_VIDA_20:
            if (g_kain->vida + 10 <= g_kain->vida_max) {
                g_kain->vida += 20;
                Kain_BajaVeneno(20);
                r = 1;
            }
            break;
        case RECOGIDA_VIDA_30:
            if (g_kain->vida + 10 <= g_kain->vida_max) {
                g_kain->vida += 30;
                Kain_BajaVeneno(30);
                r = 1;
            }
            break;
        case RECOGIDA_VIDA_MAX:
            g_kain->vida_max += 10;
            r = 1;
            if (g_kain->vida_max > 400) {
                g_kain->vida_max = 400;
            }
            Voz_EncolaAviso(COMENTA_VIDA_MAX);
            break;
        case RECOGIDA_ENERGIA_MAX:
            g_kain->energia_max += 10;
            r = 1;
            if (g_kain->energia_max > 400) {
                g_kain->energia_max = 400;
            }
            Voz_EncolaAviso(COMENTA_ENERGIA_MAX);
            break;
        case RECOGIDA_ENERGIA_80:
        case RECOGIDA_ENERGIA_160:
        case RECOGIDA_ENERGIA_240:
        case RECOGIDA_ENERGIA_320:
        case RECOGIDA_ENERGIA_400:
            g_kain->energia += (e->estado - RECOGIDA_ENERGIA_80 + 1) * 80;
            if (g_hechizo_gasta == RAPIDA_HECHIZOS) {
                Marcador_DibujaElegido();
            }
            r = 1;
            break;
        case RECOGIDA_TESORO:
        case RECOGIDA_TESORO2:
        case RECOGIDA_TESORO3:
            r = Inventario_Da(g_mapa.tesoros[e->estado - RECOGIDA_TESORO] - 10);
            break;
        }
        if (r != 0) {
            Sonido_TocaRecogida(e->estado);
            g_recogidas_hechas[e->bit >> 3] |= 1 << (e->bit & 7);
            e->estado = RECOGIDA_HECHA;
            if (e->senal != -1) {
                Senal_Cambia(e->senal, SENAL_ENCIENDE);
                Senal_CompruebaFinal(1);
            }
        }
        return e->estado;
    }
    return 0xFF;
}

/* 0x8004CDFC: segun el numero n reparte a Inventario_DaHechizo (menos de 13), Inventario_DaObjeto
 * (hasta 31; su resultado es el que se devuelve), Inventario_DaEquipo (hasta 41),
 * Inventario_DaForma (n - 42, hasta 46), Juego_PoneEtapa (n - 48, hasta 57) o elige el final,
 * g_final: FINAL_VICTORY1 (n == 59) o FINAL_VICTORY2. Con n menor que 47 y fuera de 21..31, si
 * Voz_FaltaAviso(n) lo permite llama a Voz_Encola(n + VOZ_FICHA) y Voz_ApuntaAviso(n). Devuelve 1 salvo
 * en el caso de Inventario_DaObjeto. */
int Inventario_Da(int n)
{
    int r;

    r = 1;
    if (n < 13) {
        Inventario_DaHechizo(n);
    } else if (n < 32) {
        r = Inventario_DaObjeto(n);
    } else if (n < 42) {
        Inventario_DaEquipo(n);
    } else if (n < 47) {
        Inventario_DaForma(n - 42);
    } else if (n < 58) {
        Juego_PoneEtapa(n - 48);
    } else {
        g_final = (n == 59) ? FINAL_VICTORY1 : FINAL_VICTORY2;
    }
    if (n < 47 && (n < 21 || n > 31) && Voz_FaltaAviso(n) != 0) {
        Voz_Encola(n + VOZ_FICHA);
        Voz_ApuntaAviso(n);
    }
    return r;
}

/* 0x8004CEF8: apunta el hechizo v en el inventario si no estaba, y lo pone al principio de
 * LISTA_HECHIZOS (Inventario_PoneEnRapida). */
void Inventario_DaHechizo(int v)
{
    unsigned char found;
    int i;

    found = 0;
    for (i = 0; i < g_inventario.num_hechizos; i++) {
        if (g_inventario.hechizos[i] == v) {
            found = 1;
        }
    }
    if (!found) {
        g_inventario.hechizos[g_inventario.num_hechizos] = v;
        g_inventario.num_hechizos++;
    }
    Inventario_PoneEnRapida(RAPIDA_HECHIZOS, v);
}

/* 0x8004CF90: da al jugador el objeto n. Lo apunta en la lista g_inventario si no
 * estaba; si es una carga (n < 0x15) suma una, hasta 99, y si no lo marca con
 * 100 y pone sus voces en la cola. Devuelve 0 si ya no caben mas. */
int Inventario_DaObjeto(int n)
{
    unsigned char hay;
    unsigned char k;
    int i;
    int j;

    hay = 0;
    for (j = 0; j < g_inventario.num_objetos; j++) {
        if (g_inventario.objetos[j] == n) {
            hay = 1;
        }
    }
    if (!hay) {
        g_inventario.objetos[g_inventario.num_objetos] = n;
        g_inventario.num_objetos++;
    }
    if (n < 0x15) {
        if (g_hechizo_cargas[n] >= 99) {
            return 0;
        }
        g_hechizo_cargas[n]++;
        Inventario_PoneEnRapida(RAPIDA_OBJETOS, n);
        if (g_hechizo == n) {
            Marcador_DibujaElegido();
        }
        return 1;
    }
    {
        long objetos[16] = {
            0xA5, 0xC9, 0x83, 0x90, 0x85, 0x53, 0xA8, 0x46,
            0x3E, 0x33, 0x84, 0, 0, 0xA7, 0x45, 0x3E,
        };
        unsigned char inicio[11] = {0, 2, 3, 4, 5, 6, 9, 10, 11, 12, 13};
        unsigned char cuantos[11] = {2, 1, 1, 1, 1, 3, 1, 1, 1, 1, 3};
        short voz[11] = {0, 0, 0, 0, 0, 0x334, 0, 0, 0, 0, 0x335};

        k = n - 0x15;
        switch (n) {
        case 0x1B:
            Plano_PoneObjetivo(OBJETIVO_MALEK);
            break;
        case 0x19:
            Plano_PoneObjetivo(OBJETIVO_WILLENDORF);
            break;
        case 0x18:
            Plano_PoneObjetivo(OBJETIVO_AVERNUS);
            break;
        }
        g_hechizo_cargas[n] = 100;
        if (n == 0x1E) {
            if (g_num_mapa == 5) {
                if (g_seccion == 0xD) {
                    Voz_Encola(9);
                } else if (g_seccion == 0x15) {
                    Voz_Encola(0x9D);
                }
            }
        } else {
            if (objetos[inicio[k]] != 0) {
                for (i = 0; i < cuantos[k]; i++) {
                    Voz_Encola(objetos[inicio[k] + i]);
                }
                if (voz[k] != 0) {
                    Senal_Cambia(voz[k], SENAL_ENCIENDE);
                }
            }
        }
        return 1;
    }
}

/* 0x8004D338: apunta el arma o la armadura v en el inventario si no estaba. */
void Inventario_DaEquipo(int v)
{
    unsigned char found;
    int i;

    found = 0;
    for (i = 0; i < g_inventario.num_equipo; i++) {
        if (g_inventario.equipo[i] == v) {
            found = 1;
        }
    }
    if (!found) {
        g_inventario.equipo[g_inventario.num_equipo] = v;
        g_inventario.num_equipo++;
    }
}

/* 0x8004D3C0: con DA_FORMA_BEGUILE pone g_beguile_hay = 1; si no, guarda n + 0x15 en g_rapidas[2].
 * Despues pone g_rapidas_hay[2] = 1. */
void Inventario_DaForma(int n)
{
    if (n == DA_FORMA_BEGUILE) {
        g_beguile_hay = 1;
    } else {
        g_rapidas[RAPIDA_FORMAS][n] = n + 0x15;
    }
    g_rapidas_hay[RAPIDA_FORMAS] = 1;
}

/* 0x8004D400: pone v al principio de la lista k de g_rapidas si no estaba. Si la ultima posicion
 * esta libre (HUECO_VACIO) corre la lista una posicion y suma 1 a g_rapidas_elegida[k]. Marca
 * g_rapidas_hay[k] = 1. */
void Inventario_PoneEnRapida(int k, int v)
{
    unsigned char found;
    int i;

    found = 0;
    for (i = 0; i < 5; i++) {
        if (g_rapidas[k][i] == v) {
            found = 1;
        }
    }
    if (!found) {
        if (g_rapidas[k][HUECO_IZQUIERDA] == HUECO_VACIO) {
            for (i = 4; i > 0; i--) {
                g_rapidas[k][i] = g_rapidas[k][i - 1];
            }
            g_rapidas_elegida[k]++;
        }
        g_rapidas[k][HUECO_CENTRO] = v;
    }
    if (g_rapidas_hay[k] == 0) {
        g_rapidas_hay[k] = 1;
    }
}

/* 0x8004D4E4: activa la zona e (ZONA_ACTIVADA) si estaba ZONA_ENTERA: para cada una de sus tres
 * entradas de g_mapa.recogidas (recogidas, 0xFF = ninguna) cambia
 * salto: si era 0 pone (t << 5) + 2 y lado = t (t = 2, 1, 3 por orden; tabla
 * local en .rodata), si no la pone a 0; llama a Sonido_TocaUnlock si e->aguante no es
 * 0. Si alguna se encendio, suena SONIDO_CHOIR2. */
void Zona_Activa(Zona *e)
{
    long t[3] = { 2, 1, 3 };
    int i;
    int sonar;

    sonar = 0;
    if (e->estado != ZONA_ACTIVADA && e->estado != ZONA_ABIERTA) {
        e->estado = ZONA_ACTIVADA;
        for (i = 0; i < 3; i++) {
            if (e->recogidas[i] == 0xFF) {
                continue;
            }
            if (g_mapa.recogidas[e->recogidas[i]].salto == 0) {
                g_mapa.recogidas[e->recogidas[i]].salto = (t[i] << 5) + 2;
                g_mapa.recogidas[e->recogidas[i]].lado = t[i];
                sonar = 1;
            } else {
                g_mapa.recogidas[e->recogidas[i]].salto = 0;
            }
            if (e->aguante != 0) {
                Sonido_TocaUnlock();
            }
        }
    }
    if (sonar) {
        Sonido_Toca(SONIDO_CHOIR2, 0x980, g_volumen_voz, g_volumen_voz);
    }
}
