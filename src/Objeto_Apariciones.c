/* 0x80030DE8-0x80032098: los personajes que saltan de sitio, se copian, vuelven o desaparecen. */
#include "funciones.h"

/* 0x80030DE8: borra (modo 0) o pone (modo 1) el bit n de la tabla de bits
 * g_objetos_quitados. */
inline void Objeto_ApuntaQuitado(unsigned int n, int modo)
{
    int i;
    int bit;

    n &= 0xFFFF;
    i = n >> 3;
    bit = n & 7;
    switch (modo) {
    case 0:
        g_objetos_quitados[i] &= ~(1 << bit);
        break;
    case 1:
        g_objetos_quitados[i] |= 1 << bit;
        break;
    }
}

/* 0x80030E64: dibuja el POLY_GT4 p del objeto con Poligono_DibujaGrisGT4. Con
 * traslado_cuenta hasta 16 usa el valor traslado_cuenta * 8 + 0x7F; si no,
 * avanza traslado_brillo en aparece_ritmo, usa traslado_brillo >> 8 y la pagina
 * g_paginas_4bits[1] con la paleta 0xF0 + plantilla (x = 0x100). Al final deja
 * la pagina g_paginas_4bits[0] y la paleta 0xF0 + plantilla (x = 0). */
inline void Objeto_DibujaAparece(Objeto *o, POLY_GT4 *p)
{
    unsigned char v;

    if (o->traslado_cuenta <= 16) {
        v = (o->traslado_cuenta << 3) + 0x7F;
    } else {
        o->traslado_brillo += o->aparece_ritmo;
        v = o->traslado_brillo >> 8;
        p->tpage = g_paginas_4bits[1];
        p->clut = getClut(0x100, o->plantilla + 0xF0);
    }
    Poligono_DibujaGrisGT4(p, v);
    p->tpage = g_paginas_4bits[0];
    p->clut = (o->plantilla + 0xF0) << 6;
}

/* 0x80030F24: como Objeto_DibujaAparece pero al reves: mientras traslado_cuenta
 * pasa de desvanece_dura - 17 usa (desvanece_dura - traslado_cuenta) * 8 +
 * 0x7F; si no, baja traslado_brillo en desvanece_ritmo y usa traslado_brillo >>
 * 8 con la pagina g_paginas_4bits[1]. */
inline void Objeto_DibujaDesvanece(Objeto *o, POLY_GT4 *p)
{
    unsigned char v;

    if (o->desvanece_dura - 17 < o->traslado_cuenta) {
        v = ((o->desvanece_dura - o->traslado_cuenta) << 3) + 0x7F;
    } else {
        o->traslado_brillo -= o->desvanece_ritmo;
        v = o->traslado_brillo >> 8;
        p->tpage = g_paginas_4bits[1];
        p->clut = getClut(0x100, o->plantilla + 0xF0);
    }
    Poligono_DibujaGrisGT4(p, v);
    p->tpage = g_paginas_4bits[0];
    p->clut = (o->plantilla + 0xF0) << 6;
}

/* 0x80030FF0: cuenta las entradas seguidas de g_mapa.casillas_azar con el primer byte
 * distinto de 0 (desde la 1, hasta 6) y, si hay al menos 2, pasa los dos
 * primeros bytes de una de ellas, elegida al azar, a Objeto_PoneEnCasilla. */
inline void Objeto_PoneAlAzar(Objeto *o)
{
    int n;
    int k;

    n = 0;
    do {
        n++;
    } while (n < 6 && g_mapa.casillas_azar[n][0] != 0);
    if (n >= 2) {
        k = Azar_Entre(0, n - 1);
        Objeto_PoneEnCasilla(o, g_mapa.casillas_azar[k][0], g_mapa.casillas_azar[k][1]);
    }
}

/* 0x80031080: coloca el objeto en la casilla vecina de Kain en la direccion ataque_dato (con
 * ATAQUE_SALTA_A_KAIN) o ataque2_dato; DIR_NINGUNA es la opuesta a la de Kain (dir). Si la casilla
 * esta libre en g_ocupacion, lo mueve alli y le da esa direccion (con DIR_NINGUNA, la de Kain). */
inline void Objeto_PoneJuntoAKain(Objeto *o)
{
    int d;
    unsigned char r;
    unsigned char x;
    unsigned char y;

    if (o->ataque == ATAQUE_SALTA_A_KAIN) {
        d = o->ataque_dato;
    } else {
        d = o->ataque2_dato;
    }
    if (d == DIR_NINGUNA) {
        r = (g_kain->dir + 4) & 7;
    } else if (d < DIR_NINGUNA) {
        r = d;
    }
    x = g_kain->x + g_paso_x[r];
    y = g_kain->y + g_paso_y[r];
    if (g_ocupacion[x][y] == 0) {
        Objeto_PoneEnCasilla(o, x, y);
        if (d == DIR_NINGUNA) {
            o->dir = g_kain->dir;
        } else {
            o->dir = r;
        }
    }
}

/* 0x800311A8: dibuja el objeto con su POLY_GT4 de g_personajes_sprite[plantilla]: con
 * FASE_VA_AL_AZAR como Objeto_DibujaDesvanece y con FASE_LLEGA_AL_AZAR como Objeto_DibujaAparece
 * (las dos en linea). */
void Objeto_DibujaSaltoAzar(Objeto *o)
{
    POLY_GT4 *p;

    p = &g_personajes_sprite[o->plantilla].prim;
    if (o->fase == FASE_VA_AL_AZAR) {
        Objeto_DibujaDesvanece(o, p);
    } else if (o->fase == FASE_LLEGA_AL_AZAR) {
        Objeto_DibujaAparece(o, p);
    }
}

/* 0x800312E0: dibuja el objeto con su POLY_GT4 de g_personajes_sprite[plantilla]: con
 * FASE_VA_A_KAIN como Objeto_DibujaDesvanece y con FASE_LLEGA_A_KAIN como Objeto_DibujaAparece (las
 * dos en linea). */
void Objeto_DibujaSaltoKain(Objeto *o)
{
    POLY_GT4 *p;

    p = &g_personajes_sprite[o->plantilla].prim;
    if (o->fase == FASE_VA_A_KAIN) {
        Objeto_DibujaDesvanece(o, p);
    } else if (o->fase == FASE_LLEGA_A_KAIN) {
        Objeto_DibujaAparece(o, p);
    }
}

/* 0x80031418: cuando el contador traslado_cuenta (leido como short) llega a 0: en
 * FASE_LLEGA_AL_AZAR lo pasa a FASE_NINGUNA, pone ha_saltado = 1 y, si estaba por debajo de
 * OBJETO_ATURDIDO y no es PERSONAJE_MALEK_ESCENA, vuelve a OBJETO_ANDA; en FASE_VA_AL_AZAR lo lleva
 * a una casilla al azar de las de g_mapa.casillas_azar (si hay dos o mas), y pasa a
 * FASE_LLEGA_AL_AZAR con traslado_brillo = 0 y traslado_cuenta = aparece_dura. */
void Objeto_SaltaAlAzar(Objeto *o)
{
    if (o->fase == FASE_LLEGA_AL_AZAR) {
        if (o->traslado_cuenta == 0) {
            o->fase = FASE_NINGUNA;
            if (o->estado < OBJETO_ATURDIDO && o->tipo != PERSONAJE_MALEK_ESCENA) {
                o->estado = OBJETO_ANDA;
            }
            o->ha_saltado = 1;
        }
    } else if (o->fase == FASE_VA_AL_AZAR && o->traslado_cuenta == 0) {
        Objeto_PoneAlAzar(o);
        o->traslado_brillo = 0;
        o->fase = FASE_LLEGA_AL_AZAR;
        o->traslado_cuenta = o->aparece_dura;
    }
}

/* 0x80031528: paso de un objeto que se mueve junto a Kain. En FASE_LLEGA_A_KAIN espera a que
 * traslado_cuenta llegue a 0 y vuelve a FASE_NINGUNA (y a OBJETO_ANDA si estaba por debajo de
 * OBJETO_ATURDIDO). En FASE_VA_A_KAIN, con traslado_cuenta a 0, toma la direccion ataque_dato (con
 * ATAQUE_SALTA_A_KAIN) o ataque2_dato (DIR_NINGUNA, la contraria a la de Kain) y, si la casilla
 * junto a Kain en esa direccion esta libre en g_ocupacion, se mueve alli (Objeto_PoneEnCasilla)
 * mirando a esa direccion. Despues pasa a FASE_LLEGA_A_KAIN con traslado_cuenta = aparece_dura. */
void Objeto_SaltaJuntoAKain(Objeto *o)
{
    if (o->fase == FASE_LLEGA_A_KAIN) {
        if (o->traslado_cuenta == 0) {
            o->fase = FASE_NINGUNA;
            if (o->estado < OBJETO_ATURDIDO) {
                o->estado = OBJETO_ANDA;
            }
        }
        return;
    }
    if (o->fase != FASE_VA_A_KAIN || o->traslado_cuenta != 0) {
        return;
    }
    Objeto_PoneJuntoAKain(o);
    o->traslado_brillo = 0;
    o->fase = FASE_LLEGA_A_KAIN;
    o->traslado_cuenta = o->aparece_dura;
}

/* 0x800316B8: mueve obj a la casilla (x, y), salvo si su casilla actual en el mapa g_ocupacion es
 * la de Kain (NUMERO_KAIN): vacia la casilla vieja, pone su posicion en coma fija y deja su valor
 * numero en la casilla nueva. */
inline void Objeto_PoneEnCasilla(Objeto *obj, unsigned char x, unsigned char y)
{
    if (g_ocupacion[obj->x][obj->y] != NUMERO_KAIN) {
        g_ocupacion[obj->x][obj->y] = 0;
        obj->px = x << 21;
        obj->py = y << 21;
        obj->x = x;
        obj->y = y;
        g_ocupacion[x][y] = obj->numero;
    }
}

/* 0x80031734: crea en p un objeto nuevo copiando la plantilla del tipo de o
 * (g_mapa.plantillas[o->plantilla_crea]), con el numero n y MODO_PERSIGUE, y lo pone en la casilla
 * (x, y) de g_ocupacion. Suma 1 a o->creados y borra el bit de g_objetos_quitados. */
void Objeto_CreaCopia(Objeto *p, Objeto *o, int x, int y, int n)
{
    Objeto *q;

    q = &g_mapa.plantillas[o->plantilla_crea];
    *p = *q;
    p->modo = MODO_PERSIGUE;
    p->estado = OBJETO_ANDA;
    p->paso = 0;
    p->efecto = CUERPO_ENTERO;
    p->quitado = QUITADO_NO;
    p->anim = ANIM_ANDA;
    p->numero = n;
    p->espera = 1;
    p->espera_cuenta = 1;
    p->bit = 0;
    p->plantilla = o->plantilla_crea;
    p->creador = o->numero;
    o->creados++;
    p->fase = FASE_LLEGA_AL_AZAR;
    p->senal = -1;
    p->voz = 0xFFFF;
    p->traslado_cuenta = p->aparece_dura;
    p->banderas |= BANDERA_OCUPA;
    Objeto_PoneEnCasilla(p, x, y);
    Sonido_TocaEn(SONIDO_TELE, 0x400, x, y);
    Objeto_ApuntaQuitado(p->bit, 0);
}

/* 0x800318F8: vuelve a poner en juego el objeto o en la casilla (x, y): reinicia sus campos
 * (OBJETO_ANDA, FASE_LLEGA_AL_AZAR, traslado_cuenta = aparece_dura, BANDERA_OCUPA), guarda en
 * numero el valor d que deja en el mapa, lo mueve (Objeto_PoneEnCasilla) y borra su bit (que acaba
 * de poner a 0) de g_objetos_quitados. */
void Objeto_Reaparece(Objeto *o, int x, int y, int d)
{
    o->vida = 10;
    o->modo = MODO_PERSIGUE;
    o->espera = 1;
    o->espera_cuenta = 1;
    o->fase = FASE_LLEGA_AL_AZAR;
    o->estado = OBJETO_ANDA;
    o->paso = 0;
    o->efecto = CUERPO_ENTERO;
    o->quitado = QUITADO_NO;
    o->anim = ANIM_ANDA;
    o->bit = 0;
    o->senal = -1;
    o->traslado_cuenta = o->aparece_dura;
    o->banderas |= BANDERA_OCUPA;
    o->numero = d;
    Objeto_PoneEnCasilla(o, x, y);
    Objeto_ApuntaQuitado(o->bit, 0);
}

/* 0x80031A04: intenta hasta 5 veces elegir una casilla libre (en g_ocupacion y g_mapa.tipos) a
 * menos de 2 casillas del objeto o y, si la encuentra, crea en ella un objeto en la primera entrada
 * libre de g_mapa.objetos (OBJETO_FUERA u OBJETO_LIBRE) con Objeto_CreaCopia. Devuelve 1 si lo crea.
 * Los creadores y PERSONAJE_BABOSA parece que iban a usar su propia casilla, pero la condicion pide
 * ser a la vez de los primeros y la segunda, y no se cumple nunca. */
int Objeto_CreaCerca(Objeto *o, int segundo)
{
    int r;
    int i;
    int x;
    int y;
    Objeto *p;

    p = g_mapa.objetos;
    r = 2;
    if (o->tipo >= PERSONAJE_CREADOR && o->tipo <= PERSONAJE_CREADOR3 && o->tipo == PERSONAJE_BABOSA) {
        x = o->x;
        y = o->y;
    } else {
        for (i = 0; i < 5; i++) {
            x = Azar_Entre(o->x - r, r + o->x);
            y = Azar_Entre(o->y - r, r + o->y);
            if (x >= 0 && x < 80 && y >= 0 && y < 80) {
                if (g_ocupacion[x][y] != 0 || g_mapa.tipos[x][y] != CASILLA_LIBRE) {
                    x = -1;
                } else {
                    i = 5;
                }
            }
        }
    }
    if (x < 0) {
        return 0;
    }
    for (i = 0; i < 32; i++, p++) {
        if (p->estado == OBJETO_FUERA || p->estado == OBJETO_LIBRE) {
            Objeto_CreaCopia(p, o, x, y, i + 1);
            return 1;
        }
    }
    return 0;
}

/* 0x80031B98: borra el mapa g_ocupacion (80 x 80) y pone en OBJETO_FUERA los objetos del tipo t
 * (hasta el primer hueco libre). */
void Objeto_QuitaTipo(unsigned char t)
{
    Objeto *obj;
    int i;

    i = 0;
    Memoria_Borra(g_ocupacion, 0x1900);
    obj = g_mapa.objetos;
    for (; i < 32; i++) {
        if (obj->estado == OBJETO_LIBRE) {
            break;
        }
        if (obj->tipo == t) {
            obj->estado = OBJETO_FUERA;
        }
        obj++;
    }
}

/* 0x80031C1C: el objeto o muere o desaparece (OBJETO_FUERA) y queda de el a (quitado). Marca su bit
 * en g_objetos_quitados, elige cuanto dura el efecto (desvanece, sistema), resta 1 al objeto del
 * que depende (creador), enciende su bit senal (Senal_Cambia), cuenta la muerte (g_moebius_quedan y
 * muertes/mutilaciones de Kain) y dice su voz (voz_fin; 10000 es la llamada
 * Juego_HaceTransicion(VIDEO_ACT13)). Si llevaba un objeto (tesoro), lo deja en su casilla: la
 * entrada de g_mapa.recogidas con RECOGIDA_TESORO mas su sitio en g_mapa.tesoros. Al final gasta una
 * de las cuentas g_refuerzos1 o g_refuerzos0 si Objeto_CreaEnBorde lo permite. */
void Objeto_Desaparece(Objeto *o, int a)
{
    int voz;
    Objeto *q;
    int i;
    int k;

    voz = o->voz_fin;
    if (!(o->banderas & BANDERA_REAPARECE)) {
        Objeto_ApuntaQuitado(o->bit, 1);
    }
    o->estado = OBJETO_FUERA;
    o->efecto = CUERPO_ENTERO;
    o->quitado = a;
    if (o->tipo == PERSONAJE_OSITO) {
        o->quitado = QUITADO_NADA;
    }
    if ((o->tipo != PERSONAJE_FUENTE && o->tipo != PERSONAJE_OSITO && o->clase != CLASE_JEFE)
        || o->tipo == PERSONAJE_MORTANIUS || o->tipo == PERSONAJE_DEJOULE) {
        if (o->quitado == QUITADO_CUERPO || o->quitado == QUITADO_DESPELLEJADO) {
            o->desvanece = 0x80;
        }
        if (o->tipo == PERSONAJE_ESQUELETO_VERDE) {
            o->desvanece = 0x80;
            o->sistema = 0;
        } else {
            o->sistema = 0x3C;
        }
    }
    o->paso = g_personajes_pasos[o->plantilla][o->anim] - 1;
    if (o->creador != 0) {
        q = g_mapa.objetos + o->creador - 1;
        q->creados--;
    }
    if (o->senal != -1) {
        if (!(o->banderas & BANDERA_FANTASMA)) {
            Sonido_TocaUnlock();
        }
        Senal_Cambia(o->senal, SENAL_ENCIENDE);
        Senal_CompruebaFinal(1);
    }
    g_moebius_quedan--;
    if (!(o->banderas & BANDERA_FANTASMA)) {
        g_kain->muertes++;
        if (a != QUITADO_CUERPO) {
            g_kain->mutilaciones++;
        }
    }
    if (voz == 10000) {
        Juego_HaceTransicion(VIDEO_ACT13);
    } else if (voz != 0 && voz != 0xFFFF) {
        Voz_Encola(voz);
    }
    if (o->tesoro != 0) {
        for (i = 0; g_mapa.tesoros[i] != o->tesoro && i < 4; i++) {
        }
        if (i < 4) {
            k = i + RECOGIDA_TESORO;
            for (i = 0; g_mapa.recogidas[i].estado != k && i < 50; i++) {
            }
            g_mapa.recogidas[i].oculta = 0;
            g_mapa.recogidas[i].x = o->px >> 21;
            g_mapa.recogidas[i].y = o->py >> 21;
            if (g_ocupacion[o->x][o->y] != NUMERO_KAIN) {
                g_ocupacion[o->x][o->y] = 0;
            }
            if (g_mapa.tipos[o->x][o->y] == CASILLA_CHARCO) {
                g_mapa.tipos[o->x][o->y] = CASILLA_LIBRE;
            }
            g_sacude = 1;
        }
    }
    if (g_batalla != 0 && o->desvanece == 0) {
        if (o->tipo == PERSONAJE_OTTMAR) {
            Voz_Encola(0xD2);
            Voz_Encola(0x97);
        }
        if (o->bando != 0) {
            if (g_refuerzos1 != 0 && Objeto_CreaEnBorde(1) != 0) {
                g_refuerzos1--;
            }
        } else if (g_refuerzos0 != 0 && Objeto_CreaEnBorde(0) != 0) {
            g_refuerzos0--;
        }
    }
}
