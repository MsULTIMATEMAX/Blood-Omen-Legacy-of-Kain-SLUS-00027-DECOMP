#include "funciones.h"

/* 0x80043C24: en el cuadro justo de su animacion, el objeto o lanza su efecto (Efecto_LanzaObjeto
 * con el numero segun el tipo) y pone BANDERA_YA_DISPARO para no repetirlo. En los que tienen
 * direcciones el cuadro es dir_anim (direccion) por los cuadros de cada una mas el del disparo, con
 * OBJETO_ATACA. PERSONAJE_ESPANTAPAJAROS lanza dos al azar, PERSONAJE_PUAS ocho (uno por
 * direccion), Malek los de Malek_DisparaAbanico y PERSONAJE_PLANTA_PINCHOS repite cada 4
 * cuadros. */
void Objeto_Dispara(Objeto *o)
{
    long resta[4] = { 0, 0, 0, 1 };
    int i;

    if ((o->banderas & BANDERA_YA_DISPARO) && o->tipo != PERSONAJE_PLANTA_PINCHOS) {
        return;
    }
    if ((o->tipo == PERSONAJE_FLECHAS_ABAJO || o->tipo == PERSONAJE_FLECHAS_DERECHA
           || o->tipo == PERSONAJE_FLECHAS_IZQUIERDA) && o->cuadro == 2) {
        Efecto_LanzaObjeto(o, o->tipo - 0x63, 0);
        o->banderas |= BANDERA_YA_DISPARO;
    }
    if ((o->tipo == PERSONAJE_FUEGO_DERECHA || o->tipo == PERSONAJE_FUEGO_IZQUIERDA
           || o->tipo == PERSONAJE_FUEGO_ABAJO) && o->cuadro == 3) {
        Efecto_LanzaObjeto(o, o->tipo - 0x71 - resta[o->tipo - 0x8D], 0);
        o->banderas |= BANDERA_YA_DISPARO;
    } else if (o->tipo == PERSONAJE_PLANTA_PINCHOS) {
        if (((o->cuadro - 1) & 3) == 0) {
            if (!(o->banderas & BANDERA_YA_DISPARO)) {
                Efecto_LanzaObjeto(o, PROYECTIL_PINCHO, 0);
                o->banderas |= BANDERA_YA_DISPARO;
            }
        } else {
            o->banderas &= ~BANDERA_YA_DISPARO;
        }
    } else if (o->tipo == PERSONAJE_PLANTA_GAS && o->cuadro == 7) {
        Efecto_LanzaObjeto(o, PROYECTIL_GAS, 0);
        o->banderas |= BANDERA_YA_DISPARO;
    } else if (o->estado == OBJETO_ATACA && o->tipo == PERSONAJE_TENTACULOS && o->cuadro == o->dir_anim * 27 + 18) {
        Efecto_LanzaObjeto(o, PROYECTIL_TENTACULOS, 0);
        o->banderas |= BANDERA_YA_DISPARO;
    } else if (o->estado == OBJETO_ATACA && o->tipo == PERSONAJE_CUCHILLOS_BLANCO
               && o->cuadro == o->dir_anim * 29 + 23) {
        Efecto_LanzaObjeto(o, PROYECTIL_CUCHILLO_BLANCO, 0);
        o->banderas |= BANDERA_YA_DISPARO;
    } else if (o->estado == OBJETO_ATACA && o->tipo == PERSONAJE_ESPANTAPAJAROS && o->cuadro == o->dir_anim * 21 + 9) {
        if (Azar_Entre(0, 1)) {
            Efecto_LanzaObjeto(o, PROYECTIL_CUERVO, 0);
            o->banderas |= BANDERA_YA_DISPARO;
        }
        if (Azar_Entre(0, 1)) {
            Efecto_LanzaObjeto(o, PROYECTIL_CUERVO2, 0);
            o->banderas |= BANDERA_YA_DISPARO;
        }
    } else if (o->estado == OBJETO_ATACA && o->tipo == PERSONAJE_CUCHILLOS_MORADO
               && o->cuadro == o->dir_anim * 29 + 22) {
        Efecto_LanzaObjeto(o, PROYECTIL_CUCHILLO_MORADO, 0);
        o->banderas |= BANDERA_YA_DISPARO;
    } else if (o->estado == OBJETO_ATACA && o->tipo == PERSONAJE_ESPECTRO_NARANJA
               && o->cuadro == o->dir_anim * 28 + 18) {
        Efecto_LanzaObjeto(o, PROYECTIL_ESPECTRO_NARANJA, 0);
        o->banderas |= BANDERA_YA_DISPARO;
    } else if (o->estado == OBJETO_ATACA && o->tipo == PERSONAJE_AZIMUTH && o->cuadro == o->dir_anim * 49 + 22) {
        Efecto_LanzaObjeto(o, PROYECTIL_AZIMUTH, 0);
        o->banderas |= BANDERA_YA_DISPARO;
    } else if (o->estado == OBJETO_ATACA && o->tipo == PERSONAJE_ELZEVIR && o->cuadro == o->dir_anim * 31 + 23) {
        Efecto_LanzaObjeto(o, PROYECTIL_ELZEVIR, 0);
        o->banderas |= BANDERA_YA_DISPARO;
    } else if (o->estado == OBJETO_ATACA && o->tipo == PERSONAJE_DEJOULE && o->cuadro == o->dir_anim * 31 + 19) {
        Efecto_LanzaObjeto(o, PROYECTIL_DEJOULE, 0);
        o->banderas |= BANDERA_YA_DISPARO;
    } else if (o->estado == OBJETO_ATACA && o->tipo == PERSONAJE_DEMONIO_GRIS && o->cuadro == o->dir_anim * 38 + 15) {
        Efecto_LanzaObjeto(o, PROYECTIL_DEMONIO_GRIS, 0);
        o->banderas |= BANDERA_YA_DISPARO;
    } else if (o->estado == OBJETO_ATACA3 && o->tipo == PERSONAJE_MALEK && o->cuadro == o->dir_anim * 59 + 52) {
        Malek_DisparaAbanico(o);
        o->banderas |= BANDERA_YA_DISPARO;
    } else if (o->estado == OBJETO_ATACA && o->tipo == PERSONAJE_MOEBIUS && o->cuadro == o->dir_anim * 22 + 14) {
        Efecto_LanzaObjeto(o, PROYECTIL_MOEBIUS, 0);
        o->banderas |= BANDERA_YA_DISPARO;
    } else if (o->estado == OBJETO_ATACA && o->tipo == PERSONAJE_ESPECTRO_GRIS && o->cuadro == o->dir_anim * 45 + 19) {
        Efecto_LanzaObjeto(o, PROYECTIL_ESPECTRO, 0);
        o->banderas |= BANDERA_YA_DISPARO;
    } else if (o->estado == OBJETO_ATACA && o->tipo == PERSONAJE_ESPECTRO_MORADO
               && o->cuadro == o->dir_anim * 45 + 19) {
        Efecto_LanzaObjeto(o, PROYECTIL_ESPECTRO, 0);
        o->banderas |= BANDERA_YA_DISPARO;
    } else if (o->estado == OBJETO_ATACA && o->tipo == PERSONAJE_BOLA_ROJA && o->cuadro == o->dir_anim * 4 + 3) {
        Efecto_LanzaObjeto(o, PROYECTIL_BOLA_ROJA, 0);
        o->banderas |= BANDERA_YA_DISPARO;
    } else if (o->estado == OBJETO_ATACA && o->tipo == PERSONAJE_PUAS && o->cuadro == o->dir_anim * 20 + 17) {
        for (i = 0; i < 8; i++) {
            Efecto_LanzaObjeto(o, PROYECTIL_PUA, i);
        }
        o->banderas |= BANDERA_YA_DISPARO;
    } else if (o->estado == OBJETO_ATACA && o->tipo == PERSONAJE_LANZASANGRE && o->cuadro == o->dir_anim * 31 + 21) {
        Efecto_LanzaObjeto(o, PROYECTIL_SANGRE, 0);
        o->banderas |= BANDERA_YA_DISPARO;
    } else if (o->estado == OBJETO_ATACA && o->tipo == PERSONAJE_MUNECO_DISPARA && o->cuadro == o->dir_anim * 28 + 18) {
        Efecto_LanzaObjeto(o, PROYECTIL_MUNECO, 0);
        o->banderas |= BANDERA_YA_DISPARO;
    } else if (o->estado == OBJETO_ATACA && o->tipo == PERSONAJE_CUCHILLOS_ROJO && o->cuadro == o->dir_anim * 29 + 23
               && o->espera_cuenta == 0) {
        Efecto_LanzaObjeto(o, PROYECTIL_CUCHILLO_ROJO, 0);
    } else if (o->estado == OBJETO_ATACA && o->tipo == PERSONAJE_CUCHILLOS_MARRON && o->cuadro == o->dir_anim * 29 + 22
               && o->espera_cuenta == 0) {
        Efecto_LanzaObjeto(o, PROYECTIL_CUCHILLO_MARRON, 0);
    }
}
