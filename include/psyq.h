#ifndef PSYQ_H
#define PSYQ_H

/* Funciones y constantes de PsyQ 3.5 que usa el juego.
 * No tenemos las cabeceras originales del SDK: los prototipos y valores
 * siguen la documentacion publica de PsyQ (libgpu, libetc, libcd, libspu, libc). */

/* libc */
void *memset(void *dst, int c, int n);
void srand(unsigned int seed);
int rand(void);
int abs(int a);
void qsort(void *base, int n, int size, int (*cmp)());
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, int n);
char *strncat(char *dst, const char *src, int n);
void exit(void);

/* libapi */
void SetMem(int megabytes);
int format(char *fs);
long delete(char *nombre);

/* eventos de la BIOS (kernel.h) */
#define HwCARD 0xF0000011 /* tarjeta de memoria (hardware) */
#define SwCARD 0xF4000001 /* tarjeta de memoria (software) */
#define EvSpINT 0x0002    /* interrupcion */
#define EvSpIOE 0x0004    /* fin de entrada/salida */
#define EvSpTIMOUT 0x0100 /* tiempo agotado */
#define EvSpNEW 0x2000    /* dispositivo nuevo */
#define EvSpERROR 0x8000  /* error */
#define EvMdINTR 0x1000
#define EvMdNOINTR 0x2000
#define RCntMdINTR 0x1000
#define RCntMdNOINTR 0x2000
long OpenEvent(unsigned long desc, long spec, long mode, long (*func)());
long CloseEvent(long event);
long TestEvent(long event);
long EnableEvent(long event);
long DisableEvent(long event);
int EnterCriticalSection(void);
void ExitCriticalSection(void);
long SetRCnt(unsigned long spec, unsigned short target, long mode);
long StopRCnt(unsigned long spec);

/* libapi: contadores */
#define RCntCNT0 0xF2000000 /* contador 0 (pixeles) */
#define RCntCNT1 0xF2000001 /* contador 1 (lineas horizontales) */
long StartRCnt(unsigned long spec);
long GetRCnt(unsigned long spec);
long ResetRCnt(unsigned long spec);

/* libgpu */
typedef struct {
    short x, y; /* esquina en la VRAM */
    short w, h; /* tamano */
} RECT;
typedef struct {
    unsigned long tag;
    unsigned long code[15];
} DR_ENV;

typedef struct {
    RECT clip;
    short ofs[2];
    RECT tw;
    unsigned short tpage;
    unsigned char dtd, dfe, isbg, r0, g0, b0;
    DR_ENV dr_env;
} DRAWENV; /* 0x5C bytes */

typedef struct {
    RECT disp;
    RECT screen;
    unsigned char isinter, isrgb24, pad0, pad1;
} DISPENV;

typedef struct {
    unsigned long tag;
    unsigned char r0, g0, b0, code;
    short x0, y0;
    unsigned char u0, v0;
    unsigned short clut;
    short x1, y1;
    unsigned char u1, v1;
    unsigned short tpage;
    short x2, y2;
    unsigned char u2, v2;
    unsigned short pad1;
    short x3, y3;
    unsigned char u3, v3;
    unsigned short pad2;
} POLY_FT4;

typedef struct {
    unsigned long tag;
    unsigned char r0, g0, b0, code;
    short x0, y0;
    unsigned char u0, v0;
    unsigned short clut;
    unsigned char r1, g1, b1, p1;
    short x1, y1;
    unsigned char u1, v1;
    unsigned short tpage;
    unsigned char r2, g2, b2, p2;
    short x2, y2;
    unsigned char u2, v2;
    unsigned short pad2;
    unsigned char r3, g3, b3, p3;
    short x3, y3;
    unsigned char u3, v3;
    unsigned short pad3;
} POLY_GT4;

typedef struct {
    unsigned long tag;
    unsigned char r0, g0, b0, code;
    short x0, y0;
    short w, h;
} TILE;

typedef struct {
    unsigned long tag;
    unsigned long code[2];
} DR_MODE;

typedef struct {
    unsigned long tag;
    unsigned char r0, g0, b0, code;
    short x0, y0;
    unsigned char u0, v0;
    unsigned short clut;
    short w, h;
} SPRT;

void SetTile(TILE *prim);
void SetLineF2(void *prim);

/* Relleno de un rectangulo de la VRAM (PsyQ 3.5; ya no esta en el SDK 4.4).
 * La forma es la que usa el juego: como TILE. */
typedef struct {
    unsigned long tag;
    unsigned char r0, g0, b0, code;
    short x0, y0;
    short w, h;
} BLKFILL;
void SetBlockFill(BLKFILL *prim);
int ResetGraph(int mode);
unsigned short GetTPage(int tp, int abr, int x, int y);
int SetGraphDebug(int level);
DRAWENV *PutDrawEnv(DRAWENV *env);
DRAWENV *SetDefDrawEnv(DRAWENV *env, int x, int y, int w, int h);
int DrawSync(int mode);
int LoadImage(RECT *rect, unsigned long *p);
int StoreImage(RECT *rect, unsigned long *p);
int MoveImage(RECT *rect, int x, int y);
int rcos(int a);
int rsin(int a);
int catan(int a);
int FntPrint();
unsigned long *FntFlush(int id);

/* Macros de libgpu: rellenan las 4 esquinas de una primitiva (posicion y
 * coordenadas de textura), en el orden 0, 1, 2, 3. */
#define setXY4(p, X0, Y0, X1, Y1, X2, Y2, X3, Y3) \
    ((p)->x0 = (X0), (p)->y0 = (Y0), (p)->x1 = (X1), (p)->y1 = (Y1), \
     (p)->x2 = (X2), (p)->y2 = (Y2), (p)->x3 = (X3), (p)->y3 = (Y3))
#define setUV4(p, U0, V0, U1, V1, U2, V2, U3, V3) \
    ((p)->u0 = (U0), (p)->v0 = (V0), (p)->u1 = (U1), (p)->v1 = (V1), \
     (p)->u2 = (U2), (p)->v2 = (V2), (p)->u3 = (U3), (p)->v3 = (V3))
/* Lo mismo a partir de la esquina, el ancho y el alto. */
#define setXYWH(p, X, Y, W, H) \
    setXY4(p, X, Y, (X) + (W), Y, X, (Y) + (H), (X) + (W), (Y) + (H))
#define setUVWH(p, U, V, W, H) \
    setUV4(p, U, V, (U) + (W), V, U, (V) + (H), (U) + (W), (V) + (H))
#define setRECT(r, X, Y, W, H) \
    ((r)->x = (X), (r)->y = (Y), (r)->w = (W), (r)->h = (H))
/* Principio comun de todas las primitivas. setTile prepara un TILE sin llamar a la
 * libreria, y las otras dos ponen (1) o quitan (0) un bit del codigo:
 * semitransparente y textura sin color propio. */
typedef struct {
    unsigned addr : 24; /* donde esta la siguiente */
    unsigned len : 8;   /* palabras que mide esta */
    unsigned char r0, g0, b0, code;
} P_TAG;
#define setlen(p, n) (((P_TAG *)(p))->len = (n))
#define setcode(p, n) (((P_TAG *)(p))->code = (n))
#define setTile(p) (setlen(p, 3), setcode(p, 0x60))
#define setSemiTrans(p, abe) \
    ((abe) ? (((P_TAG *)(p))->code |= 2) : (((P_TAG *)(p))->code &= ~2))
#define setShadeTex(p, tge) \
    ((tge) ? (((P_TAG *)(p))->code |= 1) : (((P_TAG *)(p))->code &= ~1))
DISPENV *PutDispEnv(DISPENV *env);
#define getClut(x, y) (((y) << 6) | (((x) >> 4) & 0x3F))
unsigned short LoadClut(unsigned long *clut, int x, int y);
unsigned short LoadTPage(unsigned long *pix, int tp, int abr, int x, int y, int w, int h);
void DrawOTag(unsigned long *ot);
unsigned long *ClearOTag(unsigned long *ot, int n);
unsigned long *ClearOTagR(unsigned long *ot, int n);
void DrawPrim(void *prim);
void AddPrim(void *ot, void *prim);
void SetPolyFT4(void *prim);
typedef struct {
    unsigned long tag;
    unsigned char r0, g0, b0, code;
    short x0, y0;
    short x1, y1;
    short x2, y2;
    short x3, y3;
} POLY_F4;
void SetPolyF4(POLY_F4 *p);
void SetPolyGT4(void *prim);
void SetSprt(SPRT *p);
int printf(char *fmt, ...);
void SetSemiTrans(void *prim, int abe);
void SetShadeTex(void *prim, int tge);
void SetDrawMode(DR_MODE *p, int dfe, int dtd, int tpage, RECT *tw);
void FntLoad(int tx, int ty);
int FntOpen(int x, int y, int w, int h, int isbg, int n);
void SetDumpFnt(int id);

/* libcd */
int CdInit(void);
typedef void (*CdlCB)(unsigned char status, unsigned char *result);
CdlCB CdSyncCallback(CdlCB func);
CdlCB CdReadyCallback(CdlCB func);
#define CdlComplete 2      /* estado de CdSyncCallback: la orden ha terminado */
#define CdlDataReady 1    /* estado de CdReadyCallback: hay un sector listo */
#define CdlReadN 0x06
#define CdlPause 0x09
#define CdlSetmode 0x0E
#define CdlSeekL 0x15
#define CdlSeekP 0x16
#define CdlModeRT 0x40     /* lectura de audio XA en tiempo real */
#define CdlModeSpeed 0x80  /* doble velocidad */
#define CdlModeStream 0x100
/* de BCD (minutos, segundos y sectores de CdlLOC) a entero y al reves */
#define btoi(b) ((b) / 16 * 10 + (b) % 16)
#define itob(i) ((i) / 10 * 16 + (i) % 10)
int CdControl(unsigned char com, unsigned char *param, unsigned char *result);
int CdRead2(long mode);
int CdGetSector(void *madr, int size);
int CdSync(int mode, unsigned char *result);
int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
int CdRead(int sectors, unsigned long *buf, int mode);
int CdReadSync(int mode, unsigned char *result);

/* libcd: lectura en streaming */
typedef struct {
    unsigned char minute;
    unsigned char second;
    unsigned char sector;
    unsigned char track;
} CdlLOC;

typedef struct {         /* un archivo del disco (CdSearchFile) */
    CdlLOC pos;
    unsigned long size;
    char name[16];
} CdlFILE;

CdlFILE *CdSearchFile(CdlFILE *fp, char *name);
int CdSetDebug(int level);

typedef struct {         /* cabecera de cada sector de un video .STR */
    unsigned short id;
    unsigned short type;
    unsigned short secCount;
    unsigned short nSectors;
    unsigned long frameCount; /* numero del cuadro */
    unsigned long frameSize;
    unsigned short width;
    unsigned short height;
    unsigned long dummy1;
    unsigned long dummy2;
    CdlLOC loc;
} StHEADER;

unsigned long StGetNext(unsigned long **addr, unsigned long **header);
void StSetRing(unsigned long *ring_addr, unsigned long ring_size);
void StSetStream(unsigned long mode, unsigned long start_frame, unsigned long end_frame,
                 void (*func1)(), void (*func2)());
unsigned long StFreeRing(unsigned long *base);
void StCdInterrupt(void);
extern int StCdIntrFlag; /* 1: StCdInterrupt no pudo copiar un sector (MDEC ocupado) */

/* libpress: descompresion de los videos (MDEC) */
void DecDCTReset(int mode);
int DecDCToutCallback(void (*func)());
int DecDCTvlc(unsigned long *bs, unsigned long *buf);

/* libetc */
int VSync(int mode);
int ResetCallback(void);
void PadInit(int mode);
unsigned long PadRead(int id);
/* los botones que da PadRead: L, los de la izquierda del mando, y R, los de la derecha */
#define PADL2 0x1
#define PADR2 0x2
#define PADL1 0x4
#define PADR1 0x8
#define PADRup 0x10    /* triangulo */
#define PADRright 0x20 /* circulo */
#define PADRdown 0x40  /* X */
#define PADRleft 0x80  /* cuadrado */
#define PADselect 0x100
#define PADstart 0x800
#define PADLup 0x1000
#define PADLright 0x2000
#define PADLdown 0x4000
#define PADLleft 0x8000

/* libgte */
void InitGeom(void);
void SetGeomOffset(long ofx, long ofy);

/* libcard */
void InitCARD(long pad_enable);
long StartCARD(void);
void _bu_init(void);
void _new_card(void);

/* libapi: archivos */
/* para que abre open el archivo; con O_CREAT, los bloques que se le dan van en los 16 bits de arriba */
#define O_RDONLY 1
#define O_WRONLY 2
#define O_CREAT 0x200
long open(char *devname, unsigned long flag);
long close(long fd);
long write(long fd, void *buf, long n);
long read(long fd, void *buf, long n);
long delete(char *name);
long _card_clear(long chan);
long _card_info(long chan);
long _card_load(long chan);

/* libspu */
#define SPU_OFF 0

typedef struct {
    short left;
    short right;
} SpuVolume;

typedef struct {
    unsigned long voice;     /* bits de las voces */
    unsigned long mask;      /* campos que se aplican (SPU_VOICE_*) */
    SpuVolume volume;
    SpuVolume volmode;
    SpuVolume volumex;
    unsigned short pitch;    /* 0x1000 = 44100 Hz */
    unsigned short note;
    unsigned short sample_note;
    short envx;
    unsigned long addr;      /* direccion del sonido en la memoria de la SPU */
    unsigned long loop_addr;
    long a_mode;
    long s_mode;
    long r_mode;
    unsigned short ar;
    unsigned short dr;
    unsigned short sr;
    unsigned short rr;
    unsigned short sl;
    unsigned short adsr1;
    unsigned short adsr2;
} SpuVoiceAttr;

#define SPU_VOICE_VOLL (1 << 0)
#define SPU_VOICE_VOLR (1 << 1)
#define SPU_VOICE_PITCH (1 << 4)
#define SPU_VOICE_WDSA (1 << 7)
#define SPU_VOICE_ADSR_AMODE (1 << 8)
#define SPU_VOICE_ADSR_SMODE (1 << 9)
#define SPU_VOICE_ADSR_RMODE (1 << 10)
#define SPU_VOICE_ADSR_AR (1 << 11)
#define SPU_VOICE_ADSR_DR (1 << 12)
#define SPU_VOICE_ADSR_SR (1 << 13)
#define SPU_VOICE_ADSR_RR (1 << 14)
#define SPU_VOICE_ADSR_SL (1 << 15)

#define SPU_VOICE_LINEARIncN 1
#define SPU_VOICE_LINEARDecN 3

void SpuSetVoiceAttr(SpuVoiceAttr *attr);
void SpuSetKey(long on_off, unsigned long voice_bit);
long SpuGetKeyStatus(unsigned long voice_bit);
#define SPU_RESET 3
#define SPU_ON 1
#define SPU_ON_ENV_OFF 3    /* de SpuGetKeyStatus: encendida, pero ya no suena */
#define SPU_21CH (1L << 21) /* el bit de la voz 21, la del audio en streaming */
long SpuSetIRQ(long on_off);
unsigned long SpuSetIRQAddr(unsigned long addr);
typedef void (*SpuIRQCallbackProc)(void);
SpuIRQCallbackProc SpuSetIRQCallback(SpuIRQCallbackProc func);
#define SPU_TRANSFER_PEEK 0 /* SpuIsTransferCompleted no espera */
#define SPU_TRANSFER_WAIT 1
unsigned long SpuSetTransferStartAddr(unsigned long addr);
long SpuIsTransferCompleted(long flag);
void SpuQuit(void);

typedef struct {
    SpuVolume volume;
    long reverb;
    long mix;
} SpuExtAttr;

typedef struct {
    unsigned long mask;  /* campos que se aplican (SPU_COMMON_*) */
    SpuVolume mvol;      /* volumen general */
    SpuVolume mvolmode;
    SpuVolume mvolx;
    SpuExtAttr cd;
    SpuExtAttr ext;
} SpuCommonAttr;

#define SPU_COMMON_MVOLL (1 << 0)
#define SPU_COMMON_MVOLR (1 << 1)
#define SPU_TRANSFER_BY_DMA 0

void SpuInit(void);
long SpuInitMalloc(long num, char *top);
long SpuMalloc(long size);
long SpuSetTransferMode(long mode);
void SpuSetCommonAttr(SpuCommonAttr *attr);

/* libc de la PsyQ */
void *memcpy(void *dst, const void *src, unsigned int n);
char *strcpy(char *dst, const char *src);

struct DIRENTRY {
    char name[20];
    long attr;
    long size;
    struct DIRENTRY *next;
    long head;
    char system[4];
};
struct DIRENTRY *firstfile(char *name, struct DIRENTRY *dir);
struct DIRENTRY *nextfile(struct DIRENTRY *dir);
char *strcat(char *dst, const char *src);
/* LIBSPU: SpuRead o SpuWrite (los dos objetos tienen los mismos bytes) */
unsigned long func_8007D47C(unsigned char *addr, unsigned long size);

#endif
