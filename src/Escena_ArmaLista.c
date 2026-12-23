#include "funciones.h"

/* 0x80021B0C: arma la lista g_escena de cosas a dibujar: primero las de Escena_ApuntaZonas,
 * Escena_ApuntaRecogidas, Escena_ApuntaEfectos y Escena_ApuntaLuces, luego Kain (ELEMENTO_KAIN) y
 * al final los objetos de g_mapa.objetos que estan en la zona visible. La ordena por y con qsort y
 * devuelve cuantas hay. */
int Escena_ArmaLista(void)
{
    Objeto *o;
    unsigned char hay;
    int especial;
    int n;
    int i;
    int xmax;
    int xmin;
    int ymax;
    int ymin;
    int v;

    hay = 0;
    g_escena_libre = g_escena;
    xmax = (g_vista_x + g_casillas_vista + 3) << 21;
    xmin = (g_vista_x - 3) << 21;
    ymax = (g_vista_y + g_casillas_vista + 3) << 21;
    ymin = (g_vista_y - 3) << 21;
    n = Escena_ApuntaZonas();
    n += Escena_ApuntaRecogidas();
    n += Escena_ApuntaEfectos();
    n += Escena_ApuntaLuces();
    n++;
    g_escena_objetos = 0;
    especial = g_jefe == JEFE_NUPRAPTOR || g_jefe == JEFE_AZIMUTH;
    g_escena_libre->id = ELEMENTO_KAIN;
    g_escena_libre->banderas = 0;
    g_escena_libre->y = (g_kain->py >> 16) - g_vista_py;
    g_escena_libre++;
    for (i = 0, o = g_mapa.objetos; i < 32; i++, o++) {
        if (o->estado == OBJETO_LIBRE) {
            break;
        }
        if ((o->estado != OBJETO_FUERA || o->quitado == QUITADO_CUERPO || o->quitado == CUERPO_SANGRA_A_KAIN
             || o->quitado == QUITADO_DESPELLEJADO)
            && (o->banderas & BANDERA_OCUPA) && xmin < o->px && o->px < xmax && ymin < o->py && o->py < ymax
            && !(o->banderas & BANDERA_INVISIBLE)) {
            g_escena_libre->id = i;
            g_escena_libre->banderas |= ESCENA_SE_VE;
            if (o->tipo == PERSONAJE_HOJA_POSTE) {
                g_escena_libre->y = (o->py >> 16) + 8;
            } else if (o->tipo == PERSONAJE_ALTAR) {
                g_escena_libre->y = 0;
            } else if (o->tipo >= PERSONAJE_CAMA && o->tipo <= PERSONAJE_CAMA_ULTIMA) {
                g_escena_libre->y = (o->py >> 16) - g_vista_py + (o->estado == OBJETO_FUERA ? -0x17 : 0x19);
            } else if (o->modo != MODO_RETIRADO) {
                v = (o->py >> 16) - g_vista_py;
                if (o->estado == OBJETO_FUERA) {
                    v -= 0x30;
                }
                g_escena_libre->y = v;
            }
            n++;
            hay = 1;
            g_escena_libre->x = o->px >> 16;
            g_escena_libre++;
            g_escena_objetos++;
        }
        if (hay) {
            continue;
        }
        if ((especial || g_jefe == JEFE_DEJOULE) && o->quitado == QUITADO_NO) {
            g_escena_libre->banderas |= ESCENA_SE_VE;
            v = (o->py >> 16) - g_vista_py;
            if (o->estado == OBJETO_FUERA) {
                v -= 0x30;
            }
            g_escena_libre->y = v;
            hay = 1;
            g_escena_libre->x = o->px >> 16;
        }
        if (o->efecto != CUERPO_ENTERO) {
            g_escena_libre->banderas |= ESCENA_EFECTO;
            g_escena_libre->y = (o->py >> 16) - g_vista_py;
            hay = 1;
            g_escena_libre->x = o->px >> 16;
        }
        if (hay) {
            n++;
            g_escena_libre->id = i;
            g_escena_libre++;
            g_escena_objetos++;
        }
    }
    qsort(g_escena, n, 8, Escena_Compara);
    return n;
}
