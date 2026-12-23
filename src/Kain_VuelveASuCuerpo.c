#include "funciones.h"

/* 0x80039510: Kain deja de mover a otro (FORMA_POSEIDO) y vuelve a su cuerpo: corta el audio en
 * streaming, activa el bit 0x5F1 si estaba en el mapa 5 seccion 0x1F, vuelve al mapa y seccion
 * guardados (Mapa_CargaSeccion, o Efecto_QuitaDeKain si ya esta en ellos), restaura su forma, vida
 * y contadores (g_cuerpo_forma, g_cuerpo_vida, g_cuerpo_velocidad, ...), lo coloca en la casilla
 * guardada (Kain_PoneEnCasilla) y vuelve a cargar su hechizo (Sprite_LeeConjuro). */
void Kain_VuelveASuCuerpo(void)
{
    if (g_audio_activo != 0) {
        Audio_Pausa();
    }
    if (g_num_mapa == 5 && g_seccion == 0x1F) {
        Senal_Cambia(0x5F1, SENAL_ENCIENDE);
    }
    if (g_seccion != g_cuerpo_seccion || g_num_mapa != g_cuerpo_mapa) {
        Mapa_CargaSeccion(g_cuerpo_mapa, g_cuerpo_seccion, CARGA_NORMAL, CANCION_SIEMPRE);
    } else {
        Efecto_QuitaDeKain();
    }
    g_kain->vida = g_cuerpo_vida;
    g_kain->forma = g_cuerpo_forma;
    g_kain->velocidad = g_cuerpo_velocidad;
    g_kain->espera = g_cuerpo_espera_paso;
    g_kain->lento = g_cuerpo_lento;
    g_kain->espera_cuenta = g_cuerpo_espera_cuenta;
    g_kain->empuje = 0;
    g_kain->estado = KAIN_ANDA;
    g_kain->accion = ACCION_ANDA;
    g_carga_animada = 1;
    Sprite_CargaKain();
    Kain_PoneEnCasilla((g_cuerpo_px >> 21), (g_cuerpo_py >> 21));
    Sprite_LeeConjuro(g_kain->tipo_hechizo);
    g_cuerpo_espera = 0;
    if (g_kain->cuerpo_lanza != 0) {
        g_kain->tipo_efecto = g_cuerpo_tipo_efecto;
        g_kain->cuerpo_lanza = 0;
    }
    Marcador_DibujaElegido();
    if (g_audio_activo != 0) {
        Audio_Reanuda();
    }
    g_carga_animada = 0;
}
