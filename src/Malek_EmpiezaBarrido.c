#include "funciones.h"

/* 0x80069858: prepara la entrada 63 de g_efectos (EFECTO_BARRIDO, poligono semitransparente con la
 * pagina de 8 bits en (0x380, 0) y la paleta 0x3530), apunta en g_malek_numero el sitio de Malek en
 * g_mapa.objetos y llama a Senal_Cambia(0x321, SENAL_ENCIENDE) y
 * Plano_PoneObjetivo(OBJETIVO_ORACULO). */
void Malek_EmpiezaBarrido(void)
{
    Efecto *e;
    Objeto *o;
    int i;

    o = g_mapa.objetos;
    i = 0;
    e = &g_efectos[63];
    e->fuerza = 0x1E;
    e->estado = EFECTO_BARRIDO;
    e->tipo_lanzador = PERSONAJE_MALEK;
    e->tipo = PROYECTIL_BARRIDO;
    e->lanzador = 0;
    e->prim.clut = 0x3530;
    e->prim.tpage = GetTPage(COLORES_8BITS, MEZCLA_SUMA_CUARTO, 0x380, 0);
    SetSemiTrans(&e->prim, 1);
    SetShadeTex(&e->prim, 0);
    e->fuerza = 0x14;
    e->avisado = 0;
    e->persigue = 0;
    e->cuadro = 0;
    e->dir = DIR_ABAJO;
    for (; i < 32; i++, o++) {
        if (o->tipo == PERSONAJE_MALEK) {
            g_malek_numero = i;
            i = 32;
        }
    }
    Senal_Cambia(0x321, SENAL_ENCIENDE);
    Plano_PoneObjetivo(OBJETIVO_ORACULO);
}
