#include "funciones.h"

/* 0x8004E31C: actualiza una entrada de g_efectos (empieza por su POLY_FT4 p): baja las cuentas
 * lento y espera_cuenta (espera_cuenta se recarga con espera, que toma espera_normal al acabar
 * lento); con EFECTO_SALE llama a Efecto_SigueLanzamiento y con EFECTO_VUELA avanza el paso (ciclo
 * de 54, 27 o 9 segun tipo) y elige el cuadro (tipo * 3 o la tabla g_vuelo_primero). Despues coloca
 * el poligono con su ficha y, si va a la izquierda (salvo PROYECTIL_FLECHA_IZQUIERDA y
 * PROYECTIL_FUEGO_IZQUIERDA), llama a Poligono_VolteaFT4. */
void Efecto_Anima(Efecto *e)
{
    POLY_FT4 *p;
    FichaCuadro *f;

    p = &e->prim;
    if (e->lento != 0) {
        if (--e->lento == 0) {
            e->espera = e->espera_normal;
        }
    }
    if (e->espera_cuenta != 0) {
        e->espera_cuenta = e->espera_cuenta - 1;
    } else {
        e->espera_cuenta = e->espera;
    }
    if (e->estado == EFECTO_SALE) {
        Efecto_SigueLanzamiento(e);
    }
    if (e->estado == EFECTO_VUELA) {
        if (e->persigue != 0) {
            Efecto_BuscaObjetivo(e);
        }
        Efecto_Avanza(e);
        e->paso++;
        if (e->tipo == PROYECTIL_CUERVO || e->tipo == PROYECTIL_CUERVO2) {
            e->paso %= 54;
        } else if (e->tipo == PROYECTIL_GAS) {
            e->paso %= 27;
        } else {
            e->paso %= 9;
        }
        if (e->tipo < PROYECTIL_AZIMUTH) {
            e->cuadro = e->paso / 3 + e->tipo * 3;
        } else if (e->tipo >= PROYECTIL_AZIMUTH && e->tipo < PROYECTIL_BARRIDO) {
            if (e->tipo == PROYECTIL_GAS) {
                e->cuadro = e->paso / 9 + g_vuelo_primero[e->tipo - PROYECTIL_AZIMUTH];
            } else {
                e->cuadro = e->paso / 3 + g_vuelo_primero[e->tipo - PROYECTIL_AZIMUTH];
            }
        }
    }
    if (e->cuadro >= 0) {
        f = e->fichas + e->cuadro;
        Poligono_ColocaCuadroFT4(p, e->px, e->py, f);
        if (e->dir >= DIR_ABAJO_IZQUIERDA && e->tipo != PROYECTIL_FLECHA_IZQUIERDA
               && e->tipo != PROYECTIL_FUEGO_IZQUIERDA) {
            Poligono_VolteaFT4(p, f->x, f->ancho);
        }
    }
}
