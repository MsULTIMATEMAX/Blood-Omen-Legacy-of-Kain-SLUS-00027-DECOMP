#include "funciones.h"

/* 0x80049024: anima el efecto g_efecto_kain (dibujo con Luz_Ilumina; PROPIO_REPEL sin color).
 * Cuenta lento y espera_cuenta; cuando espera_cuenta llega a 0 avanza el cuadro paso segun la tabla
 * g_propio_cuadros de su tipo. Al pasar del ultimo cuadro (g_propio_ultimo) lo termina (MARCHA_NO)
 * y, segun el tipo o el hechizo (g_hechizo), llama a la funcion que toca. Despues dibuja el cuadro
 * con Poligono_ColocaCuadroFT4 y con PROPIO_TELEPORT llama a Hechizo_TineKain. */
void Hechizo_AnimaPropio(void)
{
    int c;

    if (g_efecto_kain->tipo != PROPIO_REPEL) {
        Luz_Ilumina(3, 0, g_efecto_kain->px >> 21, g_efecto_kain->py >> 21, 0x10, 0x10, 0x10, ALUMBRA_CUADRO, 0);
    } else {
        Luz_Ilumina(3, 0, g_efecto_kain->px >> 21, g_efecto_kain->py >> 21, 0, 0, 0x1B, ALUMBRA_CUADRO, 0);
    }
    if (g_efecto_kain->lento != 0) {
        if (--g_efecto_kain->lento == 0) {
            g_efecto_kain->espera = g_efecto_kain->espera_normal;
        }
    }
    if (g_efecto_kain->espera_cuenta != 0) {
        g_efecto_kain->espera_cuenta--;
    } else {
        g_efecto_kain->espera_cuenta = g_efecto_kain->espera;
    }
    if (g_efecto_kain->espera_cuenta != 0) {
        return;
    }
    g_efecto_kain->paso++;
    g_efecto_kain->cuadro = g_propio_cuadros[g_efecto_kain->tipo][g_efecto_kain->paso] - 1;
    if (g_propio_ultimo[g_efecto_kain->tipo] < g_efecto_kain->paso) {
        g_efecto_kain->estado = MARCHA_NO;
        if (g_efecto_kain->tipo == PROPIO_REPEL) {
            g_repel = 0x500;
        } else if (g_hechizo == HECHIZO_TELEPORT) {
            Hechizo_HaceTeleport();
        } else if (g_hechizo == HECHIZO_STOPTIME) {
            Hechizo_FrenaObjetos(FRENA_EMPIEZA, 0);
        } else if (g_hechizo == HECHIZO_RESTORE) {
            Hechizo_CuraVida();
        } else if (g_hechizo == HECHIZO_ANTITOXN) {
            Hechizo_CuraVeneno();
        } else if (g_hechizo == HECHIZO_DEATHMIX) {
            Hechizo_MataTodos(0);
        } else if (g_hechizo == HECHIZO_BLSHOWER) {
            Hechizo_MataTodos(1);
        } else if (g_hechizo == HECHIZO_LITENING) {
            Hechizo_PreparaRayos();
        } else if (g_hechizo == HECHIZO_ENERBANK) {
            Hechizo_LlenaEnergia();
        } else if (g_hechizo == HECHIZO_LIGHT) {
            g_light = 0x4B0;
        }
    }
    if (g_hechizo == HECHIZO_HATE && g_efecto_kain->paso == 0x28) {
        g_hate = 0x258;
    }
    c = g_efecto_kain->cuadro;
    if (c >= 0 && g_efecto_kain->tipo != PROPIO_REPEL) {
        g_efecto_kain->prim.clut = 0x36F0;
        Poligono_ColocaCuadroFT4(&g_efecto_kain->prim, g_efecto_kain->px, g_efecto_kain->py,
                                 g_efecto_kain->fichas + c);
    }
    if (g_efecto_kain->tipo == PROPIO_TELEPORT) {
        Hechizo_TineKain();
    }
}
