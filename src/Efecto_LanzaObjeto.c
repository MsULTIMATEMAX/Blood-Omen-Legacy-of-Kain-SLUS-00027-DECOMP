#include "funciones.h"


/* 0x8004DC14: el objeto o lanza el proyectil tipo: lo pone en el primer hueco de los 64 de
 * g_efectos con los pixeles y la paleta del objeto, su velocidad (disparo_velocidad) y su dano
 * (fuerza2, o fuerza con ATAQUE_DISPARA). La direccion es la del objeto, salvo: PROYECTIL_PINCHO:
 * una de 4 segun el cuadro; las trampas de flechas y de fuego: fija segun el tipo; PROYECTIL_PUA:
 * dir. Con BANDERA_FANTASMA va a la mitad de velocidad y de dano. Al final lo mueve ya un paso con
 * Efecto_GolpeaAlSalir. */
void Efecto_LanzaObjeto(Objeto *o, unsigned char tipo, unsigned char dir)
{
    unsigned char t[4] = { DIR_DERECHA, DIR_IZQUIERDA, DIR_ABAJO, DIR_ARRIBA };
    Efecto *e;
    int i;

    for (i = 0, e = g_efectos; i < 64; i++, e++) {
        if (e->estado == EFECTO_LIBRE) {
            break;
        }
    }
    if (i < 64) {
        e->velocidad = o->disparo_velocidad;
        e->acel_x = o->disparo_acel_x;
        e->acel_y = o->disparo_acel_y;
        e->busca = o->disparo_busca;
        e->duracion = o->disparo_duracion;
        e->persigue = o->disparo_persigue;
        e->objetivo = 0;
        e->lanzador = o->numero;
        e->pixeles = g_personajes_sprite[o->plantilla].pixeles;
        e->fichas = g_personajes_sprite[o->plantilla].fichas;
        if (o->tipo == PERSONAJE_PLANTA_GAS || (o->banderas & BANDERA_FANTASMA)) {
            e->prim.clut = getClut(0x100, o->plantilla + 0xF0);
        } else {
            e->prim.clut = getClut(0, o->plantilla + 0xF0);
        }
        e->px = o->px;
        e->py = o->py;
        e->estado = EFECTO_VUELA;
        e->tipo_lanzador = o->tipo;
        e->lanzador = o->numero;
        e->tipo = tipo;
        e->paso = 0;
        e->cuadro = -1;
        e->banderas = o->disparo_banderas;
        if (e->tipo != PROYECTIL_PINCHO
            && (e->tipo < PROYECTIL_FLECHA_ABAJO || e->tipo > PROYECTIL_FLECHA_IZQUIERDA)
            && (e->tipo < PROYECTIL_FUEGO_DERECHA || e->tipo > PROYECTIL_FUEGO_ABAJO)) {
            if (e->tipo != PROYECTIL_GAS) {
                e->dir = o->dir;
                e->dir_anim = o->dir_anim;
                if (e->tipo != PROYECTIL_CUERVO && e->tipo != PROYECTIL_CUERVO2) {
                    Sonido_TocaMissile(o->x, o->y);
                }
            } else {
                e->dir_anim = DIR_ARRIBA;
                e->dir = DIR_ARRIBA;
            }
            if (e->tipo != PROYECTIL_PUA) {
                e->py -= g_proyectil_desde[e->tipo][e->dir_anim + g_abanico_fila][1] << 16;
                if (e->dir + g_abanico_dir >= 5) {
                    e->px += g_proyectil_desde[e->tipo][e->dir_anim + g_abanico_fila][0] << 16;
                } else {
                    e->px -= g_proyectil_desde[e->tipo][e->dir_anim + g_abanico_fila][0] << 16;
                }
            } else {
                e->dir = dir;
                e->py -= g_proyectil22_desde[e->dir_anim][dir][1] << 16;
                e->px -= g_proyectil22_desde[e->dir_anim][dir][0] << 16;
            }
        } else {
            Sonido_TocaMissile(o->x, o->y);
            if (e->tipo == PROYECTIL_PINCHO) {
                e->dir = t[(o->cuadro - 1) / 4];
                e->px -= g_proyectil_desde[e->tipo][(o->cuadro - 1) / 4][0] << 16;
                e->py -= g_proyectil_desde[e->tipo][(o->cuadro - 1) / 4][1] << 16;
                e->dir_anim = t[(o->cuadro - 1) / 4];
            } else {
                if (e->tipo == PROYECTIL_FLECHA_ABAJO || e->tipo == PROYECTIL_FUEGO_ABAJO) {
                    e->dir = DIR_ABAJO;
                } else if (e->tipo == PROYECTIL_FLECHA_DERECHA || e->tipo == PROYECTIL_FUEGO_DERECHA) {
                    e->dir = DIR_DERECHA;
                } else {
                    e->dir = DIR_IZQUIERDA;
                }
                e->dir_anim = DIR_ABAJO;
                e->py -= g_proyectil_desde[e->tipo][4][1] << 16;
                e->px -= g_proyectil_desde[e->tipo][e->dir_anim][0] << 16;
            }
        }
        if (o->ataque == ATAQUE_DISPARA) {
            e->fuerza = o->fuerza;
        } else {
            e->fuerza = o->fuerza2;
        }
        if (o->banderas & BANDERA_FANTASMA) {
            e->fuerza >>= 1;
            e->banderas |= PEGA_ENERGIA;
            e->velocidad >>= 1;
            e->acel_x >>= 1;
            e->acel_y >>= 1;
            e->duracion <<= 1;
        }
        e->vel_x = o->disparo_velocidad * g_paso_x[e->dir];
        e->vel_y = o->disparo_velocidad * g_paso_y[e->dir];
        Efecto_GolpeaAlSalir(e);
    }
}
