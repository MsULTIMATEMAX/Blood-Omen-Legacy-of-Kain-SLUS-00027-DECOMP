#include "funciones.h"

/* 0x80068908: reinicia el marcador y el estado de Kain al empezar (modo 0;
 * con otro modo solo borra g_partida_cargada). Con modo 0 carga GAM_STAT.TIM, borra
 * las tablas del marcador (g_parte_anima, g_vida_sube..g_marcador_cambios...), coloca la
 * camara y a Kain una casilla mas abajo en g_ocupacion y, si hay un hechizo
 * elegido (g_hechizo_gasta), lo prepara. Si Kain esta convertido (forma de 5 en
 * adelante), para eso usa por un momento g_forma_antes y g_armadura_antes. */
void Marcador_Reinicia(unsigned char modo)
{
    unsigned char forma;
    unsigned char armadura;

    forma = g_kain->forma;
    armadura = g_kain->armadura;
    g_cancion = -1;
    g_carga_animada = 0;
    if (modo == 0) {
        Imagen_Carga(&g_imagen_tim, "GAM_STAT.TIM", COLORES_16BITS, MEZCLA_MITAD, 0x280, 0, 0x50, 0xF0, 0, 0);
        if (g_kain->forma >= FORMA_LOBO) {
            g_kain->armadura = g_armadura_antes;
            g_kain->forma = g_forma_antes;
            Marcador_DibujaRetrato();
            g_kain->forma = forma;
            g_kain->armadura = armadura;
        } else {
            Marcador_DibujaRetrato();
        }
        Pantalla_PreparaFondos();
    }
    g_marcador_pinta = 0;
    g_vida_mostrada = 0;
    g_energia_mostrada = 0;
    g_barra_energia_hecha = 0;
    g_barra_vida_hecha = 0;
    g_barra_vida_max_hecha = 0x25;
    g_barra_energia_max_hecha = 0;
    memset(g_parte_anima, 0, 0xC);
    g_vida_max_lineas = 1;
    g_marcador_reloj = 1;
    g_vida_sube = 0;
    g_energia_sube = 0;
    D_800A7CF3 = 0;
    D_800A7CF4 = 0;
    D_800A7CF5 = 0;
    D_800A7CF6 = 0;
    g_sangre_dentro = 0;
    g_sangre_borrada = 0;
    g_sangre_empieza = 0;
    g_sangre_llega = 0;
    g_marcador_cambios = 0;
    g_inventario_icono = ICONO_OBJETOS;
    g_stoptime = 0;
    g_rastro_copias = 0;
    g_repel = 0;
    g_enerbank = 0;
    g_hechizo = HECHIZO_NINGUNO;
    g_kain->dano_suelo = 0;
    g_hate = 0;
    Inventario_PreparaIconos();
    if (modo == 0) {
        memset(g_voces, 0, 0x20);
        g_voces_ultima = 0;
        g_voces_primera = 0;
        g_mando_bloqueado = 0;
        Sprite_CargaKain();
        if (g_partida_cargada != 0) {
            Mapa_CargaSeccion(g_num_mapa, g_seccion, CARGA_TODO, CANCION_SIEMPRE);
        } else {
            Mapa_CargaSeccion(g_num_mapa, g_seccion, CARGA_TODO, CANCION_SI_CAMBIA);
        }
        Marcador_CargaImagenes(MARCADOR_TODO);
        if (g_tiempo != TIEMPO_NADA) {
            Particula_PreparaTiempo(g_tiempo, 8, g_tiempo_cantidad);
        }
        Reloj_PoneColorLuz();
        g_kain->casilla = CASILLA_LIBRE;
        g_ocupacion[g_kain->x][g_kain->y] = 0;
        g_kain->y++;
        g_kain->py += 0x200000;
        g_ocupacion[g_kain->x][g_kain->y] = NUMERO_KAIN;
        if (g_hechizo_gasta != RAPIDA_NINGUNA) {
            g_kain->tipo_hechizo = CONJURO_NINGUNO;
            Inventario_SubeRapida(g_hechizo_gasta);
            g_hechizo = g_rapidas[g_hechizo_gasta][g_rapidas_elegida[g_hechizo_gasta]];
            Marcador_DibujaElegido();
            if (g_kain->forma >= FORMA_LOBO) {
                g_kain->armadura = g_armadura_antes;
                g_kain->forma = g_forma_antes;
                Hechizo_Elige();
                g_kain->forma = forma;
                g_kain->armadura = armadura;
            } else {
                Hechizo_Elige();
            }
        }
    } else {
        g_partida_cargada = 0;
    }
}
