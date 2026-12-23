#include "funciones.h"

/* 0x8005E2A4: un paso de un efecto de las filas (lo llama Efecto_Dibuja, con g_nupraptor_fase menor
 * que 4). Avanza su cuadro (16 cuadros; 26 en FILA_GOLPEA_FIJA y FILA_GOLPEA, que al acabar lo
 * liberan) y pone su sitio en la textura: 32 x 32 de las tablas u y v en esos dos estados, y si no
 * una tira de 8. Lo mueve en y segun g_nupraptor_fase (181 veces la tabla vel); al llegar a la fila 19
 * o 30 encoge (FILA_SE_ACABA) y antes, a la 24 o 25, avisa una vez (g_nupraptor_pide_fila). Si en
 * FILA_SE_VE toca a Kain pasa a FILA_GOLPEA_FIJA o FILA_GOLPEA y lo golpea (Nupraptor_GolpeaConFila).
 * Nupraptor_DibujaFila lo coloca y lo dibuja. */
void Nupraptor_MueveFila(Efecto *e)
{
    POLY_FT4 *p = &e->prim;
    long vel[4] = { 200, -200, 200, -200 };
    long u[10] = { 64, 64, 64, 96, 96, 96, 0, 0, 0, 0 };
    long v[10] = { 0, 32, 64, 0, 32, 64, 0, 0, 0, 0 };
    int fila;
    int paso;

    e->cuadro++;
    if (e->cuadro > 15 && e->estado != FILA_GOLPEA_FIJA && e->estado != FILA_GOLPEA) {
        e->cuadro = 0;
    } else if (e->cuadro > 25 && (e->estado == FILA_GOLPEA_FIJA || e->estado == FILA_GOLPEA)) {
        e->estado = EFECTO_LIBRE;
        e->cuadro = 0;
    }
    if (e->estado == FILA_GOLPEA_FIJA) {
            e->prim.u0 = u[e->cuadro / 9];
            e->prim.v0 = v[e->cuadro / 9];
            e->prim.u1 = u[e->cuadro / 9] + 32;
            e->prim.v1 = v[e->cuadro / 9];
            e->prim.u2 = u[e->cuadro / 9];
            e->prim.v2 = v[e->cuadro / 9] + 32;
            e->prim.u3 = u[e->cuadro / 9] + 32;
            e->prim.v3 = v[e->cuadro / 9] + 32;
    } else if (e->estado == FILA_GOLPEA) {
            e->prim.u0 = u[(e->cuadro + 27) / 9];
            e->prim.v0 = v[(e->cuadro + 27) / 9];
            e->prim.u1 = u[(e->cuadro + 27) / 9] + 32;
            e->prim.v1 = v[(e->cuadro + 27) / 9];
            e->prim.u2 = u[(e->cuadro + 27) / 9];
            e->prim.v2 = v[(e->cuadro + 27) / 9] + 32;
            e->prim.u3 = u[(e->cuadro + 27) / 9] + 32;
            e->prim.v3 = v[(e->cuadro + 27) / 9] + 32;
    } else if (e->tipo == PROYECTIL_FILA_FIJA) {
            e->prim.u0 = (e->cuadro >> 1) * 32;
            e->prim.v0 = 0xA8;
            e->prim.u1 = (e->cuadro >> 1) * 32 + 31;
            e->prim.v1 = 0xA8;
            e->prim.u2 = (e->cuadro >> 1) * 32;
            e->prim.v2 = 0xC8;
            e->prim.u3 = (e->cuadro >> 1) * 32 + 31;
            e->prim.v3 = 0xC8;
    } else {
            e->prim.u0 = (e->cuadro >> 1) * 32;
            e->prim.v0 = 0x88;
            e->prim.u1 = (e->cuadro >> 1) * 32 + 31;
            e->prim.v1 = 0x88;
            e->prim.u2 = (e->cuadro >> 1) * 32;
            e->prim.v2 = 0xA8;
            e->prim.u3 = (e->cuadro >> 1) * 32 + 31;
            e->prim.v3 = 0xA8;
    }
    fila = ((e->py >> 16) + 16) >> 5;
    paso = vel[g_nupraptor_fase] * 181;
    if (g_nupraptor_fase & 1) {
        if (fila < 19 && e->estado != FILA_SE_ACABA) {
            BRILLO(e) = 0x30;
            e->estado = FILA_SE_ACABA;
        } else if (fila < 24) {
            if (e->avisado == 0) {
                e->avisado = 1;
                g_nupraptor_pide_fila = 1;
            }
        }
    } else {
        if (fila >= 30 && e->estado != FILA_SE_ACABA) {
            BRILLO(e) = 0x30;
            e->estado = FILA_SE_ACABA;
        } else if (fila >= 25) {
            if (e->avisado == 0) {
                e->avisado = 1;
                g_nupraptor_pide_fila = 1;
            }
        }
    }
    if (Nupraptor_FilaTocaAKain(e->px >> 16, fila * 32) != 0 && e->estado == FILA_SE_VE) {
        if (e->tipo == PROYECTIL_FILA) {
            e->estado = FILA_GOLPEA;
            e->prim.u0 = u[(e->cuadro + 27) / 9];
            e->prim.v0 = v[(e->cuadro + 27) / 9];
            e->prim.u1 = u[(e->cuadro + 27) / 9] + 32;
            e->prim.v1 = v[(e->cuadro + 27) / 9];
            e->prim.u2 = u[(e->cuadro + 27) / 9];
            e->prim.v2 = v[(e->cuadro + 27) / 9] + 32;
            e->prim.u3 = u[(e->cuadro + 27) / 9] + 32;
            e->prim.v3 = v[(e->cuadro + 27) / 9] + 32;
            CUENTA(e) = 0;
        } else {
            e->estado = FILA_GOLPEA_FIJA;
            e->prim.u0 = u[e->cuadro / 9];
            e->prim.v0 = v[e->cuadro / 9];
            e->prim.u1 = u[e->cuadro / 9] + 32;
            e->prim.v1 = v[e->cuadro / 9];
            e->prim.u2 = u[e->cuadro / 9];
            e->prim.v2 = v[e->cuadro / 9] + 32;
            e->prim.u3 = u[e->cuadro / 9] + 32;
            e->prim.v3 = v[e->cuadro / 9] + 32;
        }
        e->cuadro = 0;
        if (g_kain->empuje <= 0) {
            Nupraptor_GolpeaConFila(e);
        }
    }
    e->py += paso;
    Nupraptor_DibujaFila(e, p);
}
