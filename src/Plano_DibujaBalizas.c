#include "variables.h"

/* 0x8003F46C: dibuja en el mapa un icono (POLY_FT4 g_icono_baliza, 14x18) por
 * cada entrada activa de g_balizas_estado (de 0 a g_num_balizas): la casilla sale de
 * g_balizas_seccion (fila = /10, columna = %10, de 50 pixeles) mas los ajustes de
 * g_balizas_y y g_balizas_x, menos el desplazamiento g_plano_viaje_y/g_plano_viaje_x. Con
 * g_elige_baliza y el bit 4 de la entrada dibuja encima otro icono (v = 0xDE) con
 * el color g_marca_brillo[1]. */
void Plano_DibujaBalizas(void)
{
    int i;
    int x;
    int y;
    int fila;
    int col;
    unsigned int alto;
    unsigned int ancho;

    alto = 0x12;
    ancho = 0xE;
    for (i = 0; i < g_num_balizas + 1; i++) {
        if (g_balizas_estado[i] == 0) {
            continue;
        }
        fila = (g_balizas_seccion[i] / 10);
        y = fila * 50 - g_plano_viaje_y + g_balizas_y[i] * 5 / 8 - alto / 2 + 0x14;
        col = (g_balizas_seccion[i] % 10);
        x = col * 50 - g_plano_viaje_x + g_balizas_x[i] * 5 / 8 - ancho / 2 + 0x2A;
        g_icono_baliza.u0 = 0x2C;
        g_icono_baliza.v0 = 0xCC;
        g_icono_baliza.u1 = 0x3A;
        g_icono_baliza.v1 = 0xCC;
        g_icono_baliza.u2 = 0x2C;
        g_icono_baliza.v2 = alto + 0xCC;
        g_icono_baliza.u3 = 0x3A;
        g_icono_baliza.v3 = alto + 0xCC;
        g_icono_baliza.x0 = x;
        g_icono_baliza.y0 = y;
        g_icono_baliza.x1 = ancho + x;
        g_icono_baliza.y1 = y;
        g_icono_baliza.x2 = x;
        g_icono_baliza.y2 = alto + y;
        g_icono_baliza.x3 = ancho + x;
        g_icono_baliza.y3 = alto + y;
        g_icono_baliza.r0 = 0x40;
        g_icono_baliza.g0 = 0x40;
        g_icono_baliza.b0 = 0x40;
        DrawPrim(&g_icono_baliza);
        if (g_elige_baliza != 0 && (g_balizas_estado[i] & 4)) {
            g_icono_baliza.u0 = 0x2C;
            g_icono_baliza.v0 = 0xDE;
            g_icono_baliza.u1 = 0x3A;
            g_icono_baliza.v1 = 0xDE;
            g_icono_baliza.u2 = 0x2C;
            g_icono_baliza.v2 = alto + 0xDE;
            g_icono_baliza.u3 = 0x3A;
            g_icono_baliza.v3 = alto + 0xDE;
            g_icono_baliza.x0 = x;
            g_icono_baliza.y0 = y;
            g_icono_baliza.x1 = ancho + x;
            g_icono_baliza.y1 = y;
            g_icono_baliza.x2 = x;
            g_icono_baliza.y2 = alto + y;
            g_icono_baliza.x3 = ancho + x;
            g_icono_baliza.y3 = alto + y;
            g_icono_baliza.r0 = g_marca_brillo[1];
            g_icono_baliza.g0 = g_marca_brillo[1];
            g_icono_baliza.b0 = g_marca_brillo[1];
            DrawPrim(&g_icono_baliza);
        }
    }
}
