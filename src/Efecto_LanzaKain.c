#include "variables.h"

/* 0x80047460: crea un proyectil del hechizo elegido por el jugador (tipo_efecto) en el primer hueco
 * libre de g_efectos (desde el 36 contra Nupraptor y DeJoule, que usan los primeros), con los datos
 * de g_hechizo_datos y la posicion y direccion del jugador. */
void Efecto_LanzaKain(void)
{
    Hechizo *h;
    Efecto *e;
    int s;
    int i;

    s = 0;
    if (g_jefe == JEFE_NUPRAPTOR || g_jefe == JEFE_DEJOULE) {
        s = 1;
    }
    i = s * 36;
    for (e = &g_efectos[i]; i < 64; i++, e++) {
        if (e->estado == EFECTO_LIBRE) {
            break;
        }
    }
    if (i >= 64) {
        return;
    }
    h = &g_hechizo_datos[g_kain->tipo_efecto];
    e->velocidad = h->velocidad;
    e->acel_x = h->acel_x;
    e->acel_y = h->acel_y;
    e->vel_x = h->velocidad * g_paso_x[g_kain->dir];
    e->vel_y = h->velocidad * g_paso_y[g_kain->dir];
    e->persigue = h->persigue;
    e->busca = h->busca;
    e->duracion = h->duracion;
    e->objetivo = 0;
    e->lanzador = NUMERO_KAIN;
    e->tipo = g_kain->tipo_efecto;
    e->pixeles = g_proyectil_sprite->pixeles;
    e->fichas = g_proyectil_sprite->fichas;
    e->prim.clut = 0x36B0;
    e->px = g_kain->px;
    e->py = g_kain->py;
    e->estado = EFECTO_SALE;
    e->paso = 0;
    e->dir = g_kain->dir;
    e->cuadro = -1;
    e->dir_anim = g_kain->anim;
    e->espera_normal = 1;
    e->fuerza = 0;
    e->espera = g_kain->espera;
    e->lento = 0;
    e->espera_cuenta = g_kain->espera_cuenta;
    e->banderas |= PEGA_NIEBLA;
    g_kain->proyectiles++;
}
