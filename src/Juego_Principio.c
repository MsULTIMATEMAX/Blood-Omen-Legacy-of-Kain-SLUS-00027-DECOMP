/* 0x8003F70C-0x8003F9CC: los valores al empezar una partida. */
#include "funciones.h"

short D_800A81F0; /* siempre -1 */
short D_800A81F8; /* siempre -1 */

/* 0x8003F70C: valores iniciales: g_destino = DESTINO_PILARES, g_plano_y = g_plano_viaje_y = 210,
 * g_plano_x = g_plano_viaje_x = 0, D_800A81F0 = D_800A81F8 = -1 y g_plano_kain_x = g_plano_kain_y =
 * 0. */
void Plano_PoneValoresIniciales(void)
{
    g_destino = DESTINO_PILARES;
    g_plano_y = 0xD2;
    g_plano_viaje_y = 0xD2;
    g_plano_x = 0;
    g_plano_viaje_x = 0;
    D_800A81F0 = -1;
    D_800A81F8 = -1;
    g_plano_kain_x = 0;
    g_plano_kain_y = 0;
}

/* 0x8003F760: prepara la partida: punteros en g_bufer_pixeles (g_imagen_pantalla.pixeles,
 * g_plano_pixeles y g_plano_fichas = +10000 bytes), borra varias tablas, repite los
 * valores de Plano_PoneValoresIniciales (escritos aqui, no la llama) y prepara los
 * POLY_FT4 g_poli_plano, g_icono_baliza y g_marca_kain (pagina, paleta, color y
 * coordenadas de textura). */
void Juego_PreparaPartida(void)
{
    g_imagen_pantalla.pixeles = (unsigned long *)g_bufer_pixeles;
    g_plano_pixeles = g_bufer_pixeles;
    g_plano_fichas = (FichaCuadro *)(g_bufer_pixeles + 10000);
    memset(g_secciones_vistas, 0, 100);
    memset(g_destinos_vistos, 0, 8);
    g_destinos_vistos[8] = 1;
    memset(g_balizas_estado, 0, 25);
    memset(g_balizas_x, 0, 25);
    memset(g_balizas_y, 0, 25);
    memset(g_balizas_seccion, 0, 25);
    g_destino = DESTINO_PILARES;
    g_plano_y = 0xD2;
    g_plano_viaje_y = 0xD2;
    g_plano_x = 0;
    g_plano_viaje_x = 0;
    D_800A81F0 = -1;
    D_800A81F8 = -1;
    g_plano_kain_x = 0;
    g_plano_kain_y = 0;
    Poligono_IniciaFT4(&g_poli_plano, 0, 0);
    g_poli_plano.tpage = GetTPage(COLORES_8BITS, MEZCLA_MITAD, 0x340, 0);
    g_poli_plano.clut = 0x34F0;
    Poligono_IniciaFT4(&g_icono_baliza, 1, 0);
    g_icono_baliza.r0 = 0x40;
    g_icono_baliza.g0 = 0x40;
    g_icono_baliza.b0 = 0x40;
    g_icono_baliza.tpage = GetTPage(COLORES_8BITS, MEZCLA_MITAD, 0x2C0, 0);
    g_icono_baliza.clut = 0x37F0;
    Poligono_IniciaFT4(&g_marca_kain, 1, 0);
    g_marca_kain.r0 = 0xFF;
    g_marca_kain.g0 = 0xFF;
    g_marca_kain.b0 = 0xFF;
    g_marca_kain.u0 = 0x20;
    g_marca_kain.v0 = 0x97;
    g_marca_kain.u1 = 0x2A;
    g_marca_kain.v1 = 0x97;
    g_marca_kain.u2 = 0x20;
    g_marca_kain.v2 = 0xA7;
    g_marca_kain.u3 = 0x2A;
    g_marca_kain.v3 = 0xA7;
    g_marca_kain.tpage = GetTPage(COLORES_8BITS, MEZCLA_MITAD, 0x2C0, 0);
    g_marca_kain.clut = 0x37F0;
    g_destino = DESTINO_PILARES;
    g_baliza = 0;
    g_num_balizas = 0;
}
