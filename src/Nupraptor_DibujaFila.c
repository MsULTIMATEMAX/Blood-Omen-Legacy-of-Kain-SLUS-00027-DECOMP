#include "funciones.h"

/* 0x8005EC74: coloca el POLY_FT4 p del efecto e (Poligono_ColocaFT4, tamano 32 a escala g_escala) y
 * llama a Luz_Ilumina en su casilla (con PROYECTIL_FILA_FIJA o si no esta en FILA_APAGADA). Segun
 * el estado: FILA_SE_APAGA y FILA_SE_ACABA encogen con Jefe_DibujaDesvanece (BRILLO baja hasta 0;
 * FILA_SE_ACABA lo libera y PROYECTIL_FILA pasa a FILA_APAGADA con 48 de espera); FILA_VUELVE y
 * FILA_EMPIEZA crecen con Jefe_DibujaAparece (BRILLO sube hasta 0 y pasa a FILA_SE_VE); con los
 * demas, salvo EFECTO_LIBRE, cuenta la espera persigue (al acabar, de FILA_SE_VE pasa a
 * FILA_SE_APAGA y si no a FILA_VUELVE) y lo dibuja. */
void Nupraptor_DibujaFila(Efecto *e, POLY_FT4 *p)
{
    Poligono_ColocaFT4(p, e->px, e->py, (g_escala << 5) >> 12, (g_escala << 5) >> 12, 0);
    if (e->tipo == PROYECTIL_FILA_FIJA) {
        Luz_Ilumina(3, 3, e->px >> 21, e->py >> 21, 0, 31, 0, ALUMBRA_CUADRO, 0);
    } else if (e->estado != FILA_APAGADA) {
        Luz_Ilumina(3, 3, e->px >> 21, e->py >> 21, 30, 0, 25, ALUMBRA_CUADRO, 0);
    }
    if (e->estado == FILA_SE_APAGA || e->estado == FILA_SE_ACABA) {
        Jefe_DibujaDesvanece(p, BRILLO(e), 0);
        if (--BRILLO(e) == 0) {
            if (e->estado == FILA_SE_ACABA) {
                e->estado = EFECTO_LIBRE;
            } else if (e->tipo == PROYECTIL_FILA) {
                e->estado = FILA_APAGADA;
                CUENTA(e) = 0x30;
            }
        }
    } else if (e->estado == FILA_VUELVE || e->estado == FILA_EMPIEZA) {
        Jefe_DibujaAparece(p, BRILLO(e), 0);
        if (++BRILLO(e) == 0) {
            if (e->tipo == PROYECTIL_FILA) {
                CUENTA(e) = 0x30;
            }
            e->estado = FILA_SE_VE;
        }
    } else if (e->estado != EFECTO_LIBRE) {
        if (CUENTA(e) != 0) {
            CUENTA(e)--;
            if (CUENTA(e) == 0) {
                if (e->estado == FILA_SE_VE) {
                    e->estado = FILA_SE_APAGA;
                    BRILLO(e) = 0x30;
                } else {
                    e->estado = FILA_VUELVE;
                    BRILLO(e) = -0x2F;
                }
            }
        }
        DrawPrim(p);
    }
}
