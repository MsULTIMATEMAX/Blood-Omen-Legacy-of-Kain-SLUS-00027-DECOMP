#include "funciones.h"

/* 0x8002CE08: un paso de todos los objetos y efectos.
 * - Los 32 objetos de g_mapa.objetos (hasta el primero libre): descuenta lento y, al acabar, les
 *   devuelve las velocidades de su plantilla g_mapa.plantillas; los actualiza con Objeto_Avanza
 *   (efecto menor que 2), marca su casilla en g_ocupacion, les pone luz (Luz_Ilumina, los de
 *   BANDERA_FANTASMA) y los dibuja con Objeto_Anima.
 * - Con g_batalla, los que quedan a mas de 4 casillas de la zona visible se quitan (OBJETO_FUERA) y
 *   Objeto_CreaEnBorde crea otro si queda alguno en las cuentas g_refuerzos1 o g_refuerzos0 (como
 *   en Objeto_Desaparece).
 * - Los 64 efectos de g_efectos en EFECTO_SALE o EFECTO_VUELA: Efecto_Anima.
 * - La cuenta atras g_stoptime: g_rastro_copias vale 1 cuando le quedan 0x32 y todo
 *   vuelve a 0 al acabar. */
void Objeto_AvanzaTodos(void)
{
    Objeto *o;
    Efecto *e;
    SpriteObjeto *s;
    int i;
    int x0;
    int x1;
    int y0;
    int y1;

    for (i = 0, o = g_mapa.objetos; i < 32; i++, o++) {
        if (o->estado == OBJETO_LIBRE) {
            break;
        }
        if (o->lento != 0) {
            o->lento--;
            if (o->lento == 0) {
                if (o->estado == OBJETO_CAE) {
                    o->lento = 0;
                    o->espera_cuenta = 1;
                }
                if (o->velocidad == 0) {
                    o->modo = o->modo_guardado;
                }
                o->espera = g_mapa.plantillas[o->plantilla].espera;
                if (o->con_destino != 0) {
                    o->velocidad = o->velocidad_caza = g_mapa.plantillas[o->plantilla].velocidad_caza;
                } else {
                    o->velocidad = o->velocidad_paseo = g_mapa.plantillas[o->plantilla].velocidad_paseo;
                }
            }
        }
        if (g_stoptime != 0 && o->lento == 1
            && o->velocidad_caza != g_mapa.plantillas[o->plantilla].velocidad_caza >> 2) {
            Hechizo_FrenaObjetos(FRENA_UNO, o);
        }
        s = &g_personajes_sprite[o->plantilla];
        if (o->efecto < 2) {
            Objeto_Avanza(o, s);
        }
        if ((o->banderas & BANDERA_OCUPA) && o->estado < OBJETO_CAE
            && (o->efecto == CUERPO_ENTERO || o->efecto == CUERPO_SANGRA)) {
            g_ocupacion[o->x][o->y] = o->numero;
        }
        if (o->estado != OBJETO_FUERA) {
            if (o->banderas & BANDERA_FANTASMA) {
                Luz_Ilumina(3, 3, o->x - 1, o->y - 1, 0x19, 0xF, 0x1F, ALUMBRA_CUADRO, 0);
            }
            Objeto_Anima(o);
        }
        if (g_batalla != 0) {
            x0 = g_vista_x - 4;
            x1 = g_vista_x + g_casillas_vista + 4;
            y0 = g_vista_y - 4;
            y1 = g_vista_y + g_casillas_vista + 4;
            if (x0 < 0) {
                x0 = 0;
            }
            if (x1 > 0x4F) {
                x1 = 0x4F;
            }
            if (y0 < 0) {
                y0 = 0;
            }
            if (y1 > 0x4F) {
                y1 = 0x4F;
            }
            if (o->x < x0 || o->x > x1 || o->y < y0 || o->y > y1) {
                o->estado = OBJETO_FUERA;
                o->desvanece = 0;
                o->banderas ^= BANDERA_OCUPA;
                if (g_ocupacion[o->x][o->y] != NUMERO_KAIN) {
                    g_ocupacion[o->x][o->y] = 0;
                }
                if (o->tipo == PERSONAJE_OTTMAR) {
                    Voz_Encola(0x97);
                }
                if (o->bando != 0) {
                    if (g_refuerzos1 != 0 && Objeto_CreaEnBorde(1) != 0) {
                        g_refuerzos1--;
                    }
                } else if (g_refuerzos0 != 0 && Objeto_CreaEnBorde(0) != 0) {
                    g_refuerzos0--;
                }
            }
        }
    }
    for (i = 0, e = g_efectos; i < 64; i++, e++) {
        if (e->estado < EFECTO_MANCHA) {
            Efecto_Anima(e);
        }
    }
    if (g_stoptime != 0) {
        g_stoptime--;
        if (g_stoptime == 0x32) {
            g_rastro_copias = 1;
        }
        if (g_stoptime == 0) {
            g_rastro_guardadas = 0;
            g_rastro_copias = 0;
        }
    }
}
