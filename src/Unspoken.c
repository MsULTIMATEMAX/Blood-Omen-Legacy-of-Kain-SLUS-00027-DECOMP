/* 0x8006CC98-0x8006D0C0: la lucha contra el Unspoken. */
#include "funciones.h"

unsigned char g_unspoken_muerto = 0; /* 1 cuando Unspoken ha caido */

/* 0x8006CC98: un paso del Unspoken (g_unspoken_objeto): lo esconde o lo ensena
 * (Unspoken_SeEsconde), mueve la vista (Unspoken_SacudeVista) y alterna dos fases
 * (g_unspoken_fase): en la 0, al agotarse g_unspoken_escondido (0xFA vueltas), aparece junto a Kain
 * y lo encara; en la 1, al agotarse g_unspoken_visible, pasa a OBJETO_ATACA2. En OBJETO_FUERA lanza
 * una vez Objeto_RecibeAtaque y, cuando su efecto vuelve a CUERPO_ENTERO, llama a
 * Partida_MenuGuarda y pone el video del final, Juego_HaceTransicion(VIDEO_ACT16). */
void Unspoken_Avanza(void)
{
    unsigned char dir[9] = { 0, 1, 2, 3, 4, 3, 2, 1, 0 };
    int x;
    int y;

    Unspoken_SeEsconde();
    Unspoken_SacudeVista();
    g_unspoken_objeto->modo = MODO_NADA;
    if (g_unspoken_objeto->estado == OBJETO_EMPUJADO) {
        g_unspoken_empujado = 1;
    }
    if (g_unspoken_objeto->estado == OBJETO_ANDA && g_unspoken_empujado != 0) {
        g_unspoken_fase = 1;
        g_unspoken_visible = 1;
        g_unspoken_empujado = 0;
    }
    switch (g_unspoken_fase) {
    case 1:
        g_unspoken_visible--;
        if (g_unspoken_visible == 0) {
            g_unspoken_objeto->estado = OBJETO_ATACA2;
            g_unspoken_objeto->anim = ANIM_ATACA2;
            g_unspoken_escondido = 0xFA;
            g_unspoken_fase = 0;
        }
        break;
    case 0:
        g_unspoken_escondido--;
        if (g_unspoken_escondido == 0) {
            x = Azar_Entre(-1, 1);
            y = Azar_Entre(-1, 1);
            Objeto_PoneEnCasilla(g_unspoken_objeto, g_kain->x + x, g_kain->y + y);
            Objeto_CentraEnCasilla(g_unspoken_objeto);
            g_unspoken_objeto->estado = OBJETO_ATACA;
            g_unspoken_objeto->anim = ANIM_ATACA;
            g_unspoken_objeto->ataque = ATAQUE_CERCA;
            g_unspoken_objeto->destino_x = g_kain->px >> 16;
            g_unspoken_objeto->destino_y = g_kain->py >> 16;
            g_unspoken_objeto->dir = Objeto_DaDireccion(g_unspoken_objeto->destino_x, g_unspoken_objeto->destino_y,
                                                     g_unspoken_objeto);
            g_unspoken_objeto->dir_anim = dir[g_unspoken_objeto->dir];
            g_unspoken_visible = 0xFA;
            g_unspoken_fase = 1;
        }
        break;
    }
    if (g_unspoken_objeto->estado == OBJETO_FUERA) {
        if (g_unspoken_objeto->efecto != CUERPO_ENTERO) {
            return;
        }
        if (g_unspoken_muerto == 0) {
            Objeto_RecibeAtaque(g_unspoken_objeto, CUERPO_REVIENTA, 0x96, 0);
            g_unspoken_muerto = 1;
        }
    }
    if (g_unspoken_objeto->efecto == CUERPO_ENTERO && g_unspoken_muerto == 1) {
        Partida_MenuGuarda();
        Juego_HaceTransicion(VIDEO_ACT16);
    }
}

/* 0x8006CF9C: borra BANDERA_INVISIBLE del Unspoken en OBJETO_ATACA con paso = 1 y se la pone en
 * OBJETO_ATACA2 con paso = 45; igual con BANDERA_INVULNERABLE (OBJETO_ATACA y paso = 13 /
 * OBJETO_ATACA2 y paso = 8). */
void Unspoken_SeEsconde(void)
{
    if (g_unspoken_objeto->estado == OBJETO_ATACA && g_unspoken_objeto->paso == 1) {
        g_unspoken_objeto->banderas &= ~BANDERA_INVISIBLE;
    } else if (g_unspoken_objeto->estado == OBJETO_ATACA2 && g_unspoken_objeto->paso == 45) {
        g_unspoken_objeto->banderas |= BANDERA_INVISIBLE;
    }
    if (g_unspoken_objeto->estado == OBJETO_ATACA && g_unspoken_objeto->paso == 13) {
        g_unspoken_objeto->banderas &= ~BANDERA_INVULNERABLE;
    } else if (g_unspoken_objeto->estado == OBJETO_ATACA2 && g_unspoken_objeto->paso == 8) {
        g_unspoken_objeto->banderas |= BANDERA_INVULNERABLE;
    }
}

/* 0x8006D07C: pone g_unspoken_fase a 1 y g_unspoken_visible y g_unspoken_escondido a
 * 0xFA, y borra las variables del temblor de Unspoken_SacudeVista y
 * g_unspoken_muerto. */
void Unspoken_Empieza(void)
{
    g_unspoken_fase = 1;
    g_unspoken_visible = 0xFA;
    g_unspoken_escondido = 0xFA;
    g_unspoken_sacude = 0;
    g_unspoken_sacude_paso = 0;
    g_unspoken_sacude_cuenta = 0;
    g_unspoken_muerto = 0;
}
