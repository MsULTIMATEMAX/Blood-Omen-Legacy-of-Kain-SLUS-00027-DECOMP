/* 0x8006A720-0x8006AE68: Moebius: los ayudantes que llama, sus frases y lo que deja al irse. */
#include "funciones.h"

/* 0x8006A720: con Kain a 3 casillas o menos, Moebius (o, el primero de g_mapa.objetos) llama a los
 * de su zona, g_moebius_ayudantes[g_moebius_etapa]: pasa a OBJETO_SITIO, dice la voz que toca (0xBE
 * a 0xC0, g_moebius_voces) cuando g_moebius_habla lo pide y, en su cuadro 0x13, coloca cada objeto
 * pendiente en un hueco de g_mapa.objetos (libre o en OBJETO_FUERA sin desvanece) con
 * Objeto_CreaCopia, si su casilla esta libre. Al acabar la zona pone g_moebius_habla = 1. (primero
 * se apaga con el primer objeto, pero nadie lo mira despues.) */
void Moebius_LlamaAyudantes(Objeto *o)
{
    int j = 0;
    Objeto *p = g_mapa.objetos;
    int primero = 1;
    long voz[3] = { 0xBE, 0xBF, 0xC0 };
    Ayudantes *z;
    int i;

    z = &g_moebius_ayudantes[g_moebius_etapa];
    if (Kain_EstaCerca(o->x, o->y, 3) == 0) {
        return;
    }
    g_mapa.objetos[0].estado = OBJETO_SITIO;
    g_mapa.objetos[0].anim = ANIM_SITIO;
    g_mapa.objetos[0].dir = DIR_ABAJO;
    g_mapa.objetos[0].dir_anim = DIR_ABAJO;
    g_mapa.objetos[0].modo = MODO_SITIO;
    if (g_moebius_habla != 0) {
        Voz_Encola(voz[g_moebius_voces - 2]);
        g_moebius_habla = 0;
        g_moebius_voces++;
    }
    if (o->paso != 0x13) {
        return;
    }
    for (i = 0; i < 32; i++, p++) {
        if ((p->estado == OBJETO_FUERA && p->desvanece == 0) || p->estado == OBJETO_LIBRE) {
            o->plantilla_crea = z->tipo[j];
            if (g_ocupacion[z->x[j]][z->y[j]] == 0) {
                Objeto_CreaCopia(p, o, z->x[j], z->y[j], i + 1);
                g_moebius_quedan++;
                z->quedan--;
                j++;
                if (primero) {
                    primero = 0;
                }
                if (z->quedan == 0) {
                    g_moebius_habla = 1;
                    return;
                }
            }
        }
    }
}

/* 0x8006A95C: con Kain a 3 casillas o menos de Moebius (o): en la ultima etapa (g_moebius_etapa ==
 * 2), vencido ya el falso Kain (la plantilla 1), busca un hueco (Objeto_BuscaHueco), copia alli la
 * plantilla g_mapa.plantillas[0], que es el propio Moebius, la prepara para la lucha final
 * (OBJETO_ATACA, en (0x338, 0x418), con un punto de vida...), llama a Objeto_ApuntaQuitado y la
 * apunta en g_moebius_final y g_ocupacion. En la primera (-2) pone g_voz_escena = 10 y dice la voz
 * 0xBB; si no, Moebius pasa a OBJETO_FUERA y, si tiene senal, Senal_Cambia(senal, 1). */
void Moebius_SeVa(Objeto *o)
{
    if (Kain_EstaCerca(o->x, o->y, 3) == 0) {
        return;
    }
    if (g_moebius_etapa == 2) {
        Objeto_BuscaHueco();
        *g_hueco = g_mapa.plantillas[0];
        g_hueco->estado = OBJETO_ATACA;
        g_hueco->modo = MODO_PERSIGUE;
        g_hueco->paso = 0;
        g_hueco->efecto = CUERPO_ENTERO;
        g_hueco->quitado = QUITADO_NO;
        g_hueco->anim = ANIM_ATACA;
        g_hueco->numero = g_hueco_numero;
        g_hueco->espera = 1;
        g_hueco->espera_cuenta = 1;
        g_hueco->bit = 0;
        g_hueco->plantilla = 0;
        g_hueco->vida = 1;
        g_hueco->voz = 0xFFFF;
        g_hueco->fase = FASE_LLEGA_A_KAIN;
        g_hueco->px = 0x6700000;
        g_hueco->py = 0x8300000;
        g_hueco->traslado_cuenta = g_hueco->aparece_dura;
        Objeto_ApuntaQuitado(g_hueco->bit, 0);
        g_ocupacion[0x33][0x41] = g_hueco->numero;
        g_moebius_final = g_hueco;
    }
    if (g_moebius_etapa == -2) {
        g_voz_escena = 10;
        Voz_Encola(0xBB);
        return;
    }
    o->estado = OBJETO_FUERA;
    o->desvanece = 0x80;
    o->quitado = QUITADO_CUERPO;
    if (o->senal != 0) {
        Senal_Cambia(o->senal, SENAL_ENCIENDE);
    }
}

/* 0x8006AB50: devuelve 1 si (x, y) esta a n casillas o menos de g_kain (en
 * cada eje). */
int Kain_EstaCerca(int x, int y, int n)
{
    if (x >= g_kain->x - n && x <= g_kain->x + n &&
        y >= g_kain->y - n && y <= g_kain->y + n) {
        return 1;
    }
    return 0;
}

/* 0x8006ABB0: cuenta en g_moebius_quedan los objetos de g_mapa.objetos con bit distinto de 0xFFFF y
 * que no estan en OBJETO_FUERA. */
void Moebius_CuentaObjetos(void)
{
    Objeto *obj;
    int i;

    g_moebius_quedan = 0;
    obj = g_mapa.objetos;
    for (i = 0; i < 32; i++) {
        if (obj->bit != 0xFFFF && obj->estado != OBJETO_FUERA) {
            g_moebius_quedan++;
        }
        obj++;
    }
}

/* 0x8006AC18: inicia las tres entradas de g_moebius_ayudantes: la primera con tres
 * objetos (en (0x30, 0x13), (0x35, 0x13) y (0x33, 0x14)) y las otras dos con uno
 * (en (0x33, 0x2B) y (0x30, 0x43)). Los llaman los objetos con plantilla_crea = 1. */
void Moebius_PreparaAyudantes(void)
{
    Ayudantes *e;

    e = g_moebius_ayudantes;
    e->quedan = 3;
    e->tipo[0] = 1;
    e->tipo[1] = 1;
    e->tipo[2] = 1;
    e->x[0] = 0x30;
    e->y[0] = 0x13;
    e->x[1] = 0x35;
    e->y[1] = 0x13;
    e->x[2] = 0x33;
    e->y[2] = 0x14;
    e++;
    e->quedan = 1;
    e->tipo[0] = 1;
    e->x[0] = 0x33;
    e->y[0] = 0x2B;
    e++;
    e->quedan = 1;
    e->tipo[0] = 1;
    e->x[0] = 0x30;
    e->y[0] = 0x43;
    g_moebius_voces = 0;
    g_moebius_habla = 1;
    g_moebius_final = 0;
}

/* 0x8006ACEC: si el primer objeto de g_mapa.objetos esta a 20 casillas o menos de
 * Kain, encola voces segun g_moebius_voces (0 o 1) y g_moebius_etapa: con 0 y -2, las
 * voces 0xBC y 0xA4; con -1, la 0xBD. Cada vez suma 1 a g_moebius_voces. */
void Moebius_Habla(void)
{
    int near;
    int ox;
    int oy;

    ox = g_mapa.objetos[0].x;
    oy = g_mapa.objetos[0].y;
    near = 0;
    if (ox >= g_kain->x - 20 && ox <= g_kain->x + 20 && oy >= g_kain->y - 20) {
        near = oy <= g_kain->y + 20;
    }
    if (near && g_moebius_voces < 2) {
        switch (g_moebius_voces) {
        case 0:
            if (g_moebius_etapa == -2) {
                Voz_Encola(0xBC);
                Voz_Encola(0xA4);
                g_moebius_voces++;
                break;
            }
        case 1:
            if (g_moebius_etapa == -1) {
                Voz_Encola(0xBD);
                g_moebius_voces++;
            }
            break;
        }
    }
}

/* 0x8006ADF0: pone g_moebius_etapa segun n: 3, 4, 5, 6 y 16 dan -2, -1, 0, 1 y 2.
 * Con 3 y 4 ademas borra alcance del primer objeto. Otros valores no hacen nada. */
void Moebius_PoneEtapa(int n)
{
    Objeto *o;

    o = g_mapa.objetos;
    switch (n) {
    case 3:
        g_moebius_etapa = -2;
        o->alcance = 0;
        break;
    case 4:
        g_moebius_etapa = -1;
        o->alcance = 0;
        break;
    case 5:
        g_moebius_etapa = 0;
        break;
    case 6:
        g_moebius_etapa = 1;
        break;
    case 16:
        g_moebius_etapa = 2;
        break;
    }
}
