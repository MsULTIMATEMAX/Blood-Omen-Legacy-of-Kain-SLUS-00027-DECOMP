#include "funciones.h"

/* 0x80036570: prepara las 20 chispas de g_chispas (las dibuja Efecto_DibujaChispas)
 * donde esta el efecto e. Lee la paleta del efecto de la VRAM (StoreImage a
 * g_paleta_trabajo) y a cada chispa le da una velocidad al azar, uno de los 16
 * primeros colores y 1 o 2 pixeles de ancho. */
void Efecto_PreparaChispas(Efecto *e)
{
    RECT r;
    TILE *t;
    Chispas *d;
    Chispa *c;
    int i;
    int vx;
    int vy;
    int x;
    int y;
    int u;
    int v;
    int k;
    unsigned int col;
    unsigned char cr;
    unsigned char cg;
    unsigned char cb;

    d = &g_chispas;
    c = d->c;
    g_tiles_vacias = 0;
    t = g_tiles_cuerpo;
    u = (e->prim.clut & 0x3F) << 4;
    vx = (g_paso_x[0] * 0x300) >> 1;
    v = e->prim.clut >> 6;
    d->x = e->px;
    d->y = e->py;
    d->activo = 1;
    d->fin = 0xB4;
    d->cuadro = 0;
    vy = (g_paso_y[0] * 0x300) >> 1;
    r.x = u;
    r.y = v;
    r.w = 256;
    r.h = 1;
    StoreImage(&r, (unsigned long *)g_paleta_trabajo);
    for (i = 0; i < 20; t++, c++, i++) {
        c->vx = Azar_Entre(-0x180, 0x180) + vx;
        c->vy = Azar_Entre(-0x180, 0x180) + vy;
        c->vz = Azar_Entre(0xC80, 0x1900);
        c->x = 0x100;
        c->y = 0x100;
        c->z = 0x200;
        x = g_kain->pantalla_x;
        y = g_kain->pantalla_y;
        k = rand() % 16;
        col = g_paleta_trabajo[k];
        cg = (col & 0x3E0) >> 2;
        cb = (col & 0x7C00) >> 7;
        cr = (col & 0x1F) << 3;
        t->x0 = x;
        t->y0 = y;
        t->r0 = cr;
        t->g0 = cg;
        t->b0 = cb;
        t->w = rand() % 2 + 1;
        t->h = 2;
        d->color[i] = *(long *)&t->r0;
    }
}
