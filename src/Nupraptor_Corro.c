/* 0x8005F1E4-0x80060258: Nupraptor: el corro de efectos que gira a su alrededor, sus saltos y los
 * golpes que recibe. */
#include "funciones.h"

/* 0x8005F1E4: recorre las 36 primeras entradas de g_efectos. En las ocupadas (las que no son
 * EFECTO_LIBRE) cuya cuenta BRILLO se acabo, la recarga con 0x30 y, mientras g_nupraptor_fase sea
 * menor que 4, pone FILA_SE_ACABA. */
inline void Nupraptor_ApagaEfectos(void)
{
    int i;
    Efecto *e;

    e = g_efectos;
    for (i = 0; i < 0x24; i++, e++) {
        if (e->estado != EFECTO_LIBRE && BRILLO(e) <= 0) {
            BRILLO(e) = 0x30;
            if (g_nupraptor_fase < 4) {
                e->estado = FILA_SE_ACABA;
            }
        }
    }
}

/* 0x8005F24C: prepara el grupo g_nupraptor_grupo (4 entradas seguidas de g_efectos): BRILLO -0x2F
 * (van apareciendo), CORRO_NUPRAPTOR_GIRA o CORRO_NUPRAPTOR_GIRA_AL_REVES segun el grupo, angulos
 * de 90 en 90 (45 mas con CORRO_NUPRAPTOR_GIRA_AL_REVES), paleta 0x3E70, pagina g_pagina_jefe_suma
 * y gris medio. Despues pasa al grupo siguiente (de 0 a 3). */
void Nupraptor_LanzaCorro(void)
{
    Efecto *e;
    int i;
    short a;
    int ang;
    int gris;

    i = 0;
    gris = 0x80;
    ang = 0;
    for (e = &g_efectos[g_nupraptor_grupo * 4]; i < 4; e++) {
        e->paso = 0;
        e->lanzador = 0;
        BRILLO(e) = -0x2F;
        e->estado = ((g_nupraptor_grupo & 1) << 1) + 4;
        a = (e->estado == CORRO_NUPRAPTOR_GIRA_AL_REVES) ? ang + 0x2D : ang;
        ang += 0x5A;
        i++;
        e->tipo_lanzador = PERSONAJE_NUPRAPTOR;
        e->tipo = PROYECTIL_CORRO_NUPRAPTOR;
        ANGULO(e) = a;
        e->prim.clut = 0x3E70;
        e->prim.tpage = g_pagina_jefe_suma;
        SetShadeTex(&e->prim, 0);
        e->prim.r0 = gris;
        e->prim.g0 = gris;
        e->prim.b0 = gris;
        e->avisado = 0;
        CUENTA(e) = 0;
    }
    g_nupraptor_grupo++;
    g_nupraptor_grupo %= 4;
}

/* 0x8005F390: efecto e que gira alrededor de Nupraptor, el primer objeto de g_mapa.objetos (lo
 * llama Efecto_Dibuja, con g_nupraptor_fase de 4 o mas). Su velocidad elige uno de 16 dibujos de 21
 * x 21 (tablas tu y tv). estado dice que hace:
 * - CORRO_NUPRAPTOR_GIRA y CORRO_NUPRAPTOR_GIRA_AL_REVES: gira en un sentido u otro, mas deprisa a
 *   mitad de camino, con el radio creciendo hasta 45; despues de 180 pasos, al llegar a ciertas
 *   direcciones, pasa a CORRO_NUPRAPTOR_SALE.
 * - CORRO_NUPRAPTOR_SALE: sale recto (el radio crece 10 por paso desde el 60) y termina en el 90.
 *   Si toca a Kain (Nupraptor_CorroTocaAKain) lo golpea (Nupraptor_GolpeaConCorro, si empuje lo
 *   permite) y se apaga poco a poco (BRILLO = 0x30). Lo dibuja Nupraptor_DibujaCorro. */
void Nupraptor_MueveCorro(Efecto *e)
{
    int d = 0;
    unsigned char tu[16] = { 0xD4, 0xEA, 0xD4, 0xEA, 0xA8, 0xBE, 0xA8, 0xBE,
                             0xA8, 0xBE, 0xA8, 0xBE, 0xD4, 0xEA, 0xD4, 0xEA };
    unsigned char tv[16] = { 0x5C, 0x5C, 0x71, 0x71, 0x32, 0x32, 0x47, 0x47,
                             0x5C, 0x5C, 0x71, 0x71, 0x32, 0x32, 0x47, 0x47 };
    POLY_FT4 *p;
    Objeto *o;
    int a;
    int g;
    int r;
    int paso;

    p = &e->prim;
    o = g_mapa.objetos;
    if (ANGULO(e) > 360) {
        ANGULO(e) = 0;
    } else if (ANGULO(e) < 0) {
        ANGULO(e) = 360;
    }
    a = (ANGULO(e) << 12) / 360;
    g = ANGULO(e) + 11;
    if (g > 360) {
        g = 1;
    }
    if (g >= 338) {
        d = 15;
    } else if (g >= 316) {
        d = 14;
    } else if (g >= 293) {
        d = 13;
    } else if (g >= 271) {
        d = 12;
    } else if (g >= 248) {
        d = 11;
    } else if (g >= 226) {
        d = 10;
    } else if (g >= 203) {
        d = 9;
    } else if (g >= 181) {
        d = 8;
    } else if (g >= 158) {
        d = 7;
    } else if (g >= 136) {
        d = 6;
    } else if (g >= 113) {
        d = 5;
    } else if (g >= 91) {
        d = 4;
    } else if (g >= 68) {
        d = 3;
    } else if (g >= 46) {
        d = 2;
    } else if (g >= 23) {
        d = 1;
    }
    e->prim.u0 = tu[d];
    e->prim.v0 = tv[d];
    e->prim.u1 = tu[d] + 21;
    e->prim.v1 = tv[d];
    e->prim.u2 = tu[d];
    e->prim.v2 = tv[d] + 21;
    e->prim.u3 = tu[d] + 21;
    e->prim.v3 = tv[d] + 21;
    if (BRILLO(e) <= 0) {
        e->paso++;
    }
    if (e->estado != CORRO_NUPRAPTOR_SALE) {
        if (e->paso > 180 && d != CUENTA(e)
            && ((e->estado == CORRO_NUPRAPTOR_GIRA_AL_REVES) ? ((d + 2) & 3) : (d & 3)) == 0) {
            if (e->estado == CORRO_NUPRAPTOR_GIRA) {
                ANGULO(e) = d / 4 * 90;
            } else {
                ANGULO(e) = ((d + 1) >> 1) * 45;
            }
            e->paso = 0;
            e->estado = CORRO_NUPRAPTOR_SALE;
            a = (ANGULO(e) << 12) / 360;
        } else {
            if (e->paso < 10 || e->paso > 170) {
                paso = 1;
            } else if (e->paso < 30 || e->paso > 150) {
                paso = 2;
            } else if (e->paso < 45 || e->paso > 135) {
                paso = 3;
            } else if (e->paso < 60 || e->paso > 120) {
                paso = 5;
            } else {
                paso = 7;
            }
            if (e->estado == CORRO_NUPRAPTOR_GIRA) {
                ANGULO(e) += paso;
            } else if (e->estado == CORRO_NUPRAPTOR_GIRA_AL_REVES) {
                ANGULO(e) -= paso;
            }
            r = e->paso < 45 ? e->paso : 45;
            e->px = ((r * rsin(a) >> 12) << 16) + o->px;
            e->py = (((r * rcos(a) >> 12) - 32) << 16) + o->py;
        }
    }
    if (e->estado == CORRO_NUPRAPTOR_SALE) {
        if (e->paso > 90) {
            e->estado = EFECTO_LIBRE;
        }
        if (e->paso > 60) {
            r = (e->paso - 60) * 10 + 45;
        } else {
            r = 45;
        }
        e->px = ((r * rsin(a) >> 12) << 16) + o->px;
        e->py = (((r * rcos(a) >> 12) - 32) << 16) + o->py;
    }
    CUENTA(e) = d;
    if (Nupraptor_CorroTocaAKain((e->px >> 16), (e->py >> 16)) != 0 && BRILLO(e) == 0) {
        if (g_kain->empuje <= 0) {
            Nupraptor_GolpeaConCorro(d);
        }
        BRILLO(e) = 0x30;
    }
    Nupraptor_DibujaCorro(e, p);
}

/* 0x8005F934: efecto e que aparece y desaparece: coloca su POLY_FT4 p (22 x 21 escalado por
 * g_escala), marca su casilla con Luz_Ilumina y, con BRILLO negativo, sube hacia 0 aclarandose
 * (clut 0x34F0 y pagina g_pagina_jefe al cruzar la mitad); con BRILLO positivo baja hacia 0
 * oscureciendose (clut 0x3E70 y pagina g_pagina_jefe_suma en 0x20) y al llegar a 0 se libera
 * (EFECTO_LIBRE). Con 0 solo se dibuja. */
void Nupraptor_DibujaCorro(Efecto *e, POLY_FT4 *p)
{
    int n;
    int k;
    int c;

    Poligono_ColocaFT4(p, e->px, e->py, (g_escala * 22) >> 12, (g_escala * 21) >> 12, 0);
    Luz_Ilumina(3, 3, e->px >> 21, e->py >> 21, 30, 30, 30, ALUMBRA_CUADRO, 0);
    n = BRILLO(e);
    if (n < 0) {
        k = n + 49;
        if (k < 33) {
            c = k * 8 - 1;
        } else {
            c = 0xF8 - (n + 16) * 8;
        }
        if (k == 33) {
            p->clut = 0x34F0;
            p->tpage = g_pagina_jefe;
        }
        p->r0 = c;
        p->g0 = c;
        p->b0 = c;
        DrawPrim(p);
        BRILLO(e)++;
    } else if (n > 0) {
        if (n >= 33) {
            c = (49 - n) * 8 + 0x7F;
        } else {
            c = n * 8 - 1;
        }
        if (n == 0x20) {
            p->clut = 0x3E70;
            p->tpage = g_pagina_jefe_suma;
        }
        p->r0 = c;
        p->g0 = c;
        p->b0 = c;
        DrawPrim(p);
        if (--BRILLO(e) == 0) {
            e->estado = EFECTO_LIBRE;
        }
    } else {
        DrawPrim(p);
    }
}

/* 0x8005FAE4: si la casilla en (x, y) (pixeles) es la de Kain, suena Sonido_TocaHeridaKain y
 * devuelve 1; si no, 0. */
int Nupraptor_CorroTocaAKain(int x, int y)
{
    x >>= 5;
    y >>= 5;
    if (g_ocupacion[x][y] == NUMERO_KAIN) {
        Sonido_TocaHeridaKain();
        return 1;
    }
    return 0;
}

/* 0x8005FB3C: golpe de 20 a Kain como DeJoule_GolpeaConCorro, pero solo lo pone en KAIN_EMPUJADO
 * (empuje = 30, dir_empuje = direccion opuesta a d / 2) si su estado es menor que 8, o sea, si no
 * se muere ni cambia de forma; al final llama a Sonido_TocaHeridaKain. */
void Nupraptor_GolpeaConCorro(int d)
{
    long opuesta[8] = { 4, 3, 2, 1, 0, 7, 6, 5 };

    g_kain->vida -= 20;
    Kain_CompruebaVida();
    g_kain->golpe = 0;
    if (g_kain->estado < 8) {
        g_kain->paso = 0;
        g_kain->accion = ACCION_EMPUJADO;
        g_kain->estado = KAIN_EMPUJADO;
        g_kain->empuje = 30;
        g_kain->dir_empuje = opuesta[d / 2];
    }
    Sonido_TocaHeridaKain();
}

/* 0x8005FC50: dibuja con p el objeto o mientras desaparece y vuelve a aparecer en
 * otra casilla: su paso desvanece va de 0 a 0x5F y vuelve a 0. Cada tramo tiene su
 * gris v (Poligono_DibujaGrisGT4); en los pasos 0x11 a 0x50 suma sus colores al fondo
 * (pagina g_paginas_4bits[1] y paleta + 0x10). En el paso 0x30, con el gris a 0, no se ve
 * y es cuando cambia de casilla: a la (18, 31), la (18, 17) o la (18, 25), segun
 * g_nupraptor_fase, que aumenta. Las dos primeras veces enciende los bits 0x1C y 0x1A
 * de g_senales (Senal_Cambia) y la cuarta fija el angulo de destino g_nupraptor_turno;
 * hasta la tercera llama ademas a Nupraptor_DaVueltaFilas y despues, a Nupraptor_LanzaCorro. */
void Nupraptor_DibujaSalto(Objeto *o, POLY_GT4 *p)
{
    unsigned char v;
    unsigned char c;
    int y;
    int x;

    c = o->desvanece;
    if (c <= 0x10) {
        v = o->desvanece * 8 + 0x7F;
    } else if (c <= 0x30) {
        v = 0xF8 - (o->desvanece + 0xEF) * 8;
        p->tpage = g_paginas_4bits[1];
        p->clut = getClut(0x100, o->plantilla + 0xF0);
        if (o->desvanece == 0x30) {
            switch (g_nupraptor_fase) {
            case 0:
                x = 18;
                y = 31;
                o->dir_anim = DIR_ARRIBA;
                o->dir = DIR_ARRIBA;
                break;
            case 1:
                x = 18;
                y = 17;
                o->dir_anim = DIR_ABAJO;
                o->dir = DIR_ABAJO;
                break;
            case 2:
                x = 18;
                y = 31;
                o->dir_anim = DIR_ARRIBA;
                o->dir = DIR_ARRIBA;
                break;
            default:
                x = 18;
                y = 25;
                o->dir_anim = DIR_ABAJO;
                o->dir = DIR_ABAJO;
                break;
            }
            g_nupraptor_fase++;
            if (g_nupraptor_fase == 1) {
                Senal_Cambia(0x1C, SENAL_ENCIENDE);
            } else if (g_nupraptor_fase == 2) {
                Senal_Cambia(0x1A, SENAL_ENCIENDE);
            } else if (g_nupraptor_fase == 4) {
                g_nupraptor_turno = g_vueltas + 360;
                g_nupraptor_turno %= 3600;
            }
            if (g_nupraptor_fase < 4) {
                Nupraptor_DaVueltaFilas();
            } else {
                Nupraptor_LanzaCorro();
            }
            g_mapa.tipos[o->px >> 21][o->py >> 21] = CASILLA_LIBRE;
            g_ocupacion[o->px >> 21][o->py >> 21] = 0;
            o->px = (x * 32 + 16) << 16;
            o->py = (y * 32 + 16) << 16;
            g_ocupacion[o->px >> 21][o->py >> 21] = o->numero;
            o->x = o->px >> 21;
            o->y = o->py >> 21;
        }
    } else if (c <= 0x50) {
        v = (o->desvanece + 0xC0) * 8 + 0x7F;
        p->tpage = g_paginas_4bits[1];
        p->clut = getClut(0x100, o->plantilla + 0xF0);
    } else {
        v = 0xF8 - (o->desvanece + 0xAF) * 8;
    }
    o->desvanece++;
    if (o->desvanece == 0x60) {
        o->desvanece = 0;
    }
    Poligono_DibujaGrisGT4(p, v);
    p->tpage = g_paginas_4bits[0];
    p->clut = (o->plantilla + 0xF0) << 6;
}

/* 0x8005FFAC: pone a g_kain en KAIN_EMPUJADO (ACCION_EMPUJADO), con la cuenta empuje en 25 y la
 * direccion dir_empuje contraria a la suya, y llama a Sonido_TocaHeridaKain. */
inline void Nupraptor_EmpujaAKain(void)
{
    g_kain->paso = 0;
    g_kain->golpe = 0;
    g_kain->accion = ACCION_EMPUJADO;
    g_kain->estado = KAIN_EMPUJADO;
    g_kain->empuje = 0x19;
    g_kain->dir_empuje = (g_kain->dir + 4) & 7;
    Sonido_TocaHeridaKain();
}

/* 0x8006001C: el objeto o recibe n de vida mientras g_nupraptor_fase < 5; si no, apaga los efectos, se
 * queda sin vida y marca g_nupraptor_muerto. Segun g_nupraptor_fase llama a Senal_Cambia (0x1A/0x1B o
 * 0x1B/0x1D). Desde la fase 4, si o sigue vivo marca g_mapa.objetos[0].desvanece y, si Kain no
 * tiene empuje, lo empuja (Nupraptor_EmpujaAKain). Antes de la fase 4, la primera vez (fase 3: apagando
 * los efectos) marca desvanece. */
void Nupraptor_RecibeGolpe(Objeto *o, int n)
{
    if (g_nupraptor_fase < 5) {
        o->vida += n;
    } else {
        Nupraptor_ApagaEfectos();
        o->vida = -1;
        g_nupraptor_muerto = 1;
    }
    if (g_nupraptor_fase == 4) {
        Senal_Cambia(0x1A, SENAL_APAGA);
        Senal_Cambia(0x1B, SENAL_ENCIENDE);
    } else if (g_nupraptor_fase == 5) {
        Senal_Cambia(0x1B, SENAL_APAGA);
        Senal_Cambia(0x1D, SENAL_ENCIENDE);
    }
    if (g_nupraptor_fase >= 4) {
        if (o->vida > 0) {
            g_mapa.objetos[0].desvanece = 1;
        }
        if (g_kain->empuje <= 0) {
            Nupraptor_EmpujaAKain();
        }
    }
    if (g_mapa.objetos[0].desvanece == 0 && g_nupraptor_fase < 4) {
        if (g_nupraptor_fase == 3) {
            Nupraptor_ApagaEfectos();
        }
        g_mapa.objetos[0].desvanece = 1;
    }
}
