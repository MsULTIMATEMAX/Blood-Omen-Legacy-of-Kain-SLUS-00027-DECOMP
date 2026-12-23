#include "funciones.h"

/* 0x80047684: Kain lanza el proyectil de la entrada 10 de g_hechizo_datos (como Efecto_LanzaKain,
 * que usa la de su hechizo). Busca una entrada libre de g_efectos (desde la 36 contra Nupraptor y
 * DeJoule, que usan las primeras), la llena con la imagen y el cuadro de Kain y la coloca a su
 * lado, segun el proyectil (tipo_efecto) y la direccion (g_proyectil_desde); con PROYECTIL_PUA la
 * direccion es dir, si no la de Kain. Suma 1 a proyectiles y llama a Efecto_GolpeaAlSalir. */
void Efecto_LanzaPoseido(int dir)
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
    if (i < 64) {
        h = &g_hechizo_datos[10];
        e->banderas = h->banderas;
        e->fuerza = h->dano;
        e->velocidad = h->velocidad;
        e->acel_x = h->acel_x;
        e->acel_y = h->acel_y;
        e->persigue = h->persigue;
        e->busca = h->busca;
        e->duracion = h->duracion;
        e->objetivo = 0;
        e->lanzador = NUMERO_KAIN;
        e->tipo = g_kain->tipo_efecto;
        e->pixeles = g_kain->pixeles;
        e->fichas = g_kain->fichas;
        e->prim.clut = 0x3430;
        e->px = g_kain->px;
        e->py = g_kain->py;
        e->estado = EFECTO_VUELA;
        e->paso = 0;
        e->dir = g_kain->dir;
        e->cuadro = -1;
        e->dir_anim = g_kain->anim;
        e->espera_normal = 1;
        e->espera = g_kain->espera;
        e->lento = 0;
        e->espera_cuenta = g_kain->espera_cuenta;
        if (e->tipo != PROYECTIL_PUA) {
            e->py -= g_proyectil_desde[e->tipo][e->dir_anim][1] << 16;
            if (e->dir >= DIR_ABAJO_IZQUIERDA) {
                e->px += g_proyectil_desde[e->tipo][e->dir_anim][0] << 16;
            } else {
                e->px -= g_proyectil_desde[e->tipo][e->dir_anim][0] << 16;
            }
        } else {
            e->dir = dir;
            e->py -= g_proyectil22_desde[e->dir_anim][dir][1] << 16;
            e->px -= g_proyectil22_desde[e->dir_anim][dir][0] << 16;
        }
        e->vel_x = h->velocidad * g_paso_x[e->dir];
        e->vel_y = h->velocidad * g_paso_y[e->dir];
        g_kain->ya_lanzo = 1;
        g_kain->proyectiles++;
        Efecto_GolpeaAlSalir(e);
    }
}
