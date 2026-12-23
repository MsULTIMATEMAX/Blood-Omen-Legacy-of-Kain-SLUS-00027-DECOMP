/* 0x8004F5BC-0x8004FDF4: los videos (docs/VIDEO.md). */
#include "funciones.h"

unsigned long *g_video_datos0 = (unsigned long *)g_bufer_pixeles; /* memoria para los datos de un cuadro del video */
unsigned long *g_video_datos1 = (unsigned long *)&g_bufer_pixeles[0x28000]; /* memoria para los datos del cuadro
                                                                             * siguiente del video */
unsigned short *g_video_imagen = (unsigned short *)&g_bufer_pixeles[0x50000]; /* memoria para una tira de imagen
                                                                               * descomprimida */
unsigned long *g_video_anillo = (unsigned long *)g_bufer_trabajo; /* memoria en anillo de la lectura del video, 32
                                                                   * sectores */
long g_video_fin; /* 1 al llegar al ultimo cuadro del video */
long g_video_ancho = 0; /* ancho del video, en pixeles de 16 bits */
long g_video_alto = 0; /* alto del video, en pixeles */
long g_video_cuadros; /* cuadros del video que se va a reproducir */
long g_video_primera_tira; /* 1 hasta la primera tira de cada cuadro (Video_AvisoTira) */
/* Juntos hacen de CdlLOC en Video_PreparaLectura, pero son tres variables: ASPSX 2.34 no lee con
 * $gp los campos de una estructura sin valor inicial. */
unsigned char g_video_minuto; /* sitio del video en el disco, minuto */
unsigned char g_video_segundo; /* sitio del video en el disco, segundo */
unsigned char g_video_sector; /* sitio del video en el disco, sector */

/* En el original eran tres pares de tablas, y no una: los textos salen en ese orden (docs/VIDEO.md) */
long g_videos_cuadros[18] = {
    2284, /* VIDEO_ACT1 */
    1134, /* VIDEO_ACT2 */
    1352, /* VIDEO_ACT4 */
    1640, /* VIDEO_ACT7 */
    3305, /* VIDEO_ACT8 */
    873,  /* VIDEO_ACT10 */
    1517, /* VIDEO_ACT11 */
    636,  /* VIDEO_ACT12 */
    567,  /* VIDEO_ACT13 */
    683,  /* VIDEO_ACT14 */
    454,  /* VIDEO_ACT14B */
    1381, /* VIDEO_ACT15 */
    766,  /* VIDEO_ACT15B */
    344,  /* VIDEO_ACT16 */
    290,  /* VIDEO_ACT17 */
    347,  /* VIDEO_ACT18 */
    300,  /* VIDEO_TIMEA */
    300   /* VIDEO_TIMEB */
};

long g_videos_vuelo_cuadros[8] = {
    470, /* VIDEO_NUPFIN */
    402, /* VIDEO_MALFIN */
    596, /* VIDEO_ORACFIN */
    471, /* VIDEO_EDENFIN */
    542, /* VIDEO_AVERFIN */
    573, /* VIDEO_WILLFIN */
    510, /* VIDEO_VORFIN */
    548  /* VIDEO_PILLFIN */
};

char *g_videos_nombre[18] = {
    "\\KAIN\\ACT1.STR;1",
    "\\KAIN\\ACT2.STR;1",
    "\\KAIN\\ACT4.STR;1",
    "\\KAIN\\ACT7.STR;1",
    "\\KAIN\\ACT8.STR;1",
    "\\KAIN\\ACT10.STR;1",
    "\\KAIN\\ACT11.STR;1",
    "\\KAIN\\ACT12.STR;1",
    "\\KAIN\\ACT13.STR;1",
    "\\KAIN\\ACT14.STR;1",
    "\\KAIN\\ACT14B.STR;1",
    "\\KAIN\\ACT15.STR;1",
    "\\KAIN\\ACT15B.STR;1",
    "\\KAIN\\ACT16.STR;1",
    "\\KAIN\\ACT17.STR;1",
    "\\KAIN\\ACT18.STR;1",
    "\\KAIN\\TIMEA.STR;1",
    "\\KAIN\\TIMEB.STR;1"
};

char *g_videos_vuelo_nombre[8] = {
    "\\KAIN\\NUPFIN.STR;1",
    "\\KAIN\\MALFIN.STR;1",
    "\\KAIN\\ORACFIN.STR;1",
    "\\KAIN\\EDENFIN.STR;1",
    "\\KAIN\\AVERFIN.STR;1",
    "\\KAIN\\WILLFIN.STR;1",
    "\\KAIN\\VORFIN.STR;1",
    "\\KAIN\\PILLFIN.STR;1"
};

char *g_videos_extra_nombre[4] = {
    "\\KAIN\\PAN46.STR;1",
    "\\KAIN\\ACTIVIS.STR;1",
    "\\KAIN\\LOGO.STR;1",
    "\\KAIN\\SKLOGO.STR;1"
};

long g_videos_extra_cuadros[4] = {
    660, /* VIDEO_PAN46 */
    170, /* VIDEO_ACTIVIS */
    168, /* VIDEO_LOGO */
    226  /* VIDEO_SKLOGO */
};

/* 0x8004F5BC: reproduce el video extra n (EXTRA_). */
void Video_PoneExtra(int n)
{
    g_video_cuadros = g_videos_extra_cuadros[n];
    Video_Reproduce(g_videos_extra_nombre[n]);
}

/* 0x8004F5FC: reproduce el video n (VIDEO_), menos los extra. */
void Video_Pone(int n)
{
    g_video_cuadros = g_videos_cuadros[n];
    Video_Reproduce(g_videos_nombre[n]);
}

/* 0x8004F63C: reproduce el video de la llegada al sitio n (DESTINO_). */
void Video_PoneVuelo(int n)
{
    g_video_cuadros = g_videos_vuelo_cuadros[n];
    Video_Reproduce(g_videos_vuelo_nombre[n]);
}

/* Palabras que ocupa una tira r descomprimida: el MDEC trabaja en bloques de
 * 16 x 16 pixeles y a 24 bits 16 pixeles son 24 unidades de la VRAM. */
#define MULTIPLO(v, n) ((((v) - 1) / (n) + 1) * (n))
#define TIRA(r) (MULTIPLO((r).w, 24) * MULTIPLO((r).h, 16) >> 1)

/* 0x8004F67C: reproduce el video nombre. Prepara el audio del CD, busca el
 * archivo, prepara el estado (Video_PreparaZonas: dos zonas de 480 x 240 en (0, 0x100)
 * y (0x1E0, 0x100)) y empieza a leer; en cada vuelta descomprime un cuadro (MDEC) y
 * muestra el anterior a 24 bits. Acaba con el ultimo cuadro (g_video_fin) o si
 * se pulsa X, START o SELECT (botones). Al final deja el CD en modo normal, quita los
 * avisos y vuelve al bufer de dibujo del juego. */
void Video_Reproduce(char *nombre)
{
    DISPENV disp;
    DRAWENV draw;
    CdlFILE f;
    unsigned char param[16];
    int id;
    int botones;

    botones = PADRdown | PADselect | PADstart;
    g_video_primera_tira = 1;
    func_80083F98();
    SsSetSerialAttr(0, 0, 1);
    SsSetSerialVol(0, 0xFF, 0xFF);
    if (CdSearchFile(&f, nombre) == 0) {
        return;
    }
    g_video_minuto = f.pos.minute;
    g_video_segundo = f.pos.second;
    g_video_sector = f.pos.sector;
    Video_PreparaZonas(&g_video, 0, 0x100, 0x1E0, 0x100);
    Video_PreparaZonas(&g_video, 0, 0x100, 0x1E0, 0x100);
    Video_PreparaLectura(&g_video_minuto, 0xFFFFFFF, Video_AvisoTira, 0);
    Video_DecodificaCuadro(&g_video);
    do {
        DecDCTin(g_video.vlcbuf[g_video.vlcid], 3);
        DecDCTout(g_video.imgbuf, TIRA(g_video.slice));
        Video_DecodificaCuadro(&g_video);
        Video_EsperaCuadro(&g_video, 0);
        VSync(0);
        id = g_video.rectid == 0;
        SetDefDispEnv(&disp, g_video.rect[id].x, g_video.rect[id].y,
                      g_video.rect[id].w, g_video.rect[id].h);
        SetDefDrawEnv(&draw, g_video.rect[id].x, g_video.rect[id].y,
                      g_video.rect[id].w, g_video.rect[id].h);
        disp.disp.w = disp.disp.w * 2 / 3;
        disp.isrgb24 = 1;
        PutDispEnv(&disp);
        PutDrawEnv(&draw);
        SetDispMask(1);
    } while (g_video_fin != 1 && !(PadRead(1) & botones));
    param[0] = CdlModeSpeed;
    CdControlB(CdlSetmode, param, 0);
    DecDCToutCallback(0);
    CdDataCallback(0);
    CdReadyCallback(0);
    CdControlB(CdlPause, 0, 0);
    PutDrawEnv(&g_bufer->mapa.draw2);
    PutDispEnv(&g_bufer->disp);
}

/* 0x8004F96C: prepara dec para un video de 480x240: sus bufers, las dos zonas
 * de la pantalla (x0, y0) y (x1, y1), y la primera tira de 24 pixeles. */
void Video_PreparaZonas(DecVideo *dec, int x0, int y0, int x1, int y1)
{
    dec->vlcbuf[0] = g_video_datos0;
    dec->vlcbuf[1] = g_video_datos1;
    dec->vlcid = 0;
    dec->imgbuf = g_video_imagen;
    dec->rectid = 0;
    dec->isdone = 0;
    dec->rect[0].x = x0;
    dec->rect[0].y = y0;
    dec->rect[0].w = 480;
    dec->rect[0].h = 240;
    dec->rect[1].x = x1;
    dec->rect[1].y = y1;
    dec->rect[1].w = 480;
    dec->rect[1].h = 240;
    dec->slice.x = x0;
    dec->slice.y = y0;
    dec->slice.w = 24;
    dec->slice.h = 240;
}

/* 0x8004F9D4: prepara la reproduccion de un video: reinicia el MDEC, pone
 * callback como aviso de fin de cada bloque descomprimido, prepara el bufer en
 * anillo y la lectura en streaming hasta el cuadro end_frame (avisando con
 * frame_callback) y empieza a leer el CD en la posicion pos. */
void Video_PreparaLectura(unsigned char *pos, unsigned long end_frame, void (*callback)(),
                   void (*frame_callback)())
{
    DecDCTReset(0);
    g_video_fin = 0;
    DecDCToutCallback(callback);
    StSetRing(g_video_anillo, 32);
    StSetStream(1, 1, end_frame, 0, frame_callback);
    Video_EmpiezaCD(pos);
}

/* 0x8004FA5C: aviso del MDEC (lo pone Video_PreparaLectura) cuando termina una tira: la
 * sube a la VRAM y pide la siguiente. La primera de cada cuadro avanza otra
 * cantidad si el ancho no es multiplo de 24 (con 320 pixeles, 480 unidades, lo es).
 * Con la ultima da el cuadro por completo y pasa a la otra zona de la pantalla.
 * StCdIntrFlag vale 1 si la libreria no pudo guardar un sector del CD porque el
 * MDEC estaba enviando esta tira: hay que repetirlo ahora.
 *
 * Conjetura (R36): `copia` no se usa. El original reserva en la pila 8 bytes que no
 * toca, justo un RECT, y ninguna forma sin ella los da (docs/VIDEO.md). En otro juego
 * reconstruido, la funcion equivalente copia la tira en un RECT local y la sube al
 * final; aqui se sube al principio, asi que la copia sobraria y quedaria solo la
 * declaracion. */
void Video_AvisoTira(void)
{
    short resto;
    RECT copia;

    if (StCdIntrFlag != 0) {
        StCdInterrupt();
        StCdIntrFlag = 0;
    }
    LoadImage(&g_video.slice, (unsigned long *)g_video.imgbuf);
    if (g_video_primera_tira != 0 && (resto = g_video.rect[g_video.rectid].w % 24) != 0) {
        g_video_primera_tira = 0;
        g_video.slice.x += resto * 3 / 2;
    } else {
        g_video.slice.x += 24;
    }
    if (g_video.slice.x < g_video.rect[g_video.rectid].x + g_video.rect[g_video.rectid].w) {
        DecDCTout(g_video.imgbuf, TIRA(g_video.slice));
    } else {
        g_video.isdone = 1;
        g_video.rectid = g_video.rectid == 0;
        g_video.slice.x = g_video.rect[g_video.rectid].x;
        g_video.slice.y = g_video.rect[g_video.rectid].y;
        g_video_primera_tira = 1;
    }
}

/* 0x8004FC54: espera el siguiente cuadro del video (Video_TomaCuadro), lo
 * decodifica con DecDCTvlc en el otro bufer y lo libera del anillo. Devuelve 0,
 * o -1 si no llega tras 0x800000 intentos. */
int Video_DecodificaCuadro(DecVideo *dec)
{
    unsigned long *next;
    int count;

    count = 0x800000;
    while ((next = Video_TomaCuadro(dec)) == 0) {
        if (--count == 0) {
            return -1;
        }
    }
    dec->vlcid = dec->vlcid == 0;
    DecDCTvlc(next, dec->vlcbuf[dec->vlcid]);
    StFreeRing(next);
    return 0;
}

/* 0x8004FCDC: toma del anillo el siguiente cuadro del video. Si no llega tras
 * 0x800000 intentos, o si no es un cuadro de video (las dos palabras del
 * principio no coinciden con las de la cabecera), devuelve 0. Marca el ultimo
 * cuadro (g_video_fin) y ajusta el tamano de las zonas de dec al del video (en
 * 24 bits: 3/2 del ancho). */
unsigned long *Video_TomaCuadro(DecVideo *dec)
{
    unsigned long *addr;
    StHEADER *sector;
    int count;

    count = 0x800000;
    while (StGetNext(&addr, (unsigned long **)&sector)) {
        if (--count == 0) {
            return 0;
        }
    }
    if (addr[0] != sector->dummy1 || addr[1] != sector->dummy2) {
        StFreeRing(addr);
        return 0;
    }
    if (sector->frameCount >= g_video_cuadros) {
        g_video_fin = 1;
    }
    if (g_video_ancho != sector->width || g_video_alto != sector->height) {
        g_video_ancho = sector->width;
        g_video_alto = sector->height;
    }
    dec->rect[0].w = dec->rect[1].w = g_video_ancho * 3 / 2;
    dec->rect[0].h = dec->rect[1].h = g_video_alto;
    dec->slice.h = g_video_alto;
    return addr;
}
