#include "funciones.h"

/* 0x800227E8: dibuja la zona n de g_mapa.zonas (un dibujo suelto que cambia con su estado) con el
 * poligono g_poli_zona. La que no esta ZONA_ENTERA se apoya abajo, a la altura del dibujo de cuando
 * lo estaba. Con VUELA_IZQUIERDA o VUELA_DERECHA el dibujo sale despedido a la izquierda o a la
 * derecha: sigue las tablas g_despedida_x y g_despedida_y, suena SONIDO_MACE en cada golpe (pasos
 * 0xE, 0x1A y 0x1E, cada vez a la mitad de volumen) y desde el paso 0x11 se apaga. Mientras, se
 * llama a si misma para dibujar debajo el de ZONA_ABIERTA. Acaba en el paso 0x33: se queda en
 * ZONA_ABIERTA y pone su bit de g_zonas_abiertas. */
void Zona_Dibuja(int n)
{
    Zona *e = &g_mapa.zonas[n];
    POLY_GT4 *p = &g_poli_zona;
    int visible = 1; /* no cambia nunca */
    int dx = 0;
    int dy = 0;
    int primero = e->valor[0];
    int valor = e->valor[e->estado];
    int x = e->x;
    int y = e->y;
    int paso = e->paso;
    int num = valor & 0x1F;
    int hoja = valor >> 6;
    DibujoSuelto *f = &g_mapa.hojas[hoja][num];
    int u0;
    int v0;
    int w;
    int h;
    int pw;
    int ph;
    int guarda;
    unsigned char g;

    p->clut = g_huecos_clut[hoja];
    p->tpage = g_huecos_pagina[hoja];
    u0 = f->u;
    v0 = f->v;
    w = f->w;
    h = f->h;
    if (e->estado == ZONA_ACTIVADA || e->estado == ZONA_ABIERTA) {
        int hoja0 = primero >> 6;
        int num0 = primero & 0x1F;

        dy = g_mapa.hojas[hoja0][num0].h - h;
    }
    p->u0 = u0;
    p->v0 = v0;
    p->u1 = u0 + w;
    p->v1 = v0;
    p->u2 = u0;
    p->v2 = v0 + h;
    p->u3 = u0 + w;
    p->v3 = v0 + h;
    pw = (w * g_escala) >> 12;
    ph = (h * g_escala) >> 12;
    if (e->vuela == VUELA_IZQUIERDA || e->vuela == VUELA_DERECHA) {
        if (g_salto_cuenta >= 2) {
            if (paso < 0x33) {
                paso++;
            }
            g_salto_dado = 1;
        }
        if (paso < 0x20) {
            if (e->vuela == VUELA_DERECHA) {
                dx = -g_despedida_x[paso];
            } else {
                dx = g_despedida_x[paso];
            }
            dy = g_despedida_y[paso];
            if (paso == 0xE) {
                Sonido_Toca(SONIDO_MACE, 0x300, g_volumen_voz, g_volumen_voz);
            } else if (paso == 0x1A) {
                Sonido_Toca(SONIDO_MACE, 0x300, g_volumen_voz >> 1, g_volumen_voz >> 1);
            } else if (paso == 0x1E) {
                Sonido_Toca(SONIDO_MACE, 0x300, g_volumen_voz >> 2, g_volumen_voz >> 2);
            }
        } else {
            if (e->vuela == VUELA_DERECHA) {
                dx = -g_despedida_x[31];
            } else {
                dx = g_despedida_x[31];
            }
            dy = g_despedida_y[31];
        }
    }
    Poligono_ColocaGT4(p, (x + dx) << 16, (y + dy) << 16, pw, ph, 1);
    Luz_PoneEnPoligono(p, (x + dx) >> 5, (y + dy) >> 5);
    if (visible) {
        if ((e->vuela == VUELA_IZQUIERDA || e->vuela == VUELA_DERECHA) && paso >= 0x11) {
            p->clut = getClut(0x300, hoja + 0xF1);
            p->tpage = GetTPage(COLORES_8BITS, MEZCLA_SUMA, g_huecos_x[hoja], g_huecos_y[hoja]);
            g = (0x33 - paso) * 3;
            SetShadeTex(p, 0);
            p->r0 = g; p->g0 = g; p->b0 = g;
            p->r1 = g; p->g1 = g; p->b1 = g;
            p->r2 = g; p->g2 = g; p->b2 = g;
            p->r3 = g; p->g3 = g; p->b3 = g;
            DrawPrim(p);
            p->r0 = 0x80; p->g0 = 0x80; p->b0 = 0x80;
            p->r1 = 0x80; p->g1 = 0x80; p->b1 = 0x80;
            p->r2 = 0x80; p->g2 = 0x80; p->b2 = 0x80;
            p->r3 = 0x80; p->g3 = 0x80; p->b3 = 0x80;
            p->tpage = GetTPage(COLORES_8BITS, MEZCLA_MITAD, g_huecos_x[hoja], g_huecos_y[hoja]);
            p->clut = getClut(0x300, hoja + 0xC8);
        } else {
            DrawPrim(p);
        }
    }
    e->paso = paso;
    if (e->vuela == VUELA_IZQUIERDA || e->vuela == VUELA_DERECHA) {
        guarda = e->vuela;
        e->vuela = VUELA_NO;
        e->estado = ZONA_ABIERTA;
        Zona_Dibuja(n);
        e->estado = ZONA_ENTERA;
        e->vuela = guarda;
        if (paso >= 0x33) {
            e->estado = ZONA_ABIERTA;
            e->vuela = VUELA_NO;
            paso = 1;
            g_zonas_abiertas[e->bit >> 3] |= paso << (e->bit % 8);
        }
    }
}
