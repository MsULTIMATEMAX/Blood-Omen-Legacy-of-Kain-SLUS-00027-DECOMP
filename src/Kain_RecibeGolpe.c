#include "funciones.h"

/* 0x8003052C: el objeto o golpea a Kain con su fuerza. No hace nada con FORMA_NIEBLA (salvo los
 * golpes de los de BANDERA_FANTASMA), si Kain ya muere (KAIN_MUERE o mas) ni mientras parpadea
 * (g_parpadeo). El dano:
 * - Con ARMADURA_CAOS lo recibe el propio objeto (menos PERSONAJE_OSITO, los de CLASE_JEFE y los de
 *   BANDERA_TRAMPA), que puede morir (Kain_GolpeaObjeto).
 * - Con g_armadura_espectral la energia para la mitad, y se gasta.
 * - Si no, se le resta la defensa.
 * Despues baja la energia (BANDERA_FANTASMA) o la vida (con g_repel solo la hiere Bane, y la mitad;
 * Kain_CompruebaVida mira si Kain muere) y Kain pasa a KAIN_EMPUJADO, mirando hacia donde lo empuja
 * el golpe (a, o BANDERA_REVIENTA: segun la casilla de los dos; si no, la direccion del objeto).
 * Bane ademas sale despedido: Objeto_PoneEmpujado y Sonido_TocaGolpeObjeto. */
void Kain_RecibeGolpe(Objeto *o, int a)
{
    short dano;
    short mitad;
    int forma;
    int n;
    int dx;
    int dy;
    int resto;
    int bit;
    int nueva;

    dano = o->fuerza;
    forma = g_kain->forma;
    if (forma == FORMA_NIEBLA && !(o->banderas & BANDERA_FANTASMA)) {
        return;
    }
    if (g_kain->estado >= KAIN_MUERE) {
        return;
    }
    if (g_parpadeo != 0) {
        return;
    }
    if (o->estado == OBJETO_ATACA) {
        bit = o->ataque_banderas & PEGA_VENENO;
    } else {
        bit = o->ataque2_banderas & PEGA_VENENO;
    }
    if (bit != 0 && forma != FORMA_POSEIDO && g_repel == 0) {
        g_veneno = 100;
        g_barra_veneno = 0;
        g_veneno_baja = 0;
    }
    if (g_kain->armadura == ARMADURA_CAOS && o->clase != CLASE_JEFE && o->tipo != PERSONAJE_OSITO
        && !(o->banderas & BANDERA_TRAMPA)) {
        o->vida -= dano;
        if (o->vida <= 0) {
            Kain_GolpeaObjeto(o, 1);
        }
    } else if (g_armadura_espectral != 0) {
        dano = o->fuerza;
        mitad = dano >> 1;
        if (mitad < g_kain->energia) {
            dano = mitad;
            g_kain->energia -= mitad;
        } else {
            dano -= 10;
            dano -= g_kain->energia >> 2;
            g_kain->energia = 0;
        }
    } else {
        dano -= g_kain->defensa;
    }
    if (g_repel == 0 || o->tipo == PERSONAJE_BANE) {
        Sonido_TocaHeridaKain();
    }
    if (dano > 0 && (g_repel == 0 || o->tipo == PERSONAJE_BANE)) {
        if ((o->banderas & BANDERA_FANTASMA) && g_kain->forma != FORMA_NIEBLA) {
            g_kain->energia -= dano;
            if (g_kain->energia < 0) {
                g_kain->energia = 0;
            }
        } else {
            resto = dano;
            n = g_kain->vida;
            if (g_repel > 0) {
                g_kain->vida = n - (resto >> 1);
            } else {
                g_kain->vida = n - resto;
            }
            Kain_CompruebaVida();
        }
        if (g_kain->estado < KAIN_MUERE && g_kain->estado != KAIN_HECHIZO && g_kain->forma == forma
            && g_kain->forma != FORMA_NIEBLA) {
            g_kain->paso = 0;
            if (g_kain->estado != KAIN_EMPUJADO) {
                g_kain_estado_antes = g_kain->estado;
                g_kain_accion_antes = g_kain->accion;
            }
            g_kain->accion = ACCION_EMPUJADO;
            g_kain->estado = KAIN_EMPUJADO;
            g_kain->empuje = 7;
            if (a != 0 || (o->banderas & BANDERA_REVIENTA)) {
                n = 0;
                dx = g_kain->x - (o->px >> 21);
                dy = g_kain->y - (o->py >> 21);
                if (dx < 0) {
                    n = LADO_IZQUIERDA;
                } else if (dx > 0) {
                    n = LADO_DERECHA;
                }
                if (dy < 0) {
                    n++;
                } else if (dy > 0) {
                    n += LADO_ABAJO;
                }
                nueva = g_direccion_signos[n];
                g_kain->dir_empuje = nueva;
            } else {
                g_kain->dir_empuje = o->dir;
            }
            if (g_kain->dir_empuje == DIR_NINGUNA) {
                g_kain->empuje = 0;
                g_kain->dir_empuje = DIR_ARRIBA;
                g_kain->accion = ACCION_ANDA;
                g_kain->estado = KAIN_ANDA;
            }
        }
        if (o->tipo == PERSONAJE_BANE) {
            Objeto_PoneEmpujado(o);
            o->empuje = 7;
            o->dir_empuje = g_kain->dir;
            Sonido_TocaGolpeObjeto(o);
            o->paso = 1;
        }
    }
    if (g_kain->forma != FORMA_POSEIDO) {
        g_kain->velocidad = g_kain->velocidad_normal;
        g_kain->espera = g_kain->espera_normal;
    }
    g_kain->golpe = 0;
}
