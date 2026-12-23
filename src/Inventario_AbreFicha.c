#include "funciones.h"

/* Pone las cuatro esquinas de g_poli_ficha. */
#define PON4(ax, ay, bx, by, cx, cy, ex, ey)                                  \
    (g_poli_ficha.x0 = ax, g_poli_ficha.y0 = ay, g_poli_ficha.x1 = bx, g_poli_ficha.y1 = by, \
     g_poli_ficha.x2 = cx, g_poli_ficha.y2 = cy, g_poli_ficha.x3 = ex, g_poli_ficha.y3 = ey)
/* 0x8001D170: abre la ficha del objeto n (ITEMnn.TIM): la imagen crece desde
 * un punto (12 pasos, coordenadas por 256 en fx y fy) hasta 193 x 92, suena su
 * descripcion (Voz_PoneDes) y al pulsar el circulo o START se cierra igual. */
void Inventario_AbreFicha(int n)
{
    int espera = -2;
    int abre = 1;
    int pasos = 12;
    long x[4] = { 220, 222, 220, 222 };
    long fx[4] = { 56320, 56832, 56320, 56832 };
    long y[4] = { 181, 181, 183, 183 };
    long fy[4] = { 46336, 46336, 46848, 46848 };
    RECT r;
    SPRT sprite;
    char nombre[80] = "ITEM00.TIM";
    int dx;
    int dy;

    Poligono_IniciaSprt(&sprite, 0, 1, 0, 0x5D, 0x7B, 0x87, 0xC0, 0x5B);
    r.x = 0x7B;
    r.y = 0x87;
    r.w = 0xC0;
    r.h = 0x5B;
    dx = 0x7EA;
    dy = 0x3C0;
    if (n < 10) {
        nombre[5] = n + '0';
    } else {
        nombre[4] = n / 10 + '0';
        nombre[5] = n % 10 + '0';
    }
    Imagen_Carga(&g_imagen_tim, nombre, COLORES_16BITS, MEZCLA_MITAD, 0x340, 0x100, 0xC0, 0x5D, 0, 0);
    MoveImage(&r, 0x340, 0x15D);
    DrawSync(0);
    do {
        if (!(g_botones & PADstart)) {
            Mando_Lee();
        }
        if (abre == 0) {
            DrawPrim(&g_inv_modos[3]);
            DrawPrim(&sprite);
        }
        if (pasos != 0) {
            PON4(x[0], y[0], x[1], y[1], x[2], y[2], x[3], y[3]);
            DrawPrim(&g_poli_ficha);
            if (abre) {
                fx[0] = fx[2] -= dx;
                fx[1] = fx[3] += dx;
                fy[0] = fy[1] -= dy;
                fy[2] = fy[3] += dy;
            } else {
                fx[0] = fx[2] += dx;
                fx[1] = fx[3] -= dx;
                fy[0] = fy[1] += dy;
                fy[2] = fy[3] -= dy;
            }
            pasos--;
            x[0] = fx[0] >> 8;
            y[0] = fy[0] >> 8;
            x[1] = fx[1] >> 8;
            y[1] = fy[1] >> 8;
            x[2] = fx[2] >> 8;
            y[2] = fy[2] >> 8;
            x[3] = fx[3] >> 8;
            y[3] = fy[3] >> 8;
        } else {
            if (espera < 0) {
                espera++;
            }
            if (espera == 0) {
                espera = 1;
                Sonido_ApagaTodo();
                Voz_PoneDes(n);
            }
            PON4(0x7C, 0x87, 0x13D, 0x87, 0x7C, 0xE3, 0x13D, 0xE3);
            DrawPrim(&g_poli_ficha);
            if (PULSADO(PADRright) || PULSADO(PADstart)) {
                abre = 0;
                pasos = 12;
            }
        }
        Inventario_RefrescaPantalla();
        if (g_audio_activo != 0) {
            Audio_Rellena();
        }
    } while (abre != 0 || pasos != 0);
    Sonido_ApagaTodo();
    Audio_Detiene();
}
