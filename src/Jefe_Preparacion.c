/* 0x8005A640-0x8005AA68: preparar cada lucha del mapa 5. */
#include "funciones.h"

/* 0x8005A640: al entrar en la seccion b del mapa a, pone en g_jefe la lucha que toca, todas del
 * mapa 5, y la prepara; en las demas, JEFE_NINGUNO y g_casillas_quietas a 0. */
void Jefe_Prepara(int a, int b)
{
    if (a == 5 && b == 0) {
        g_nupraptor_fase = 0;
        g_nupraptor_grupo = 0;
        Imagen_Carga(&g_imagen_tim, "NUPPIES.TIM", COLORES_8BITS, MEZCLA_MITAD, 0x380, 0, 0x100, 0xC8, 0x300, 0xD3);
        Nupraptor_LanzaFila();
        g_jefe = JEFE_NUPRAPTOR;
        Sprite_CargaCartas();
    } else if (a == 5 && b == 1) {
        g_jefe = JEFE_MALEK;
        Malek_Empieza();
    } else if (a == 5 && b == 2) {
        g_jefe = JEFE_AZIMUTH;
    } else if (a == 5 && b == 7) {
        g_jefe = JEFE_ELZEVIR;
        g_elzevir_ayudantes = 4;
        g_elzevir_espera = 0x78;
        g_mapa.objetos[0].modo = MODO_ELZEVIR;
        g_elzevir_muerto = 0;
        g_elzevir_acude = 0;
        g_mapa.objetos[5].estado = OBJETO_FUERA;
        g_mapa.objetos[6].estado = OBJETO_FUERA;
        g_mapa.objetos[7].estado = OBJETO_FUERA;
        g_mapa.objetos[5].mecha = 0;
        g_mapa.objetos[6].mecha = 0;
        g_mapa.objetos[7].mecha = 0;
        g_mapa.objetos[0].velocidad = g_mapa.objetos[0].velocidad_caza;
        g_elzevir_turno = g_vueltas + 360;
        g_elzevir_turno %= 3600;
    } else if (a == 5 && ((b >= 3 && b <= 6) || b == 0x10)) {
        g_jefe = JEFE_MOEBIUS;
        Moebius_PoneEtapa(b);
        Moebius_CuentaObjetos();
        if (b == 3) {
            Moebius_PreparaAyudantes();
        }
    } else if (a == 5 && b == 0xA) {
        g_jefe = JEFE_MORTANIUS;
        Mortanius_Empieza();
    } else if (a == 5 && b == 0x14) {
        g_jefe = JEFE_DEJOULE;
        g_dejoule_golpes = 2;
        g_mapa.objetos[0].destino_x = 0x3B0;
        g_mapa.objetos[0].destino_y = 0x510;
        g_dejoule_muerta = 0;
        g_dejoule_senal = 0;
        g_dejoule_corros = 0;
        g_nupraptor_pide_fila = 0;
        D_800A7D95 = 0;
        g_mapa.objetos[0].modo = MODO_SOLO_PASOS;
        g_mapa.objetos[0].velocidad = 0x320;
        g_mapa.objetos[0].velocidad_paseo = 0x320;
        g_mapa.objetos[0].velocidad_caza = 0x320;
        DeJoule_LanzaCorro();
    } else if (a == 5 && b == 0xC) {
        g_jefe = JEFE_UNSPOKEN;
        Unspoken_Empieza();
    } else if (a == 5 && b == 0x15) {
        g_jefe = JEFE_WILLIAM;
    } else if (a == 5 && b == 0x1F) {
        g_jefe = JEFE_WILLIAM;
        William_Empieza();
    } else {
        g_jefe = JEFE_NINGUNO;
        g_casillas_quietas = 0;
    }
}

/* 0x8005A998: carga la imagen de la lucha: NUPPIES.TIM con Nupraptor y MALEKS.TIM con Malek. */
void Jefe_CargaImagen(void)
{
    switch (g_jefe) {
    case JEFE_MALEK:
        Imagen_Carga(&g_imagen_tim, "MALEKS.TIM", COLORES_8BITS, MEZCLA_SUMA_CUARTO, 0x380, 0, 0x100, 0xC8, 0x300,
                     0xD3);
        return;
    case JEFE_NUPRAPTOR:
        Imagen_Carga(&g_imagen_tim, "NUPPIES.TIM", COLORES_8BITS, MEZCLA_MITAD, 0x380, 0, 0x100, 0xC8, 0x300, 0xD3);
        Sprite_CargaCartas();
        return;
    }
}
