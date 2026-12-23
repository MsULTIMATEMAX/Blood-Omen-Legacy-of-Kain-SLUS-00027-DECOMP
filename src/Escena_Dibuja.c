#include "funciones.h"

/* 0x8002158C: dibuja todo lo que hay en el mapa, de atras adelante. Arma la
 * lista g_escena (Escena_ArmaLista, ordenada por y) y, fila a fila (32 pixeles),
 * dibuja lo que queda por encima, cada cosa con la funcion de su id (ELEMENTO_KAIN;
 * menos, un objeto; los demas ELEMENTO_, las demas tablas), y despues la tabla de
 * ordenacion de la fila (Pantalla_DibujaTabla). Luego lo que queda de la lista y 7
 * filas mas. Cada una o cinco vueltas (g_recogida_espera) mueve las animaciones. Al
 * final libera los bloques de sprites g_sistemas_libres que nadie ha usado. */
void Escena_Dibuja(int ot)
{
    ElementoEscena *e;
    int i;
    int y;
    int fila;
    int libres;
    unsigned char espera;

    fila = 0;
    e = g_escena;
    y = g_bufer->mapa.y + 16;
    for (i = 3; i >= 0; i--) {
        g_sistemas_usados[i] = 0;
    }
    g_salto_cuenta++;
    g_escena_cuantos = Escena_ArmaLista();
    i = 0;
    libres = (g_sistemas_libres[0] == 0) + (g_sistemas_libres[1] == 0) + (g_sistemas_libres[2] == 0)
        + (g_sistemas_libres[3] == 0);
    while (y < g_casillas_vista * 32) {
        for (; e->y < y && i < g_escena_cuantos; i++, e++) {
            if (e->id == ELEMENTO_KAIN && g_kain_oculto == 0) {
                Kain_Dibuja(ot);
            } else if (e->id < ELEMENTO_KAIN) {
                Objeto_Dibuja(e, ot);
            } else if (e->id & ELEMENTO_ZONA) {
                Zona_Dibuja(e->id - ELEMENTO_ZONA);
            } else if (e->id & ELEMENTO_RECOGIDA) {
                Recogida_Dibuja(e->id - ELEMENTO_RECOGIDA);
            } else if (e->id & ELEMENTO_EFECTO) {
                Efecto_Dibuja(e->id - ELEMENTO_EFECTO);
            } else if (e->id & ELEMENTO_LUZ) {
                Luz_Dibuja(e->id - ELEMENTO_LUZ);
            }
        }
        y += 32;
        Pantalla_DibujaTabla(&g_bufer->ot_uno[fila++]);
    }
    for (; i < g_escena_cuantos; i++, e++) {
        if (e->id < ELEMENTO_KAIN) {
            Objeto_Dibuja(e, ot);
        } else if (e->id & ELEMENTO_RECOGIDA) {
            Recogida_Dibuja(e->id - ELEMENTO_RECOGIDA);
        } else if (e->id & ELEMENTO_LUZ) {
            Luz_Dibuja(e->id - ELEMENTO_LUZ);
        } else if (e->id & ELEMENTO_ZONA) {
            Zona_Dibuja(e->id - ELEMENTO_ZONA);
        }
    }
    for (i = 0; i < 7; i++) {
        Pantalla_DibujaTabla(&g_bufer->ot_uno[fila]);
        fila++;
    }
    espera = g_recogida_espera;
    g_recogida_espera = espera - 1;
    if (espera == 0) {
        if (g_stoptime == 0) {
            g_recogida_espera = 1;
        } else {
            g_recogida_espera = 5;
        }
        Recogida_GiraObjeto();
        Recogida_MueveEnergiaMax();
        Recogida_MueveVidaMax();
        Recogida_BalanceaEnergia();
        Recogida_BalanceaVida();
    }
    if (g_jefe == JEFE_NUPRAPTOR) {
        Nupraptor_Avanza();
    }
    Efecto_DibujaChispas(ot);
    if (libres != (g_sistemas_usados[0] != 0) + (g_sistemas_usados[1] != 0) + (g_sistemas_usados[2] != 0)
        + (g_sistemas_usados[3] != 0)) {
        for (i = 0; i < 4; i++) {
            if (g_sistemas_libres[i] == 0 && g_sistemas_usados[i] == 0) {
                Objeto_QuitaParticulas(i);
                g_sistemas_libres[i] = 1;
            }
        }
    }
    if (g_salto_dado != 0) {
        g_salto_cuenta = 0;
        g_salto_dado = 0;
    }
}
