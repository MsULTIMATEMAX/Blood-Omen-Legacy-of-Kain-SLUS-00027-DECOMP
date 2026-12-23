/* 0x8004EAAC-0x8004ED94: las batallas entre dos bandos del mapa 44. */
#include "funciones.h"

/* 0x8004EAAC: 1 si los personajes del tipo dado son del bando 1 (g_bando1_tipos). */
inline int Batalla_EsDelBando1(unsigned char tipo)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (tipo == g_bando1_tipos[i]) {
            return 1;
        }
    }
    return 0;
}

/* 0x8004EAE4: escribe el modo de la batalla (depuracion) y crea sus primeros
 * personajes en el borde de la vista (Objeto_CreaEnBorde): modo 0, tres del bando 0 y dos
 * del 1; modo 1, Batalla_CreaPrimero y tres de cada bando; modo 2, seis del bando 1. */
inline void Batalla_Empieza(void)
{
    int i;

    printf("Section Spawning for section! Interval = %d\n", g_batalla_modo);
    switch (g_batalla_modo) {
    case 0:
        for (i = 0; i < 2; i++) {
            Objeto_CreaEnBorde(0);
            Objeto_CreaEnBorde(1);
        }
        Objeto_CreaEnBorde(0);
        break;
    case 1:
        Batalla_CreaPrimero();
        for (i = 0; i < 3; i++) {
            Objeto_CreaEnBorde(0);
            Objeto_CreaEnBorde(1);
        }
        break;
    case 2:
        for (i = 0; i < 6; i++) {
            Objeto_CreaEnBorde(1);
        }
        break;
    }
}

/* 0x8004EBD0: reparte las 10 plantillas de g_mapa.personajes (0xFF = ninguna) en dos
 * listas, la del bando 1 (g_bando1, con g_bando1_cuantas) y la del 0 (g_bando0, con
 * g_bando0_cuantas). Los refuerzos de cada bando salen de g_batalla_refuerzos, segun el
 * modo. Acaba con Batalla_Empieza. */
void Batalla_Prepara(void)
{
    int i;
    int na;
    int nb;

    nb = 0;
    na = 0;
    for (i = 0; i < 10; i++) {
        if (g_mapa.personajes[i] == 0xFF) {
            continue;
        }
        if (Batalla_EsDelBando1(g_mapa.personajes[i])) {
            g_bando1[na] = i;
            na++;
        } else {
            g_bando0[nb] = i;
            nb++;
        }
    }
    g_bando1_cuantas = na;
    g_bando0_cuantas = nb;
    g_refuerzos0 = g_batalla_refuerzos[g_batalla_modo][0];
    g_refuerzos1 = g_batalla_refuerzos[g_batalla_modo][1];
    Batalla_Empieza();
}
