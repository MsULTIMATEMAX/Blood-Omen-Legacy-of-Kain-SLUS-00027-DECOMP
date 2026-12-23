#include "funciones.h"

/* 0x80042F68: usa el hechizo o el objeto elegido, g_hechizo. Falla (Sonido_TocaClic) si no hay
 * energia (g_hechizo_coste) ni cargas (g_hechizo_cargas), si Kain esta ocupado (KAIN_GOLPEA o
 * KAIN_HECHIZO, empuje, CONJURO_NINGUNO) o si su efecto anterior sigue. Si no, descuenta la energia
 * (CONTROL, 0xB, la gasta al alcanzar a alguien) o una carga y lo lanza: Efecto_LanzaKain, o
 * Hechizo_EmpiezaPropio si actua sobre Kain. Estos no valen siempre: LITENING (7) no, bajo techo;
 * HATE (0) no, con un jefe (a los dos les devuelve la energia); TELEPORT (0xC) no, donde lo dice
 * g_sin_teleport, y en los demas sitios pregunta antes (Partida_MuestraAviso). `g_hechizo ==
 * HECHIZO_STUN` va dentro del corchete tambien en el original: lee siempre la entrada 0 de
 * g_hechizo_propio, que vale 1, y por eso no se nota. */
void Hechizo_Usa(void)
{
    if ((((g_kain->energia >= g_hechizo_coste[g_hechizo] || g_hechizo_coste[g_hechizo] == 0)
          && g_hechizo_gasta == RAPIDA_HECHIZOS)
         || g_hechizo_cargas[g_hechizo] != 0)
        && g_kain->estado != KAIN_GOLPEA && g_kain->estado != KAIN_HECHIZO && g_kain->empuje <= 0
        && g_kain->tipo_hechizo != CONJURO_NINGUNO
        && (g_hechizo_propio[g_hechizo] != CONJURO_PROPIO
            || (g_efecto_kain->estado == MARCHA_NO && g_rayos_cuenta == 0))) {
        if (g_hechizo_gasta == RAPIDA_OBJETOS) {
            g_hechizo_cargas[g_hechizo]--;
        } else if (g_hechizo != HECHIZO_CONTROL && g_enerbank == 0) {
            g_kain->energia -= g_hechizo_coste[g_hechizo];
        }
        if (g_hechizo_propio[g_hechizo] == CONJURO_LANZA) {
            Efecto_LanzaKain();
            g_kain->estado = KAIN_HECHIZO;
            g_kain->accion = ACCION_HECHIZO;
            g_kain->paso = 0;
        } else if (g_hechizo_propio[g_hechizo == HECHIZO_STUN] != CONJURO_LANZA) {
            if (g_mapa.interior != 0 && g_hechizo == HECHIZO_LITENING) {
                g_kain->energia += g_hechizo_coste[HECHIZO_LITENING];
                Sonido_TocaClic();
            } else if (g_jefe != JEFE_NINGUNO && g_hechizo == HECHIZO_HATE) {
                g_kain->energia += g_hechizo_coste[HECHIZO_HATE];
                Sonido_TocaClic();
            } else if (g_sin_teleport != 0) {
                if (g_hechizo != HECHIZO_TELEPORT) {
                    Sonido_TocaEn(SONIDO_TELE, 0x190, g_kain->x, g_kain->y);
                    Hechizo_EmpiezaPropio();
                    g_kain->estado = KAIN_HECHIZO;
                    g_kain->accion = ACCION_HECHIZO;
                    g_kain->paso = 0;
                } else {
                    Sonido_TocaClic();
                }
            } else if (g_hechizo != HECHIZO_TELEPORT
                       || Partida_MuestraAviso(AVISO_TELEPORT, AVISA_EN_JUEGO) == RESPUESTA_SI) {
                Sonido_TocaEn(SONIDO_TELE, 0x190, g_kain->x, g_kain->y);
                Hechizo_EmpiezaPropio();
                g_kain->estado = KAIN_HECHIZO;
                g_kain->accion = ACCION_HECHIZO;
                g_kain->paso = 0;
                if (g_hechizo == HECHIZO_TELEPORT) {
                    g_rastro_guardadas = g_rastro_copias;
                    g_rastro_copias = 0;
                }
            }
        }
        Marcador_DibujaElegido();
    } else {
        Sonido_TocaClic();
    }
}
