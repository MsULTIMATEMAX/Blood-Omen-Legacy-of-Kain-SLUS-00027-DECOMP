#include "funciones.h"
/* 0x8001E58C: dibuja a la izquierda del inventario a Kain con su armadura
 * (INV_WADn.TIM, n = armadura) y su arma (INVWEAPn.TIM, n = forma), en la zona
 * (0, 0x100) de la VRAM, y encima Inventario_DibujaPiezas. Con visible a 0 la copia
 * ademas al bufer que se esta dibujando. */
void Inventario_DibujaKain(int visible)
{
    ImagenTIM tim;
    char nombre[] = "INV_WAD0.TIM";
    char arma[] = "INVWEAP0.TIM";
    SPRT sprite;
    DRAWENV env;

    nombre[7] = g_kain->armadura + '0';
    tim.pixeles = (unsigned long *)g_inv_kain_pixeles;
    Imagen_Lee(&tim, nombre);
    arma[7] = g_kain->forma + '0';
    Imagen_Carga(&g_imagen_tim, arma, COLORES_16BITS, MEZCLA_MITAD, 0x380, 0, 0x7B, 0x80, 0, 0);
    tim.rect.x = 0;
    tim.rect.y = 0x100;
    tim.rect.w = 0x7B;
    tim.rect.h = 0xF0;
    LoadImage(&tim.rect, tim.pixeles);
    DrawSync(0);
    SetDefDrawEnv(&env, 0, 0x100, 0x80, 0xF0);
    env.tpage = g_inv_paginas[8];
    PutDrawEnv(&env);
    Poligono_IniciaSprt(&sprite, 0, 1, 0, 0, 0, 0x70, 0x7B, 0x80);
    DrawPrim(&sprite);
    DrawPrim(&g_inv_modos[1]);
    Inventario_DibujaPiezas();
    if (visible == 0) {
        MoveImage(&tim.rect, g_bufer->draw.clip.x, g_bufer->draw.clip.y);
        DrawSync(0);
    }
    PutDrawEnv(&g_bufer->draw);
}
