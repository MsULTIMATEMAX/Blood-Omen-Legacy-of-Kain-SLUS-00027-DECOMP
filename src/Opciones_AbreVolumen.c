#include "funciones.h"

/* 0x8005C0A8: menu del volumen. Arriba y abajo eligen las voces (0), la musica (1) o salir (2);
 * izquierda y derecha bajan o suben el volumen elegido, que Audio_CalculaVolumenes aplica. Al
 * soltar esos botones suena una muestra: SONIDO_CHOIR2 o "GAME/MUSTEST.VAG", segun cual se ajusta. */
void Opciones_AbreVolumen(void)
{
    g_opcion_volumen = VOLUMEN_VOCES;
    g_volumen_sale = 0;
    Sonido_CargaSuelto("GAME/MUSTEST.VAG");
    PutDrawEnv(&g_bufer->draw);
    PutDispEnv(&g_bufer->disp);
    Opciones_CargaVolumen();
    Opciones_DibujaBarra(VOLUMEN_VOCES);
    Pantalla_CambiaBufer();
    Pantalla_CopiaVisible();
    Opciones_DibujaBarra(VOLUMEN_MUSICA);
    Pantalla_CambiaBufer();
    Pantalla_CopiaVisible();
    Opciones_DibujaVolumen();
    Pantalla_CambiaBufer();
    Pantalla_CopiaVisible();
    do {
        Mando_Lee();
        if (PULSADO(PADLup) && !(g_botones & PADLleft) && !(g_botones & PADLright)) {
            Sonido_TocaLatido();
            if (--g_opcion_volumen < 0) {
                g_opcion_volumen = VOLUMEN_SALIR;
            }
            Opciones_DibujaVolumen();
            Pantalla_CambiaBufer();
            Pantalla_CopiaVisible();
        } else if (PULSADO(PADLdown) && !(g_botones & PADLleft) && !(g_botones & PADLright)) {
            Sonido_TocaLatido();
            if (++g_opcion_volumen > VOLUMEN_SALIR) {
                g_opcion_volumen = VOLUMEN_VOCES;
            }
            Opciones_DibujaVolumen();
            Pantalla_CambiaBufer();
            Pantalla_CopiaVisible();
        } else if ((g_botones & PADLleft) && g_opcion_volumen != VOLUMEN_SALIR) {
            g_ajustes[g_opcion_volumen]--;
            if (g_ajustes[g_opcion_volumen] < 0) {
                g_ajustes[g_opcion_volumen] = 0;
            }
        } else if ((g_botones & PADLright) && g_opcion_volumen != VOLUMEN_SALIR) {
            g_ajustes[g_opcion_volumen]++;
            if (g_ajustes[g_opcion_volumen] > 100) {
                g_ajustes[g_opcion_volumen] = 100;
            }
        } else if (PULSADO(PAD_FIGURAS)) {
            if (g_opcion_volumen == VOLUMEN_SALIR) {
                g_volumen_sale = 1;
            }
        }
        if (g_volumen_dibujado[g_opcion_volumen] != g_ajustes[g_opcion_volumen] && g_opcion_volumen != VOLUMEN_SALIR) {
            g_volumen_dibujado[g_opcion_volumen] = g_ajustes[g_opcion_volumen];
            Opciones_DibujaBarra(g_opcion_volumen);
            Pantalla_CambiaBufer();
            Pantalla_CopiaVisible();
            Audio_CalculaVolumenes();
        }
        if (g_opcion_volumen == VOLUMEN_VOCES && g_botones != g_botones_antes && !(g_botones & PAD_CRUZ)) {
            Sonido_Toca(SONIDO_CHOIR2, 0x980, g_volumen_voz, g_volumen_voz);
        }
        if (g_opcion_volumen == VOLUMEN_MUSICA && g_botones != g_botones_antes && !(g_botones & PAD_CRUZ)) {
            Audio_EnciendeVoz(g_volumen_musica, 0x800);
        }
    } while (g_volumen_sale == 0);
    Audio_CalculaVolumenes();
}
