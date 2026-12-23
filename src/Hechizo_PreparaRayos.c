#include "funciones.h"

/* Se puede elegir el objeto o de la entrada e. */
#define VALE(e, o) ((e)->id < ELEMENTO_KAIN && (o)->efecto == CUERPO_ENTERO \
                    && !((o)->banderas & (BANDERA_TRAMPA | BANDERA_INVULNERABLE)) && (o)->clase != CLASE_JEFE \
                    && (o)->estado != OBJETO_CAE && (o)->estado != OBJETO_FUERA)

/* 0x800446FC: prepara los 8 rayos de LITENING, g_rayos (Hechizo_AnimaPropio): a
 * cada objeto de la lista g_escena que se pueda elegir le toca uno (con mas de
 * 8, los demas quitan el sitio a otro al azar) y los que sobran (id 0x7FFF) caen
 * en una casilla al azar de la zona visible, con 20 puntos cada 49 pixeles de
 * alto. La forma de cada punto y la pausa de cada rayo (10 a 30) son al azar.
 * Despues los baraja y pone en marcha la cuenta (g_rayos_espera, g_rayos_hechos y
 * g_rayos_cuenta). */
void Hechizo_PreparaRayos(void)
{
    Rayo tmp;
    ElementoEscena *e;
    Rayo *q;
    Objeto *o;
    int i;
    int j;
    unsigned char n;
    unsigned char k;
    long x;
    long y;

    e = g_escena;
    q = g_rayos;
    n = 0;
    for (i = 0; i < g_escena_cuantos; i++, e++) {
        o = &g_mapa.objetos[e->id];
        if (VALE(e, o)) {
            n++;
        }
    }
    if (n > 8) {
        n = 8;
    }
    k = 0;
    e = g_escena;
    for (i = 0; i < g_escena_cuantos; e++, i++) {
        o = &g_mapa.objetos[e->id];
        if (k < n && VALE(e, o)) {
            g_rayos[k].id = e->id;
            k++;
        } else if (VALE(e, o)) {
            j = rand() % n;
            g_rayos[j].id = e->id;
        }
    }
    for (i = k; i < 8; i++) {
        g_rayos[i].id = 0x7FFF;
    }
    for (i = 0; i < 8; q++, i++) {
        if (q->id == 0x7FFF) {
            x = Azar_Entre(g_vista_x, g_vista_x + g_casillas_vista) << 21;
            y = Azar_Entre(g_vista_y, g_vista_y + g_casillas_vista) << 21;
            q->x = x;
        }
        for (j = 0; j < 19; j++) {
            if (q->id == 0x7FFF) {
                q->y[j] = y - (((20 - j) * 49) << 16);
            }
            q->forma[j] = rand() % 3;
            q->lado[j] = rand() & 1;
        }
        if (q->id != 0x7FFF) {
            q->con_objeto = 1;
        } else {
            q->con_objeto = 0;
            q->y[19] = y - (49 << 16);
        }
        q->activa = 0;
        q->forma[19] = 3;
        q->lado[19] = rand() & 1;
        q->puntos = 0;
        q->paso = 0;
        q->pausa = Azar_Entre(10, 30);
        g_rayos_cuenta += q->pausa;
    }
    for (i = 0; i < 8; i++) {
        j = Azar_Entre(0, 7);
        tmp = g_rayos[i];
        g_rayos[i] = g_rayos[j];
        g_rayos[j] = tmp;
    }
    g_rayos_espera = 1;
    g_rayos_hechos = 0;
    g_rayos_cuenta = g_rayos_cuenta - g_rayos[0].pausa + 0x29;
}
