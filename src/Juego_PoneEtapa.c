#include "funciones.h"

/* 0x80075798: deja a Kain como en la etapa n de la partida (0, casi al empezar;
 * 10, al final): vida y magia (vida y energia, con sus maximos vida_max y
 * energia_max), su barra (g_barra_energia y g_barra_energia_max, como
 * Marcador_PoneEnergia y Marcador_PoneEnergiaMax), los campos nivel a resiste_nieve y
 * las listas de g_inventario: Inventario_DaHechizo (13 cosas), 9 cargas de cada
 * objeto (Inventario_DaObjeto), Inventario_DaForma y Inventario_DaEquipo. La
 * llaman Inventario_Da (objetos 48 en adelante) y Malek_RepiteAtaque: parece para
 * pruebas. */
void Juego_PoneEtapa(int n)
{
    int i;

    switch (n) {
    case 10:
        g_kain->vida_max = 340;
        g_kain->energia_max = 390;
        g_kain->vida = g_kain->vida_max;
        g_kain->energia = g_kain->energia_max;
        g_barra_energia = g_kain->energia * 136 / 400;
        g_barra_energia_max = 39;
        g_kain->nivel = 3;
        g_kain->regeneracion = 3;
        g_piezas = 8;
        g_kain->resiste_lluvia = 1;
        g_kain->resiste_nieve = 1;
        g_beguile_hay = 1;
        Inventario_DaHechizo(HECHIZO_TELEPORT);
        Inventario_DaHechizo(HECHIZO_LIGHT);
        Inventario_DaHechizo(HECHIZO_ENERBOLT);
        Inventario_DaHechizo(HECHIZO_HATE);
        Inventario_DaHechizo(HECHIZO_REPEL);
        Inventario_DaHechizo(HECHIZO_STUN);
        Inventario_DaHechizo(HECHIZO_SLOWCHAR);
        Inventario_DaHechizo(HECHIZO_CONTROL);
        Inventario_DaHechizo(HECHIZO_BLDGOUT);
        Inventario_DaHechizo(HECHIZO_BLSHOWER);
        Inventario_DaHechizo(HECHIZO_LITENING);
        Inventario_DaHechizo(HECHIZO_SPDEATH);
        Inventario_DaHechizo(HECHIZO_SPWRACK);
        for (i = 1; i < 10; i++) {
            Inventario_DaObjeto(HECHIZO_RESTORE);
            Inventario_DaObjeto(HECHIZO_IMPLODE);
            Inventario_DaObjeto(HECHIZO_FLAY);
            Inventario_DaObjeto(HECHIZO_PUTRESCE);
            Inventario_DaObjeto(HECHIZO_ENERBANK);
            Inventario_DaObjeto(HECHIZO_ANTITOXN);
            Inventario_DaObjeto(HECHIZO_STOPTIME);
            Inventario_DaObjeto(HECHIZO_DEATHMIX);
        }
        Inventario_DaForma(DA_FORMA_NORMAL);
        Inventario_DaForma(DA_FORMA_MURCIELAGO);
        Inventario_DaForma(DA_FORMA_LOBO);
        Inventario_DaForma(DA_FORMA_DISFRAZ);
        Inventario_DaForma(DA_FORMA_NIEBLA);
        Inventario_DaEquipo(EQUIPO_ARMADURA_HUESO);
        Inventario_DaEquipo(EQUIPO_ARMADURA_CAOS);
        Inventario_DaEquipo(EQUIPO_ARMADURA_CARNE);
        Inventario_DaEquipo(EQUIPO_ARMADURA_ESPECTRAL);
        Inventario_DaEquipo(EQUIPO_MAZA);
        Inventario_DaEquipo(EQUIPO_HACHA);
        Inventario_DaEquipo(EQUIPO_ESPADA_FUEGO);
        Inventario_DaEquipo(EQUIPO_ESPADA_ALMAS);
        break;
    case 9:
        g_kain->vida_max = 320;
        g_kain->energia_max = 370;
        g_kain->vida = g_kain->vida_max;
        g_kain->energia = g_kain->energia_max;
        g_barra_energia = g_kain->energia * 136 / 400;
        g_barra_energia_max = 37;
        g_kain->nivel = 3;
        g_kain->regeneracion = 3;
        g_piezas = 8;
        g_kain->resiste_lluvia = 1;
        g_kain->resiste_nieve = 1;
        g_beguile_hay = 1;
        Inventario_DaHechizo(HECHIZO_TELEPORT);
        Inventario_DaHechizo(HECHIZO_LIGHT);
        Inventario_DaHechizo(HECHIZO_ENERBOLT);
        Inventario_DaHechizo(HECHIZO_HATE);
        Inventario_DaHechizo(HECHIZO_REPEL);
        Inventario_DaHechizo(HECHIZO_STUN);
        Inventario_DaHechizo(HECHIZO_SLOWCHAR);
        Inventario_DaHechizo(HECHIZO_CONTROL);
        Inventario_DaHechizo(HECHIZO_BLDGOUT);
        Inventario_DaHechizo(HECHIZO_BLSHOWER);
        Inventario_DaHechizo(HECHIZO_LITENING);
        Inventario_DaHechizo(HECHIZO_SPDEATH);
        Inventario_DaHechizo(HECHIZO_SPWRACK);
        for (i = 1; i < 10; i++) {
            Inventario_DaObjeto(HECHIZO_RESTORE);
            Inventario_DaObjeto(HECHIZO_IMPLODE);
            Inventario_DaObjeto(HECHIZO_FLAY);
            Inventario_DaObjeto(HECHIZO_PUTRESCE);
            Inventario_DaObjeto(HECHIZO_ENERBANK);
            Inventario_DaObjeto(HECHIZO_ANTITOXN);
            Inventario_DaObjeto(HECHIZO_STOPTIME);
            Inventario_DaObjeto(HECHIZO_DEATHMIX);
        }
        Inventario_DaForma(DA_FORMA_NORMAL);
        Inventario_DaForma(DA_FORMA_MURCIELAGO);
        Inventario_DaForma(DA_FORMA_LOBO);
        Inventario_DaForma(DA_FORMA_DISFRAZ);
        Inventario_DaForma(DA_FORMA_NIEBLA);
        Inventario_DaEquipo(EQUIPO_ARMADURA_HUESO);
        Inventario_DaEquipo(EQUIPO_ARMADURA_CAOS);
        Inventario_DaEquipo(EQUIPO_ARMADURA_CARNE);
        Inventario_DaEquipo(EQUIPO_ARMADURA_ESPECTRAL);
        Inventario_DaEquipo(EQUIPO_MAZA);
        Inventario_DaEquipo(EQUIPO_HACHA);
        Inventario_DaEquipo(EQUIPO_ESPADA_FUEGO);
        Inventario_DaEquipo(EQUIPO_ESPADA_ALMAS);
        break;
    case 8:
        g_kain->vida_max = 300;
        g_kain->energia_max = 350;
        g_kain->vida = g_kain->vida_max;
        g_kain->energia = g_kain->energia_max;
        g_barra_energia = g_kain->energia * 136 / 400;
        g_barra_energia_max = 36;
        g_kain->nivel = 3;
        g_kain->regeneracion = 3;
        g_piezas = 8;
        g_kain->resiste_lluvia = 1;
        g_kain->resiste_nieve = 1;
        g_beguile_hay = 1;
        Inventario_DaHechizo(HECHIZO_TELEPORT);
        Inventario_DaHechizo(HECHIZO_LIGHT);
        Inventario_DaHechizo(HECHIZO_ENERBOLT);
        Inventario_DaHechizo(HECHIZO_HATE);
        Inventario_DaHechizo(HECHIZO_REPEL);
        Inventario_DaHechizo(HECHIZO_STUN);
        Inventario_DaHechizo(HECHIZO_SLOWCHAR);
        Inventario_DaHechizo(HECHIZO_CONTROL);
        Inventario_DaHechizo(HECHIZO_BLDGOUT);
        Inventario_DaHechizo(HECHIZO_BLSHOWER);
        Inventario_DaHechizo(HECHIZO_LITENING);
        Inventario_DaHechizo(HECHIZO_SPDEATH);
        Inventario_DaHechizo(HECHIZO_SPWRACK);
        for (i = 1; i < 10; i++) {
            Inventario_DaObjeto(HECHIZO_RESTORE);
            Inventario_DaObjeto(HECHIZO_IMPLODE);
            Inventario_DaObjeto(HECHIZO_FLAY);
            Inventario_DaObjeto(HECHIZO_PUTRESCE);
            Inventario_DaObjeto(HECHIZO_ENERBANK);
            Inventario_DaObjeto(HECHIZO_ANTITOXN);
            Inventario_DaObjeto(HECHIZO_STOPTIME);
            Inventario_DaObjeto(HECHIZO_DEATHMIX);
        }
        Inventario_DaForma(DA_FORMA_NORMAL);
        Inventario_DaForma(DA_FORMA_MURCIELAGO);
        Inventario_DaForma(DA_FORMA_LOBO);
        Inventario_DaForma(DA_FORMA_DISFRAZ);
        Inventario_DaForma(DA_FORMA_NIEBLA);
        Inventario_DaEquipo(EQUIPO_ARMADURA_HUESO);
        Inventario_DaEquipo(EQUIPO_ARMADURA_CAOS);
        Inventario_DaEquipo(EQUIPO_ARMADURA_CARNE);
        Inventario_DaEquipo(EQUIPO_ARMADURA_ESPECTRAL);
        Inventario_DaEquipo(EQUIPO_MAZA);
        Inventario_DaEquipo(EQUIPO_HACHA);
        Inventario_DaEquipo(EQUIPO_ESPADA_FUEGO);
        Inventario_DaEquipo(EQUIPO_ESPADA_ALMAS);
        break;
    case 7:
        g_kain->vida_max = 310;
        g_kain->energia_max = 360;
        g_kain->vida = g_kain->vida_max;
        g_kain->energia = g_kain->energia_max;
        g_barra_energia = g_kain->energia * 136 / 400;
        g_barra_energia_max = 36;
        g_kain->nivel = 3;
        g_kain->regeneracion = 3;
        g_piezas = 8;
        g_kain->resiste_lluvia = 1;
        g_kain->resiste_nieve = 1;
        g_beguile_hay = 1;
        Inventario_DaHechizo(HECHIZO_TELEPORT);
        Inventario_DaHechizo(HECHIZO_LIGHT);
        Inventario_DaHechizo(HECHIZO_ENERBOLT);
        Inventario_DaHechizo(HECHIZO_HATE);
        Inventario_DaHechizo(HECHIZO_REPEL);
        Inventario_DaHechizo(HECHIZO_STUN);
        Inventario_DaHechizo(HECHIZO_SLOWCHAR);
        Inventario_DaHechizo(HECHIZO_CONTROL);
        Inventario_DaHechizo(HECHIZO_BLDGOUT);
        Inventario_DaHechizo(HECHIZO_BLSHOWER);
        Inventario_DaHechizo(HECHIZO_LITENING);
        Inventario_DaHechizo(HECHIZO_SPDEATH);
        Inventario_DaHechizo(HECHIZO_SPWRACK);
        for (i = 1; i < 10; i++) {
            Inventario_DaObjeto(HECHIZO_RESTORE);
            Inventario_DaObjeto(HECHIZO_IMPLODE);
            Inventario_DaObjeto(HECHIZO_FLAY);
            Inventario_DaObjeto(HECHIZO_PUTRESCE);
            Inventario_DaObjeto(HECHIZO_ENERBANK);
            Inventario_DaObjeto(HECHIZO_ANTITOXN);
            Inventario_DaObjeto(HECHIZO_STOPTIME);
        }
        Inventario_DaForma(DA_FORMA_NORMAL);
        Inventario_DaForma(DA_FORMA_MURCIELAGO);
        Inventario_DaForma(DA_FORMA_LOBO);
        Inventario_DaForma(DA_FORMA_DISFRAZ);
        Inventario_DaForma(DA_FORMA_NIEBLA);
        Inventario_DaEquipo(EQUIPO_ARMADURA_HUESO);
        Inventario_DaEquipo(EQUIPO_ARMADURA_CAOS);
        Inventario_DaEquipo(EQUIPO_ARMADURA_CARNE);
        Inventario_DaEquipo(EQUIPO_ARMADURA_ESPECTRAL);
        Inventario_DaEquipo(EQUIPO_MAZA);
        Inventario_DaEquipo(EQUIPO_HACHA);
        Inventario_DaEquipo(EQUIPO_ESPADA_FUEGO);
        Inventario_DaEquipo(EQUIPO_ESPADA_ALMAS);
        break;
    case 6:
        g_kain->vida_max = 290;
        g_kain->energia_max = 330;
        g_kain->vida = g_kain->vida_max;
        g_kain->energia = g_kain->energia_max;
        g_barra_energia = g_kain->energia * 136 / 400;
        g_barra_energia_max = 33;
        g_kain->nivel = 2;
        g_kain->regeneracion = 2;
        g_piezas = 7;
        g_kain->resiste_lluvia = 1;
        g_kain->resiste_nieve = 1;
        Inventario_DaHechizo(HECHIZO_TELEPORT);
        Inventario_DaHechizo(HECHIZO_LIGHT);
        Inventario_DaHechizo(HECHIZO_ENERBOLT);
        Inventario_DaHechizo(HECHIZO_HATE);
        Inventario_DaHechizo(HECHIZO_REPEL);
        Inventario_DaHechizo(HECHIZO_STUN);
        Inventario_DaHechizo(HECHIZO_SLOWCHAR);
        Inventario_DaHechizo(HECHIZO_CONTROL);
        Inventario_DaHechizo(HECHIZO_BLDGOUT);
        Inventario_DaHechizo(HECHIZO_BLSHOWER);
        Inventario_DaHechizo(HECHIZO_LITENING);
        Inventario_DaHechizo(HECHIZO_SPDEATH);
        for (i = 1; i < 10; i++) {
            Inventario_DaObjeto(HECHIZO_RESTORE);
            Inventario_DaObjeto(HECHIZO_IMPLODE);
            Inventario_DaObjeto(HECHIZO_FLAY);
            Inventario_DaObjeto(HECHIZO_PUTRESCE);
            Inventario_DaObjeto(HECHIZO_ENERBANK);
            Inventario_DaObjeto(HECHIZO_ANTITOXN);
        }
        Inventario_DaForma(DA_FORMA_NORMAL);
        Inventario_DaForma(DA_FORMA_MURCIELAGO);
        Inventario_DaForma(DA_FORMA_LOBO);
        Inventario_DaForma(DA_FORMA_DISFRAZ);
        Inventario_DaForma(DA_FORMA_NIEBLA);
        Inventario_DaEquipo(EQUIPO_ARMADURA_HUESO);
        Inventario_DaEquipo(EQUIPO_ARMADURA_CAOS);
        Inventario_DaEquipo(EQUIPO_ARMADURA_CARNE);
        Inventario_DaEquipo(EQUIPO_ARMADURA_ESPECTRAL);
        Inventario_DaEquipo(EQUIPO_MAZA);
        Inventario_DaEquipo(EQUIPO_HACHA);
        Inventario_DaEquipo(EQUIPO_ESPADA_FUEGO);
        Inventario_DaEquipo(EQUIPO_ESPADA_ALMAS);
        break;
    case 5:
        g_kain->vida_max = 250;
        g_kain->energia_max = 260;
        g_kain->vida = g_kain->vida_max;
        g_kain->energia = g_kain->energia_max;
        g_barra_energia = g_kain->energia * 136 / 400;
        g_barra_energia_max = 26;
        g_kain->nivel = 2;
        g_kain->regeneracion = 2;
        g_piezas = 6;
        g_kain->resiste_lluvia = 1;
        g_kain->resiste_nieve = 1;
        Inventario_DaHechizo(HECHIZO_TELEPORT);
        Inventario_DaHechizo(HECHIZO_LIGHT);
        Inventario_DaHechizo(HECHIZO_ENERBOLT);
        Inventario_DaHechizo(HECHIZO_HATE);
        Inventario_DaHechizo(HECHIZO_REPEL);
        Inventario_DaHechizo(HECHIZO_STUN);
        Inventario_DaHechizo(HECHIZO_SLOWCHAR);
        Inventario_DaHechizo(HECHIZO_CONTROL);
        Inventario_DaHechizo(HECHIZO_BLDGOUT);
        Inventario_DaHechizo(HECHIZO_BLSHOWER);
        Inventario_DaHechizo(HECHIZO_LITENING);
        Inventario_DaHechizo(HECHIZO_SPDEATH);
        for (i = 1; i < 10; i++) {
            Inventario_DaObjeto(HECHIZO_RESTORE);
            Inventario_DaObjeto(HECHIZO_IMPLODE);
            Inventario_DaObjeto(HECHIZO_FLAY);
            Inventario_DaObjeto(HECHIZO_PUTRESCE);
            Inventario_DaObjeto(HECHIZO_ENERBANK);
            Inventario_DaObjeto(HECHIZO_ANTITOXN);
        }
        Inventario_DaForma(DA_FORMA_NORMAL);
        Inventario_DaForma(DA_FORMA_MURCIELAGO);
        Inventario_DaForma(DA_FORMA_LOBO);
        Inventario_DaForma(DA_FORMA_DISFRAZ);
        Inventario_DaForma(DA_FORMA_NIEBLA);
        Inventario_DaEquipo(EQUIPO_ARMADURA_HUESO);
        Inventario_DaEquipo(EQUIPO_ARMADURA_CAOS);
        Inventario_DaEquipo(EQUIPO_ARMADURA_CARNE);
        Inventario_DaEquipo(EQUIPO_MAZA);
        Inventario_DaEquipo(EQUIPO_HACHA);
        Inventario_DaEquipo(EQUIPO_ESPADA_FUEGO);
        break;
    case 4:
        g_kain->vida_max = 210;
        g_kain->energia_max = 210;
        g_kain->vida = g_kain->vida_max;
        g_kain->energia = g_kain->energia_max;
        g_barra_energia = g_kain->energia * 136 / 400;
        g_barra_energia_max = 21;
        g_kain->nivel = 2;
        g_kain->regeneracion = 1;
        g_piezas = 5;
        g_kain->resiste_lluvia = 1;
        g_kain->resiste_nieve = 1;
        Inventario_DaHechizo(HECHIZO_TELEPORT);
        Inventario_DaHechizo(HECHIZO_LIGHT);
        Inventario_DaHechizo(HECHIZO_ENERBOLT);
        Inventario_DaHechizo(HECHIZO_HATE);
        Inventario_DaHechizo(HECHIZO_REPEL);
        Inventario_DaHechizo(HECHIZO_STUN);
        Inventario_DaHechizo(HECHIZO_SLOWCHAR);
        Inventario_DaHechizo(HECHIZO_CONTROL);
        Inventario_DaHechizo(HECHIZO_BLDGOUT);
        for (i = 1; i < 10; i++) {
            Inventario_DaObjeto(HECHIZO_RESTORE);
            Inventario_DaObjeto(HECHIZO_IMPLODE);
            Inventario_DaObjeto(HECHIZO_FLAY);
            Inventario_DaObjeto(HECHIZO_PUTRESCE);
            Inventario_DaObjeto(HECHIZO_ENERBANK);
            Inventario_DaObjeto(HECHIZO_ANTITOXN);
        }
        Inventario_DaForma(DA_FORMA_NORMAL);
        Inventario_DaForma(DA_FORMA_MURCIELAGO);
        Inventario_DaForma(DA_FORMA_LOBO);
        Inventario_DaForma(DA_FORMA_DISFRAZ);
        Inventario_DaForma(DA_FORMA_NIEBLA);
        Inventario_DaEquipo(EQUIPO_ARMADURA_HUESO);
        Inventario_DaEquipo(EQUIPO_ARMADURA_CAOS);
        Inventario_DaEquipo(EQUIPO_MAZA);
        Inventario_DaEquipo(EQUIPO_HACHA);
        Inventario_DaEquipo(EQUIPO_ESPADA_FUEGO);
        break;
    case 3:
        g_kain->vida_max = 170;
        g_kain->energia_max = 160;
        g_kain->vida = g_kain->vida_max;
        g_kain->energia = g_kain->energia_max;
        g_barra_energia = g_kain->energia * 136 / 400;
        g_barra_energia_max = 16;
        g_kain->nivel = 1;
        g_kain->regeneracion = 1;
        g_piezas = 4;
        g_kain->resiste_lluvia = 1;
        g_kain->resiste_nieve = 1;
        Inventario_DaHechizo(HECHIZO_TELEPORT);
        Inventario_DaHechizo(HECHIZO_LIGHT);
        Inventario_DaHechizo(HECHIZO_ENERBOLT);
        Inventario_DaHechizo(HECHIZO_HATE);
        Inventario_DaHechizo(HECHIZO_REPEL);
        Inventario_DaHechizo(HECHIZO_STUN);
        Inventario_DaHechizo(HECHIZO_SLOWCHAR);
        for (i = 1; i < 10; i++) {
            Inventario_DaObjeto(HECHIZO_RESTORE);
            Inventario_DaObjeto(HECHIZO_IMPLODE);
            Inventario_DaObjeto(HECHIZO_FLAY);
            Inventario_DaObjeto(HECHIZO_PUTRESCE);
        }
        Inventario_DaForma(DA_FORMA_NORMAL);
        Inventario_DaForma(DA_FORMA_MURCIELAGO);
        Inventario_DaForma(DA_FORMA_LOBO);
        Inventario_DaForma(DA_FORMA_DISFRAZ);
        Inventario_DaForma(DA_FORMA_NIEBLA);
        Inventario_DaEquipo(EQUIPO_ARMADURA_HUESO);
        Inventario_DaEquipo(EQUIPO_MAZA);
        Inventario_DaEquipo(EQUIPO_HACHA);
        break;
    case 2:
        g_kain->vida_max = 120;
        g_kain->energia_max = 110;
        g_kain->vida = g_kain->vida_max;
        g_kain->energia = g_kain->energia_max;
        g_barra_energia = g_kain->energia * 136 / 400;
        g_barra_energia_max = 11;
        g_kain->nivel = 1;
        g_kain->regeneracion = 1;
        g_piezas = 3;
        g_kain->resiste_lluvia = 1;
        g_kain->resiste_nieve = 1;
        Inventario_DaHechizo(HECHIZO_TELEPORT);
        Inventario_DaHechizo(HECHIZO_LIGHT);
        Inventario_DaHechizo(HECHIZO_ENERBOLT);
        Inventario_DaHechizo(HECHIZO_HATE);
        Inventario_DaHechizo(HECHIZO_REPEL);
        for (i = 1; i < 10; i++) {
            Inventario_DaObjeto(HECHIZO_RESTORE);
            Inventario_DaObjeto(HECHIZO_IMPLODE);
            Inventario_DaObjeto(HECHIZO_FLAY);
            Inventario_DaObjeto(HECHIZO_PUTRESCE);
        }
        Inventario_DaForma(DA_FORMA_NORMAL);
        Inventario_DaForma(DA_FORMA_MURCIELAGO);
        Inventario_DaForma(DA_FORMA_LOBO);
        Inventario_DaForma(DA_FORMA_DISFRAZ);
        Inventario_DaEquipo(EQUIPO_ARMADURA_HUESO);
        Inventario_DaEquipo(EQUIPO_MAZA);
        break;
    case 1:
        g_kain->vida_max = 70;
        g_kain->energia_max = 30;
        g_kain->vida = g_kain->vida_max;
        g_kain->energia = g_kain->energia_max;
        g_barra_energia = g_kain->energia * 136 / 400;
        g_barra_energia_max = 3;
        g_kain->nivel = 1;
        g_piezas = 2;
        g_kain->resiste_lluvia = 1;
        Inventario_DaHechizo(HECHIZO_TELEPORT);
        Inventario_DaHechizo(HECHIZO_LIGHT);
        Inventario_DaHechizo(HECHIZO_ENERBOLT);
        for (i = 1; i < 10; i++) {
            Inventario_DaObjeto(HECHIZO_RESTORE);
            Inventario_DaObjeto(HECHIZO_IMPLODE);
            Inventario_DaObjeto(HECHIZO_FLAY);
        }
        Inventario_DaForma(DA_FORMA_NORMAL);
        Inventario_DaForma(DA_FORMA_MURCIELAGO);
        Inventario_DaForma(DA_FORMA_LOBO);
        Inventario_DaForma(DA_FORMA_DISFRAZ);
        Inventario_DaEquipo(EQUIPO_MAZA);
        break;
    case 0:
        g_kain->vida_max = 60;
        g_kain->energia_max = 20;
        g_kain->vida = g_kain->vida_max;
        g_kain->energia = g_kain->energia_max;
        g_barra_energia = g_kain->energia * 136 / 400;
        g_barra_energia_max = 2;
        g_kain->nivel = 0;
        g_piezas = 1;
        Inventario_DaHechizo(HECHIZO_TELEPORT);
        Inventario_DaHechizo(HECHIZO_LIGHT);
        for (i = 1; i < 10; i++) {
            Inventario_DaObjeto(HECHIZO_RESTORE);
        }
        Inventario_DaForma(DA_FORMA_NORMAL);
        break;
    }
}
