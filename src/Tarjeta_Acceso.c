/* 0x8006D4A0-0x8006E10C: las tarjetas de memoria: sus eventos, su estado, y leer y escribir la
 * partida. */
#include "funciones.h"

long g_evento_sw_fin; /* evento de la tarjeta, fin de la operacion (SwCARD, EvSpIOE) */
long g_evento_sw_error; /* evento de la tarjeta, error (SwCARD, EvSpERROR) */
long g_evento_sw_tiempo; /* evento de la tarjeta, tiempo agotado (SwCARD, EvSpTIMOUT) */
long g_evento_sw_nueva; /* evento de la tarjeta, tarjeta nueva (SwCARD, EvSpNEW) */
long g_evento_hw_fin; /* evento del hardware de la tarjeta, fin (HwCARD, EvSpIOE) */
long g_evento_hw_error; /* evento del hardware de la tarjeta, error (HwCARD, EvSpERROR) */
long g_evento_hw_tiempo; /* evento del hardware de la tarjeta, tiempo agotado (HwCARD, EvSpTIMOUT) */
long g_evento_hw_nueva; /* evento del hardware de la tarjeta, tarjeta nueva (HwCARD, EvSpNEW) */

/* 0x8006D4A0: abre los 8 eventos de la tarjeta de memoria. */
void Tarjeta_AbreEventos(void)
{
    g_evento_sw_fin = OpenEvent(SwCARD, EvSpIOE, EvMdNOINTR, 0);
    g_evento_sw_error = OpenEvent(SwCARD, EvSpERROR, EvMdNOINTR, 0);
    g_evento_sw_tiempo = OpenEvent(SwCARD, EvSpTIMOUT, EvMdNOINTR, 0);
    g_evento_sw_nueva = OpenEvent(SwCARD, EvSpNEW, EvMdNOINTR, 0);
    g_evento_hw_fin = OpenEvent(HwCARD, EvSpIOE, EvMdNOINTR, 0);
    g_evento_hw_error = OpenEvent(HwCARD, EvSpERROR, EvMdNOINTR, 0);
    g_evento_hw_tiempo = OpenEvent(HwCARD, EvSpTIMOUT, EvMdNOINTR, 0);
    g_evento_hw_nueva = OpenEvent(HwCARD, EvSpNEW, EvMdNOINTR, 0);
}

/* 0x8006D598: cierra los 8 eventos de la tarjeta de memoria. */
void Tarjeta_CierraEventos(void)
{
    CloseEvent(g_evento_sw_fin);
    CloseEvent(g_evento_sw_error);
    CloseEvent(g_evento_sw_tiempo);
    CloseEvent(g_evento_sw_nueva);
    CloseEvent(g_evento_hw_fin);
    CloseEvent(g_evento_hw_error);
    CloseEvent(g_evento_hw_tiempo);
    CloseEvent(g_evento_hw_nueva);
}

/* 0x8006D610: mira las dos ranuras de tarjeta de memoria (Tarjeta_MiraPuerto con
 * 0 y 0x10) y guarda cada resultado si no es 6. */
inline void Tarjeta_MiraRanuras(void)
{
    int r;

    Tarjeta_ActivaEventos();
    r = Tarjeta_MiraPuerto(0);
    if (r != TARJETA_LA_MISMA) {
        g_tarjeta1 = r;
    }
    r = Tarjeta_MiraPuerto(0x10);
    if (r != TARJETA_LA_MISMA) {
        g_tarjeta2 = r;
    }
    Tarjeta_DesactivaEventos();
}

/* 0x8006D670: mira la tarjeta del puerto chan (0 o 0x10). Si Tarjeta_PideEstado devuelve
 * TARJETA_FALLA o TARJETA_SIN_FORMATO, devuelve eso. Si ya hay partida (se abre para leer),
 * TARJETA_TIENE. Si no se puede crear el archivo (1 bloque), TARJETA_LLENA. Si se puede, lo borra
 * otra vez y devuelve 4 (hay sitio). */
long Tarjeta_MiraPuerto(long chan)
{
    long r;
    long fd;

    r = Tarjeta_PideEstado(chan);
    if (r != TARJETA_FALLA && r != TARJETA_SIN_FORMATO) {
        if ((fd = open(chan ? g_partida_nombre2 : g_partida_nombre1, O_RDONLY)) != -1) {
            close(fd);
            return TARJETA_TIENE;
        }
        if ((fd = open(chan ? g_partida_nombre2 : g_partida_nombre1, O_CREAT | (1 << 16))) == -1) {
            return TARJETA_LLENA;
        }
        close(fd);
        delete(chan ? g_partida_nombre2 : g_partida_nombre1);
        return TARJETA_CABE;
    }
    return r;
}

/* 0x8006D758: carga la partida de la ranura g_ranura. Si el estado de la ranura no es TARJETA_TIENE
 * (TARJETA_NUEVA y TARJETA_LA_MISMA cuentan como ella), vuelve a mirar las dos ranuras
 * (Tarjeta_MiraRanuras). Con g_partida_solo_cabecera lee solo la cabecera (0x100 bytes); si no, lee
 * la partida entera (0x2000 bytes) en g_partida y, si cabecera no es 0, copia su cabecera a
 * g_tarjeta_cabecera. Devuelve 1 si lo consigue y 0 si no. */
signed char Partida_Lee(unsigned char cabecera)
{
    long r;
    long fd;
    char *name;

    if (g_ranura == 2) {
        r = g_tarjeta2;
        name = g_partida_nombre2;
    } else {
        r = g_tarjeta1;
        name = g_partida_nombre1;
    }
    if (r == TARJETA_NUEVA || r == TARJETA_LA_MISMA) {
        r = TARJETA_TIENE;
    }
    if (r != TARJETA_TIENE) {
        Tarjeta_MiraRanuras();
        if (g_ranura == 2) {
            r = g_tarjeta2;
            name = g_partida_nombre2;
        } else {
            r = g_tarjeta1;
            name = g_partida_nombre1;
        }
        if (r != TARJETA_TIENE) {
            return 0;
        }
    }
    fd = open(name, O_RDONLY);
    if (fd == -1) {
        return 0;
    }
    if (g_partida_solo_cabecera == 0) {
        if (read(fd, g_partida, 0x2000) != 0x2000) {
            close(fd);
            return 0;
        }
        if (cabecera) {
            g_tarjeta_cabecera = *(CabeceraTarjeta *)g_partida;
        }
    } else if (read(fd, g_partida, 0x100) != 0x100) {
        close(fd);
        return 0;
    }
    close(fd);
    return 1;
}

/* 0x8006D934: activa los 8 eventos de la tarjeta de memoria. */
void Tarjeta_ActivaEventos(void)
{
    EnableEvent(g_evento_sw_fin);
    EnableEvent(g_evento_sw_error);
    EnableEvent(g_evento_sw_tiempo);
    EnableEvent(g_evento_sw_nueva);
    EnableEvent(g_evento_hw_fin);
    EnableEvent(g_evento_hw_error);
    EnableEvent(g_evento_hw_tiempo);
    EnableEvent(g_evento_hw_nueva);
}

/* 0x8006D9AC: desactiva los 8 eventos de la tarjeta de memoria. */
void Tarjeta_DesactivaEventos(void)
{
    DisableEvent(g_evento_sw_fin);
    DisableEvent(g_evento_sw_error);
    DisableEvent(g_evento_sw_tiempo);
    DisableEvent(g_evento_sw_nueva);
    DisableEvent(g_evento_hw_fin);
    DisableEvent(g_evento_hw_error);
    DisableEvent(g_evento_hw_tiempo);
    DisableEvent(g_evento_hw_nueva);
}

/* 0x8006DA24: guarda la partida (g_partida, 0x2000 bytes = un bloque) en la
 * ranura g_ranura. Antes mira las dos ranuras (Tarjeta_MiraRanuras). Si el
 * archivo ya existe (5) lo abre para escribir; si cabe (4) lo crea. Devuelve 1
 * si se escribio todo y 0 si no. */
signed char Partida_Escribe(void)
{
    long r;
    long fd;
    char *name;

    Tarjeta_MiraRanuras();
    if (g_ranura == 2) {
        r = g_tarjeta2;
        name = g_partida_nombre2;
    } else {
        r = g_tarjeta1;
        name = g_partida_nombre1;
    }
    if (r != TARJETA_CABE && r != TARJETA_TIENE) {
        return 0;
    }
    if (r == TARJETA_TIENE) {
        fd = open(name, O_WRONLY);
        if (fd == -1) {
            return 0;
        }
    } else if (r == TARJETA_CABE) {
        fd = open(name, O_CREAT | (1 << 16));
        if (fd == -1) {
            return 0;
        }
        close(fd);
        fd = open(name, O_WRONLY);
        if (fd == -1) {
            return 0;
        }
    }
    if (write(fd, g_partida, 0x2000) != 0x2000) {
        close(fd);
        return 0;
    }
    close(fd);
    return 1;
}

/* 0x8006DB90: espera a que llegue uno de los cuatro eventos SwCARD y dice
 * cual: 0 fin de E/S, 1 error, 2 tiempo agotado, 3 tarjeta nueva. */
inline long Tarjeta_EsperaSw(void)
{
    while (1) {
        if (TestEvent(g_evento_sw_fin) == 1) {
            return LLEGA_FIN;
        }
        if (TestEvent(g_evento_sw_error) == 1) {
            return LLEGA_ERROR;
        }
        if (TestEvent(g_evento_sw_tiempo) == 1) {
            return LLEGA_TIEMPO;
        }
        if (TestEvent(g_evento_sw_nueva) == 1) {
            return LLEGA_NUEVA;
        }
    }
}

/* 0x8006DC04: como Tarjeta_EsperaSw, pero con los cuatro eventos HwCARD. Cada
 * 5000 vueltas sin respuesta reinicia la tarjeta (_new_card, _card_clear) y
 * espera un cuadro. */
inline long Tarjeta_EsperaHw(void)
{
    int i;

    i = 0;
    while (1) {
        if (TestEvent(g_evento_hw_fin) == 1) {
            return LLEGA_FIN;
        }
        if (TestEvent(g_evento_hw_error) == 1) {
            return LLEGA_ERROR;
        }
        if (TestEvent(g_evento_hw_tiempo) == 1) {
            return LLEGA_TIEMPO;
        }
        if (TestEvent(g_evento_hw_nueva) == 1) {
            return LLEGA_NUEVA;
        }
        if (++i > 5000) {
            _new_card();
            i = 0;
            _card_clear(0);
            VSync(0);
        }
    }
}

/* 0x8006DCB4: consulta los 8 eventos de la tarjeta de memoria. */
inline void Tarjeta_ConsultaEventos(void)
{
    TestEvent(g_evento_sw_fin);
    TestEvent(g_evento_sw_error);
    TestEvent(g_evento_sw_tiempo);
    TestEvent(g_evento_sw_nueva);
    TestEvent(g_evento_hw_fin);
    TestEvent(g_evento_hw_error);
    TestEvent(g_evento_hw_tiempo);
    TestEvent(g_evento_hw_nueva);
}

/* 0x8006DD2C: estado de la tarjeta del puerto chan. Pide su informacion
 * (_card_info, hasta 6 intentos). Devuelve 1 si hay error o tiempo agotado; si
 * es una tarjeta nueva, la reinicia y la lee (_card_load): 8 si sigue siendo
 * nueva, 1 si falla, 3 si va bien; si no, la lee: 8, 1 o 6. Las tres funciones
 * inline de arriba tienen aqui su copia (el original no las llama). */
long Tarjeta_PideEstado(long chan)
{
    long ret;
    long r;
    int i;

    i = 0;
    Tarjeta_ConsultaEventos();
    do {
        _card_info(chan);
        ret = Tarjeta_EsperaSw();
        Tarjeta_ConsultaEventos();
    } while (i++ < 5 && (ret == LLEGA_ERROR || ret == LLEGA_TIEMPO));
    if (ret == LLEGA_ERROR || ret == LLEGA_TIEMPO) {
        return TARJETA_FALLA;
    }
    if (ret == LLEGA_NUEVA) {
        _card_clear(chan);
        VSync(0);
        Tarjeta_EsperaHw();
        Tarjeta_ConsultaEventos();
        _card_load(chan);
        r = Tarjeta_EsperaSw();
        if (r == LLEGA_NUEVA) {
            return TARJETA_SIN_FORMATO;
        }
        if (r == LLEGA_ERROR || r == LLEGA_TIEMPO) {
            return TARJETA_FALLA;
        }
        return TARJETA_NUEVA;
    }
    if (ret == LLEGA_FIN) {
        Tarjeta_ConsultaEventos();
        _card_load(chan);
        r = Tarjeta_EsperaSw();
        if (r == LLEGA_NUEVA) {
            return TARJETA_SIN_FORMATO;
        }
        if (r == LLEGA_ERROR || r == LLEGA_TIEMPO) {
            return TARJETA_FALLA;
        }
    }
    return TARJETA_LA_MISMA;
}
