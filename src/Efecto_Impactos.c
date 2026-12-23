/* 0x800481F8-0x80048FF0: los proyectiles: avanzar, elegir a quien seguir y golpear. */
#include "funciones.h"

/* 0x800481F8: choque de un efecto e con el objeto o. Devuelve 0 si o tiene BANDERA_INVULNERABLE. Si
 * es CLASE_JEFE, libera el efecto (EFECTO_LIBRE) y, si o es DeJoule, llama a DeJoule_RecibeGolpe(o,
 * 0). Si no, y o no tiene BANDERA_TRAMPA, llama a Efecto_GolpeaObjeto, descuenta
 * g_kain->proyectiles y devuelve 1. */
inline int Efecto_ChocaConObjeto(Objeto *o, Efecto *e)
{
    if (o->banderas & BANDERA_INVULNERABLE) {
        return 0;
    }
    if (o->clase == CLASE_JEFE) {
        e->estado = EFECTO_LIBRE;
        if (o->tipo == PERSONAJE_DEJOULE) {
            DeJoule_RecibeGolpe(o, 0);
        }
        return 0;
    }
    if (o->banderas & BANDERA_TRAMPA) {
        return 0;
    }
    Efecto_GolpeaObjeto(o, e);
    g_kain->proyectiles--;
    return 1;
}

/* 0x80048288: el hechizo e (tipo) alcanza al objeto o: segun el tipo llama a su funcion
 * (Hechizo_AturdeObjeto, Hechizo_PoseeDoble, Hechizo_RemataObjeto, Hechizo_ParalizaObjeto,
 * Hechizo_PoseeObjeto) o le quita la vida del hechizo (g_hechizo_datos[tipo].dano). Si el objeto no
 * le afecta, libera e (EFECTO_LIBRE). Con FORMA_POSEIDO, PROYECTIL_ENERBOLT quita e->fuerza. */
void Hechizo_AlcanzaObjeto(Objeto *o, Efecto *e)
{
    switch (e->tipo) {
    case PROYECTIL_SLOWCHAR:
        Hechizo_ParalizaObjeto(o);
        return;
    case PROYECTIL_SPDEATH:
        o->vida -= g_hechizo_datos[e->tipo].dano;
        if (o->vida <= 0 && !(o->banderas & BANDERA_FANTASMA)) {
            Hechizo_RemataObjeto(o, e);
        }
        return;
    case PROYECTIL_SPWRACK:
        if (o->ataque == ATAQUE_CREA || o->clase == CLASE_TORCH || o->clase == CLASE_SNOR) {
            o->vida -= g_hechizo_datos[e->tipo].dano;
            return;
        }
        Hechizo_PoseeDoble(o);
        return;
    case PROYECTIL_CONTROL:
        if (o->ataque == ATAQUE_CREA || o->clase == CLASE_TORCH || o->clase == CLASE_SNOR) {
            o->vida -= g_hechizo_datos[e->tipo].dano;
            return;
        }
        if (o->banderas & BANDERA_FANTASMA) {
            return;
        }
        if (o->clase == CLASE_GENTE || o->clase == CLASE_GENTE_CIEGA) {
            if (g_kain->forma < FORMA_LOBO && g_kain->estado < KAIN_MUERTO) {
                Hechizo_PoseeObjeto(o);
            }
            return;
        }
        e->estado = EFECTO_LIBRE;
        return;
    case PROYECTIL_STUN:
        if (o->clase == CLASE_GENTE && o->aturdido != 0) {
            Hechizo_AturdeObjeto(o);
            return;
        }
        e->estado = EFECTO_LIBRE;
        return;
    case PROYECTIL_BLDGOUT:
        o->vida -= g_hechizo_datos[e->tipo].dano;
        if (o->sangre != SANGRE_NINGUNA) {
            Objeto_RecibeAtaque(o, CUERPO_BEBIDO, 100, 5);
        }
        return;
    case PROYECTIL_ENERBOLT:
    default:
        if (g_kain->forma == FORMA_POSEIDO) {
            o->vida -= e->fuerza;
            return;
        }
        o->vida -= g_hechizo_datos[e->tipo].dano;
        return;
    }
}

/* 0x800484D0: el efecto e golpea al objeto o (Hechizo_AlcanzaObjeto). Si o se queda sin vida (vida
 * <= 0): segun el tipo del efecto (e->tipo) llama a Objeto_RecibeAtaque con distintos valores o lo
 * mata (Sonido_TocaMuerteObjeto, OBJETO_CAE); libera e (EFECTO_LIBRE) salvo con PROYECTIL_MANCHA, y
 * con PEGA_ENERGIA llama a Sonido_TocaFlayEfecto(e) y si no a Sonido_TocaMuerteObjeto(o). Siempre
 * marca paso y con_destino, repone el insiste_cuenta desde insiste si llego a 0 y mira hacia la
 * posicion de Kain. */
void Efecto_GolpeaObjeto(Objeto *o, Efecto *e)
{
    Hechizo_AlcanzaObjeto(o, e);
    if (o->vida <= 0) {
        o->paso = 0;
        o->espera_cuenta = 0;
        if ((o->banderas & BANDERA_FANTASMA) || o->tipo == PERSONAJE_SOMBRA) {
            if (e->tipo == PROYECTIL_BLDGOUT && o->sangre != SANGRE_NINGUNA) {
                Objeto_RecibeAtaque(o, CUERPO_BEBIDO, 100, 5);
            } else {
                Sonido_TocaMuerteObjeto(o);
                o->estado = OBJETO_CAE;
                o->anim = ANIM_CAE;
                o->dir_anim = DIR_ABAJO;
                o->dir = DIR_ABAJO;
            }
        } else {
            switch (e->tipo) {
            case PROYECTIL_PUTRESCE:
                Objeto_RecibeAtaque(o, CUERPO_SE_DESHACE, 200, 0);
                if (o->efecto != CUERPO_ENTERO) {
                    Efecto_PreparaMancha(o, e);
                }
                break;
            case PROYECTIL_FLAY:
                if (o->banderas & BANDERA_DESPELLEJA) {
                    Objeto_RecibeAtaque(o, CUERPO_SE_DESPELLEJA, 150, 0);
                } else {
                    Objeto_RecibeAtaque(o, CUERPO_REVIENTA, 150, 0);
                }
                break;
            case PROYECTIL_ENERBOLT:
                Objeto_RecibeAtaque(o, CUERPO_TROZOS, 100, 0);
                break;
            case PROYECTIL_IMPLODE:
                Objeto_RecibeAtaque(o, CUERPO_IMPLOTA, 70, 0);
                break;
            default:
                Sonido_TocaMuerteObjeto(o);
                o->estado = OBJETO_CAE;
                o->anim = ANIM_CAE;
                o->dir_anim = DIR_ABAJO;
                o->dir = DIR_ABAJO;
                break;
            }
        }
        if (e->tipo != PROYECTIL_MANCHA) {
            e->estado = EFECTO_LIBRE;
        }
        if (o->banderas & BANDERA_DESPELLEJA) {
            Sonido_TocaFlayEfecto(e);
        } else {
            Sonido_TocaMuerteObjeto(o);
        }
    }
    o->paso = 1;
    o->con_destino = 1;
    if (o->insiste_cuenta == 0) {
        o->insiste_cuenta = o->insiste;
    }
    o->velocidad = o->velocidad_caza;
    o->destino_x = g_kain->px >> 16;
    o->destino_y = g_kain->py >> 16;
}

/* 0x800486D8: el proyectil e busca un objetivo (objetivo: numero + 1 en g_mapa.objetos, o
 * NUMERO_KAIN) y se dirige a el.
 * - Lo suelta si ese objeto esta en OBJETO_ATURDIDO o mas.
 * - Si no lo lanzo Kain (lanzador) y g_hate es 0, su objetivo es Kain. Si no, y no tiene ninguno,
 *   elige el objeto mas cercano de g_ocupacion en un cuadrado de busca casillas de lado: con estado
 *   menor que OBJETO_CAE, sin BANDERA_TRAMPA y que no sea quien lo lanzo.
 * - Suma o resta acel_x a su paso en x (vel_x) y acel_y al paso en y (vel_y)
 *   para ir hacia el, sin pasar de velocidad. */
void Efecto_BuscaObjetivo(Efecto *e)
{
    int n;
    int x0;
    int y0;
    int i;
    int j;
    int d;
    int cerca;
    unsigned char c;
    Objeto *o;

    if (e->objetivo != 0 && e->objetivo != NUMERO_KAIN) {
        o = &g_mapa.objetos[e->objetivo - 1];
        if (o->estado >= OBJETO_ATURDIDO) {
            e->objetivo = 0;
        }
    }
    if (e->lanzador != NUMERO_KAIN && g_hate == 0) {
        e->objetivo = NUMERO_KAIN;
    } else if (e->objetivo == 0) {
        cerca = 200000;
        n = e->busca;
        x0 = (e->px >> 21) - (n + 1) / 2;
        y0 = (e->py >> 21) - (n + 1) / 2;
        for (i = x0; i < n + x0; i++) {
            for (j = y0; j < n + y0; j++) {
                if (i >= 0 && i < 80 && j >= 0 && j < 80) {
                    c = g_ocupacion[i][j];
                    if (c != 0 && c != NUMERO_KAIN) {
                        o = &g_mapa.objetos[c - 1];
                        d = abs(o->x - (e->px >> 21)) + abs(o->y - (e->py >> 21));
                        if (o->estado < OBJETO_CAE && !(o->banderas & BANDERA_TRAMPA) && d < cerca
                            && e->lanzador != c) {
                            e->objetivo = c;
                            cerca = d;
                        }
                    }
                }
            }
        }
    }
    if (e->objetivo == 0) {
        return;
    }
    if (e->objetivo != NUMERO_KAIN) {
        o = &g_mapa.objetos[e->objetivo - 1];
        if ((o->px >> 16) > (e->px >> 16)) {
            if (abs(e->vel_x + e->acel_x) <= e->velocidad) {
                e->vel_x += e->acel_x;
            }
        } else if ((o->px >> 16) < (e->px >> 16)) {
            if (abs(e->vel_x - e->acel_x) <= e->velocidad) {
                e->vel_x -= e->acel_x;
            }
        }
        if ((o->py >> 16) > (e->py >> 16)) {
            if (abs(e->vel_y + e->acel_y) <= e->velocidad) {
                e->vel_y += e->acel_y;
            }
        } else if ((o->py >> 16) < (e->py >> 16)) {
            if (abs(e->vel_y - e->acel_y) <= e->velocidad) {
                e->vel_y -= e->acel_y;
            }
        }
    } else {
        if ((g_kain->px >> 16) > (e->px >> 16)) {
            if (abs(e->vel_x + e->acel_x) <= e->velocidad) {
                e->vel_x += e->acel_x;
            }
        } else if ((g_kain->px >> 16) < (e->px >> 16)) {
            if (abs(e->vel_x - e->acel_x) <= e->velocidad) {
                e->vel_x -= e->acel_x;
            }
        }
        if ((g_kain->py >> 16) > (e->py >> 16)) {
            if (abs(e->vel_y + e->acel_y) <= e->velocidad) {
                e->vel_y += e->acel_y;
            }
        } else if ((g_kain->py >> 16) < (e->py >> 16)) {
            if (abs(e->vel_y - e->acel_y) <= e->velocidad) {
                e->vel_y -= e->acel_y;
            }
        }
    }
}

/* 0x80048B10: choque del efecto e con los objetos de las 7 x 7 casillas alrededor de (x, y) en el
 * mapa g_ocupacion (valor = numero + 1 del objeto en g_mapa.objetos; 0 y NUMERO_KAIN no cuentan),
 * como Efecto_ChocaConObjeto: solo objetos con estado menor que OBJETO_CAE y sin
 * BANDERA_INVULNERABLE. */
void Efecto_GolpeaZona(int x, int y, Efecto *e)
{
    int i;
    int j;
    int cx;
    int cy;
    int v;
    Objeto *o;

    for (j = 0; j < 7; j++) {
        cx = x + j - 3;
        for (i = 0; i < 7; i++) {
            cy = y + i - 3;
            if (cx >= 0 && cx < 80 && cy >= 0 && cy < 80) {
                v = g_ocupacion[cx][cy];
                if (v != 0 && v != NUMERO_KAIN) {
                    o = &g_mapa.objetos[v - 1];
                    if (o->estado < OBJETO_CAE && !(o->banderas & BANDERA_INVULNERABLE)) {
                        if (o->clase == CLASE_JEFE) {
                            e->estado = EFECTO_LIBRE;
                            if (o->tipo == PERSONAJE_DEJOULE) {
                                DeJoule_RecibeGolpe(o, 0);
                            }
                        } else if (!(o->banderas & BANDERA_TRAMPA)) {
                            Efecto_GolpeaObjeto(o, e);
                            g_kain->proyectiles--;
                        }
                    }
                }
            }
        }
    }
}

/* 0x80048C98: avanza un paso el efecto e (vel_x y vel_y en 1/256 de pixel) y lo deja brillar con
 * Luz_Ilumina si dana a la niebla o quita energia. Si es de Kain (NUMERO_KAIN) y choca
 * (Efecto_ChocaAlrededor) o se le acaba la cuenta
 * duracion: con PROYECTIL_IMPLODE alcanza a los objetos de las 7 x 7 casillas de alrededor (como
 * Efecto_GolpeaZona, con Efecto_ChocaConObjeto copiada dentro) y, salvo con PROYECTIL_MANCHA, se
 * libera (EFECTO_LIBRE), destella y llama a Efecto_PreparaChispas y Sonido_TocaExplosion. Si no es
 * de Kain, lo mismo con Efecto_ChocaEnPunto, y solo destella con esas mismas banderas. Solo usa el
 * primer byte de su tabla local t. */
void Efecto_Avanza(Efecto *e)
{
    unsigned char t[9] = { 0, 1, 2, 3, 4, 3, 2, 1, 0 };
    int x;
    int y;
    int dx;
    int dy;
    int i;
    int j;
    int cx;
    int cy;
    int a;
    int b;
    int v;
    Objeto *o;

    x = e->px;
    y = e->py;
    dx = e->vel_x << 8;
    x += dx;
    x >>= 16;
    dy = e->vel_y << 8;
    y += dy;
    y >>= 16;
    e->dir_anim = t[0];
    if ((e->banderas & PEGA_NIEBLA) || (e->banderas & PEGA_ENERGIA)) {
        Luz_Ilumina(2, 2, x >> 5, y >> 5, 0x1A, 0x10, 0x1A, ALUMBRA_CUADRO, 0);
    }
    e->duracion--;
    if (e->lanzador == NUMERO_KAIN && (Efecto_ChocaAlrededor(x, y, e) != 0 || e->duracion == 0)) {
        if (e->tipo == PROYECTIL_IMPLODE) {
            cx = x >> 5;
            cy = y >> 5;
            for (i = 0; i < 7; i++) {
                for (j = 0; j < 7; j++) {
                    a = cx + i - 3;
                    b = cy + j - 3;
                    if (a >= 0 && a < 80 && b >= 0 && b < 80) {
                        v = g_ocupacion[a][b];
                        if (v != 0 && v != NUMERO_KAIN) {
                            o = &g_mapa.objetos[v - 1];
                            if (o->estado < OBJETO_CAE) {
                                Efecto_ChocaConObjeto(o, e);
                            }
                        }
                    }
                }
            }
        }
        if (e->tipo != PROYECTIL_MANCHA) {
            e->estado = EFECTO_LIBRE;
            e->paso = 0;
            Luz_Ilumina(3, 3, x >> 5, y >> 5, 0x1F, 0x1F, 0x1F, ALUMBRA_CUADRO, 0);
            Efecto_PreparaChispas(e);
            Sonido_TocaExplosion(e);
        }
    } else if (Efecto_ChocaEnPunto(x, y, e) != 0 || e->duracion == 0) {
        e->estado = EFECTO_LIBRE;
        e->paso = 0;
        if ((e->banderas & PEGA_NIEBLA) || (e->banderas & PEGA_ENERGIA)) {
            Luz_Ilumina(3, 3, x >> 5, y >> 5, 0x1F, 0x1F, 0x1F, ALUMBRA_CUADRO, 0);
            Efecto_PreparaChispas(e);
            Sonido_TocaExplosion(e);
        }
    } else {
        e->px += dx;
        e->py += dy;
    }
}
