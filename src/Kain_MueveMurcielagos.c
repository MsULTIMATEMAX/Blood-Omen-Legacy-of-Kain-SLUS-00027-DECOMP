#include "funciones.h"

/* 0x800497BC: un paso de los 6 murcielagos de g_murcielagos
 * (Kain_PreparaMurcielagos), que vuelan alrededor de Kain. Cada uno avanza
 * velocidad en su direccion dir y se dibuja con el cuadro de g_forma_sprite.
 * - Al irse (g_murcielagos_vuelven = 0) cambian un poco de direccion al azar;
 *   cuando los 6 estan fuera de la vista, cambia de sitio. Con g_vuelo_pilares,
 *   o si Plano_Muestra(2, 0) no da 0, funde la pantalla con el TILE g_velo (64
 *   pasos), reproduce el video g_destino (Video_PoneVuelo) y carga el mapa, la
 *   seccion y la casilla de las tablas locales; con g_vuelo_mapa5, el mapa 5,
 *   seccion 24, casilla (25, 48); con g_elige_baliza, el mapa 1 con lo que
 *   digan g_balizas_seccion, g_balizas_x y g_balizas_y para g_baliza; si
 *   Plano_Muestra da 0, vuelve a cargar el mismo sitio. Luego
 *   g_murcielagos_vuelven = 1.
 * - Al volver, cada uno va hacia su sitio de g_murcielagos_sitio; con los 6 juntos, Kain pasa a
 *   KAIN_DE_MURCIELAGO y toma los cuadros de g_forma_sprite.
 * El argumento (lo pasa Kain_Dibuja) no se usa. */
void Kain_MueveMurcielagos(POLY_GT4 *p)
{
    long giro[8] = { 0, 1, 2, 3, 4, 3, 2, 1 };
    long rumbo[3][3] = { { 7, 6, 5 }, { 0, 0, 4 }, { 1, 2, 3 } };
    unsigned char mapa[8] = { 0x01, 0x14, 0x17, 0x01, 0x23, 0x01, 0x01, 0x3F };
    unsigned char seccion[8] = { 0x1F, 0x34, 0x2A, 0x04, 0x01, 0x42, 0x2C, 0x00 };
    unsigned char casx[8] = { 0x44, 0x21, 0x20, 0x42, 0x18, 0x30, 0x39, 0x24 };
    unsigned char casy[8] = { 0x07, 0x28, 0x4A, 0x49, 0x0B, 0x3C, 0x40, 0x2B };
    Murcielago *e;
    int i, j;
    int n;
    int lejos;
    int juntos;
    int fuera;
    int dx, dy;
    int sx, sy;
    FichaCuadro *f;
    POLY_GT4 *q;

    lejos = 0xF0000 / g_escala;
    g_ocupacion[g_kain->x][g_kain->y] = 0;
    juntos = 0;
    fuera = 0;
    e = g_murcielagos;
    n = 20;
    if (g_murcielagos_vuelven != 0) {
        n = 2;
    }
    for (i = 0; i < 6; e++, i++) {
        if (g_murcielagos_vuelven != 0 || rand() % n != 0) {
            e->x += e->velocidad * g_paso_x[e->dir];
            e->y += e->velocidad * g_paso_y[e->dir];
        } else if (g_murcielagos_vuelven == 0) {
            e->dir = e->rumbo + (rand() % 3 - 1);
            e->dir %= 8;
        }
        dx = e->x - g_murcielagos_sitio[i][0];
        dy = e->y - g_murcielagos_sitio[i][1];
        if (g_murcielagos_vuelven != 0) {
            sx = dx <= 0 ? (dx == 0 ? 1 : 2) : 0;
            sy = dy <= 0 ? (dy == 0 ? 1 : 2) : 0;
            if (abs(dx) < 1 && abs(dy) < 1) {
                juntos++;
                e->velocidad = 0;
                e->dir = DIR_ARRIBA;
            } else {
                e->dir = rumbo[sx][sy];
            }
        } else if (abs(dx) > lejos || abs(dy) > lejos) {
            fuera++;
        }
        e->aleteo++;
        e->aleteo %= 8;
        e->cuadro = g_murcielagos_aleteo[e->aleteo] + giro[e->dir] * 8;
        q = &g_kain->prim;
        f = &g_forma_sprite->fichas[e->cuadro];
        Poligono_ColocaCuadroGT4(q, (e->x << 16) + g_kain->px, (e->y << 16) + g_kain->py, f);
        if (e->dir >= DIR_ABAJO_IZQUIERDA) {
            Poligono_VolteaGT4(q, f->x, f->ancho);
        }
        if (e->tam != 100) {
            Poligono_AgrandaGT4(q, e->tam);
        }
        Sprite_SubeCuadro(g_forma_sprite->pixeles, f, 0, g_kain_bits == 8);
        DrawPrim(q);
    }
    if (juntos == 6) {
        g_volando = 0;
        g_kain->estado = KAIN_DE_MURCIELAGO;
        g_kain->fichas = g_forma_sprite->fichas;
        g_kain->pixeles = g_forma_sprite->pixeles;
    } else if (fuera == 6 && g_murcielagos_vuelven == 0) {
        g_voces_primera = g_voces_ultima;
        g_mando_bloqueado = 1;
        if (g_vuelo_pilares != 0 || g_vuelo_mapa5 != 0) {
            g_destino = DESTINO_PILARES;
            Marcador_DibujaFranja();
            PutDrawEnv(&g_bufer->draw);
            PutDispEnv(&g_bufer->disp);
            for (j = 0; j < 64; j++) {
                g_velo.r0 = g_velo.g0 = g_velo.b0 = j;
                DrawPrim(&g_velo_modo);
                DrawPrim(&g_velo);
                Pantalla_CambiaBufer();
                Pantalla_CopiaVisible();
            }
            Video_PoneVuelo(g_destino);
            if (g_vuelo_pilares != 0) {
                g_carga_en_viaje = 1;
                Mapa_CargaSeccion(mapa[g_destino], seccion[g_destino], CARGA_TODO, CANCION_APUNTA);
                g_carga_en_viaje = 0;
                Kain_PoneEnCasilla(casx[g_destino], casy[g_destino]);
                g_vuelo_pilares = 0;
            } else {
                g_carga_en_viaje = 1;
                Mapa_CargaSeccion(5, 24, CARGA_TODO, CANCION_APUNTA);
                g_carga_en_viaje = 0;
                Kain_PoneEnCasilla(25, 48);
                g_vuelo_mapa5 = 0;
            }
        } else if (Plano_Muestra(PLANO_VIAJE, 0) != 0) {
            if (g_elige_baliza != 0) {
                Mapa_CargaSeccion(1, g_balizas_seccion[g_baliza], CARGA_TODO, CANCION_APUNTA);
                Kain_PoneEnCasilla(g_balizas_x[g_baliza], g_balizas_y[g_baliza]);
            } else {
                PutDrawEnv(&g_bufer->draw);
                PutDispEnv(&g_bufer->disp);
                for (j = 0; j < 64; j++) {
                    g_velo.r0 = g_velo.g0 = g_velo.b0 = j;
                    DrawPrim(&g_velo_modo);
                    DrawPrim(&g_velo);
                    Pantalla_CambiaBufer();
                    Pantalla_CopiaVisible();
                }
                Video_PoneVuelo(g_destino);
                Mapa_CargaSeccion(mapa[g_destino], seccion[g_destino], CARGA_TODO, CANCION_APUNTA);
                Kain_PoneEnCasilla(casx[g_destino], casy[g_destino]);
            }
        } else {
            g_carga_animada = 0;
            g_carga_en_viaje = 1;
            Mapa_CargaSeccion(g_num_mapa, g_seccion, CARGA_TODO, CANCION_APUNTA);
            g_carga_en_viaje = 0;
            Kain_PoneEnCasilla(g_kain->x, g_kain->y);
        }
        Pantalla_PreparaFondos();
        Pantalla_DibujaFondos();
        Marcador_CargaImagenes(MARCADOR_TODO);
        PutDrawEnv(&g_bufer->mapa.draw2);
        g_murcielagos_vuelven = 1;
        Sprite_CargaForma(FORMA_MURCIELAGO);
        Sonido_TocaEn(SONIDO_BATS, 0x400, g_kain->x, g_kain->y);
    }
}
