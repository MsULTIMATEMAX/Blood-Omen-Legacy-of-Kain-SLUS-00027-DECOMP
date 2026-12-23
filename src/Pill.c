/* 0x800593B4-0x8005A4A8: la lectura de PILL.BIG y las ordenes al CD (docs/PILL_BIG.md). */
#include "funciones.h"

long D_800A8068 = 1; /* no la usa nadie */
long g_cd_errores = 0; /* errores de lectura seguidos, y al tercero se repite la peticion */
/* La cambia el aviso del CD: por eso es volatile. */
volatile long g_cd_moviendo = 0; /* 1 hasta que el CD avisa de que ha llegado a la posicion pedida */
long D_800A8074 = 0; /* no la usa nadie */
long g_cd_leyendo = 0; /* 1 mientras se lee del CD. Nadie lo lee */
long g_pill_inicio; /* posicion de PILL.BIG en el disco, en bytes */
long g_pill_tamano; /* tamano del ultimo archivo leido */
long g_pill_entradas; /* cuantos archivos hay en PILL.BIG */
unsigned char *g_cd_destino; /* donde se copia el sector siguiente */
long g_cd_faltan; /* sectores que faltan por leer */

/* Entero a BCD, como los de CdlLOC. */
#define BCD(i) ((i) / 10 * 16 + (i) % 10)

/* 0x800593B4: aviso del CD al terminar una orden (CdSyncCallback). Si termino bien, borra
 * g_cd_moviendo; si no, marca la peticion actual con PETICION_FALLA. */
void Pill_AvisoOrden(unsigned char status, unsigned char *result)
{
    if (status == CdlComplete) {
        if (g_cd_moviendo) {
            g_cd_moviendo = 0;
        }
    } else {
        g_peticiones[g_peticion].estado = PETICION_FALLA;
    }
}

/* Lo que Pill_PideLectura deja en la ultima palabra del destino: mientras siga
 * ahi, la lectura no ha terminado. */
#define SIN_LLEGAR 0xADE00EDA

/* 0x80059410: hace avanzar la peticion actual (g_peticion) de g_peticiones: si
 * esta pedida o fallo, manda mover el lector a su posicion (CdlSeekP); cuando
 * llega, empieza a leer (Pill_EmpiezaLectura), y cuando la ultima palabra del destino
 * ha cambiado, la da por terminada y llama a su aviso. No espera: la llaman una
 * y otra vez. */
void Pill_AvanzaPeticion(void)
{
    if (g_peticiones[g_peticion].estado == PETICION_LIBRE) {
        g_peticion = 0;
    }
    if (g_peticiones[g_peticion].estado == PETICION_LEE && *g_peticiones[g_peticion].fin != SIN_LLEGAR) {
        g_peticiones[g_peticion].estado = PETICION_LIBRE;
        if (g_peticiones[g_peticion].aviso != 0) {
            g_peticiones[g_peticion].aviso(g_peticiones[g_peticion].tamano);
        }
        g_peticion = 0;
    }
    if (g_peticiones[g_peticion].estado == PETICION_PEDIDA || g_peticiones[g_peticion].estado == PETICION_FALLA) {
        if (g_peticiones[g_peticion].estado == PETICION_FALLA) {
            Pill_ReiniciaCD();
        }
        g_peticiones[g_peticion].estado = PETICION_BUSCA;
        g_cd_moviendo = 1;
        CdControl(CdlSeekP, (unsigned char *)&g_peticiones[g_peticion].pos, 0);
    }
    if (g_peticiones[g_peticion].estado == PETICION_BUSCA && g_cd_moviendo == 0) {
        *g_peticiones[g_peticion].fin = SIN_LLEGAR;
        g_peticiones[g_peticion].estado = PETICION_LEE;
        Pill_EmpiezaLectura(g_peticiones[g_peticion].sectores, g_peticiones[g_peticion].destino, CdlModeSpeed);
    }
}

/* 0x80059638: apunta en g_peticiones una peticion de lectura de PILL.BIG: los sectores
 * que diga sectores, desde el byte pos, en destino, y la funcion aviso a la que se llama
 * al terminar (o 0). Pasa la posicion a minuto, segundo y sector en BCD y deja
 * una marca en la ultima palabra del destino, para saber cuando ha llegado
 * (Pill_AvanzaPeticion). Devuelve el numero de peticion. */
int Pill_PideLectura(int pos, unsigned char *destino, int sectores, void (*aviso)(int tamano))
{
    int n;
    int m;
    int s;

    pos += g_pill_inicio;
    n = g_peticion_nueva;
    m = pos / 9216000; /* 60 * 75 sectores de 2048 bytes */
    pos %= 9216000;
    s = pos;
    pos %= 153600; /* 75 sectores */
    if (g_peticiones[n].estado != PETICION_LIBRE) {
        /* (R36) el original lee estado aqui y no hace nada con el: quiza un aviso quitado */
    }
    g_peticiones[n].pos.minute = BCD(m);
    g_peticiones[n].pos.second = BCD(s / 153600);
    g_peticiones[n].pos.sector = BCD(pos / 2048);
    g_peticiones[n].estado = PETICION_PEDIDA;
    g_peticiones[n].sectores = sectores;
    g_peticiones[n].destino = destino;
    g_cd_errores = 0;
    g_peticiones[n].aviso = aviso;
    g_peticiones[n].fin = (s32 *)(destino + sectores * 2048 - 4);
    *g_peticiones[n].fin = 0xADE00EDA;
    g_peticion_nueva = 0;
    Pill_AvanzaPeticion();
    return n;
}

/* 0x80059830: abre PILL.BIG: busca el archivo en el disco, guarda su posicion
 * en bytes en g_pill_inicio, deja libres las 16 peticiones y lee el indice: el
 * numero de entradas y las entradas (12 bytes cada una, en g_pill_indice;
 * docs/PILL_BIG.md). Devuelve 0 si no lo encuentra. El nombre es fijo: name no
 * se usa. */
int Pill_Abre(char *name)
{
    char nombre[] = "\\KAIN\\PILL.BIG;1";
    CdlFILE f;
    int pos;
    int i;

    CdSetDebug(0);
    if (CdSearchFile(&f, nombre) == 0) {
        return 0;
    }
    CdSyncCallback(Pill_AvisoOrden);
    pos = btoi(f.pos.minute) * (60 * 75 * 2048);
    pos += btoi(f.pos.second) * (75 * 2048);
    pos += btoi(f.pos.sector) * 2048;
    g_pill_inicio = pos;
    for (i = 0; i < 16; i++) {
        g_peticiones[i].estado = PETICION_LIBRE;
    }
    g_peticion = 0;
    g_peticion_nueva = 0;
    Pill_LeeSeguido((unsigned char *)&g_pill_entradas, 4);
    Pill_LeeSeguido((unsigned char *)g_pill_indice, (g_pill_entradas + 1) * 12);
    return 1;
}

/* 0x800599C0: lee size bytes seguidos de PILL.BIG en dest desde el bufer de
 * 8 KB g_bufer_lectura (posicion g_pill_leido). Cuando el bufer se acaba, pide el
 * bloque siguiente (numero g_pill_bloque) y espera a que llegue. Fallo del
 * original: lo que saca del bufer antes de pedir otro bloque no se resta de size,
 * asi que copia bytes de mas (docs/PILL_BIG.md). */
void Pill_LeeSeguido(unsigned char *dest, int size)
{
    int n;
    int req;

    while (size != 0) {
        n = size;
        if (size > 0x2000) {
            n = 0x2000;
        }
        if (n + g_pill_leido >= 0x2000) {
            memcpy(dest, g_bufer_lectura + (g_pill_leido & 0x1FFF), 0x2000 - g_pill_leido);
            dest += 0x2000 - g_pill_leido;
            g_pill_leido = 0;
            req = Pill_PideLectura(g_pill_bloque++ << 13, g_bufer_lectura, 4, 0);
            while (g_peticiones[req].estado != PETICION_LIBRE) {
                Pill_AvanzaPeticion();
            }
            size -= n;
            memcpy(dest, g_bufer_lectura, n);
            g_pill_leido = n;
            dest += n;
        } else {
            memcpy(dest, g_bufer_lectura + g_pill_leido, n);
            dest += n;
            g_pill_leido += n;
        }
    }
}

/* 0x80059B2C: pide la lectura del archivo name de PILL.BIG en dest, sin
 * esperar: busca su entrada en el indice por el hash del nombre y devuelve el
 * numero de peticion. Guarda el tamano en g_pill_tamano y en la peticion. a2 no
 * se usa. */
int Pill_PideArchivo(char *name, void *dest, int unused, void (*aviso)(int tamano))
{
    unsigned long hash;
    int i;
    int req;

    i = 0;
    if (g_carga_animada) {
        Pantalla_AnimaCarga();
    }
    hash = Pill_HashNombre(name);
    for (; i < g_pill_entradas; i++) {
        if (g_pill_indice[i].hash == hash) {
            break;
        }
    }
    req = Pill_PideLectura(g_pill_indice[i].posicion, dest, (g_pill_indice[i].tamano + 0x7FF) / 0x800, aviso);
    g_peticiones[req].tamano = g_pill_tamano = g_pill_indice[i].tamano;
    return req;
}

/* 0x80059C38: atiende las lecturas pendientes (Pill_AvanzaPeticion) y devuelve 1 si
 * la peticion n de PILL.BIG ya ha terminado. */
int Pill_HaTerminado(int n)
{
    Pill_AvanzaPeticion();
    return g_peticiones[n].estado == PETICION_LIBRE;
}

/* 0x80059C80: carga el archivo name de PILL.BIG en dest y espera a que
 * termine: como Pill_PideArchivo, pero ademas espera la peticion. Cada 600
 * vueltas sin terminar llama a Pill_ReiniciaCD y la vuelve a marcar en curso.
 * Devuelve 1. a2 no se usa. */
int Pill_CargaArchivo(char *name, void *dest, int unused)
{
    unsigned long hash;
    int i;
    int req;
    int tries;

    CdSync(0, 0);
    tries = 0;
    if (g_carga_animada) {
        Pantalla_AnimaCarga();
    }
    hash = Pill_HashNombre(name);
    for (i = 0; i < g_pill_entradas; i++) {
        if (g_pill_indice[i].hash == hash) {
            break;
        }
    }
    req = Pill_PideLectura(g_pill_indice[i].posicion, dest, (g_pill_indice[i].tamano + 0x7FF) / 0x800, 0);
    g_peticiones[req].tamano = g_pill_tamano = g_pill_indice[i].tamano;
    while (g_peticiones[req].estado != PETICION_LIBRE) {
        Pill_AvanzaPeticion();
        if (++tries > 600) {
            Pill_ReiniciaCD();
            g_peticiones[req].estado = PETICION_PEDIDA;
            tries = 0;
        }
        VSync(0);
    }
    return 1;
}

/* 0x80059DF8: devuelve 0 (sin mas). Nadie la llama. */
int func_80059DF8(void)
{
    return 0;
}

/* 0x80059E00: devuelve D_800A7C70 y lo pone a 0. Nadie la llama. */
int func_80059E00(void)
{
    int valor;

    valor = D_800A7C70;
    D_800A7C70 = 0;
    return valor;
}

/* 0x80059E18: toma los 4 caracteres siguientes de name para el hash de
 * PILL.BIG: pasa las minusculas a mayusculas y cambia '\\' y '/' por ':'.
 * Si el nombre se acaba, rellena con 0. Deja en *out los 4 bytes juntos
 * (el primero en el byte bajo) y devuelve por donde sigue el nombre. */
inline unsigned char *Pill_HashGrupo(unsigned char *name, unsigned long *out)
{
    unsigned long c[4];
    unsigned char ch;
    int i;

    c[0] = c[1] = c[2] = c[3] = 0;
    for (i = 0; i < 4; i++) {
        ch = *name;
        if (ch >= 'a' && ch <= 'z') {
            ch &= 0xDF;
        }
        c[i] = (ch == '\\' || ch == '/') ? ':' : ch;
        name += *name != 0;
    }
    *out = (c[3] << 24) | (c[2] << 16) | (c[1] << 8) | c[0];
    return name;
}

/* 0x80059ED8: hash del nombre de un archivo de PILL.BIG (docs/PILL_BIG.md):
 * XOR de los grupos de 4 caracteres que da Pill_HashGrupo. */
inline unsigned long Pill_HashNombre(unsigned char *name)
{
    unsigned long word;
    unsigned long hash;

    hash = 0;
    word = 0;
    while (*name != 0) {
        name = Pill_HashGrupo(name, &word);
        hash ^= word;
    }
    return hash;
}

/* 0x80059FD0: busca el archivo name (con "GAME/" delante) en el indice de
 * PILL.BIG por el hash de su nombre: deja su tamano en g_pill_tamano y devuelve su
 * posicion, o -1 si no esta. Con g_carga_animada llama antes a Pantalla_AnimaCarga. */
int Pill_BuscaArchivo(char *name)
{
    char ruta[128] = "GAME/";
    unsigned long hash;
    int i;

    if (g_carga_animada) {
        Pantalla_AnimaCarga();
    }
    strcat(ruta, name);
    hash = Pill_HashNombre(ruta);
    for (i = 0; i < g_pill_entradas; i++) {
        if (g_pill_indice[i].hash == hash) {
            break;
        }
    }
    if (i == g_pill_entradas) {
        return -1;
    }
    g_pill_tamano = g_pill_indice[i].tamano;
    return g_pill_indice[i].posicion;
}

/* 0x8005A1C0: lleva el lector del CD a la posicion pos de PILL.BIG (en bytes):
 * la pasa a minuto, segundo y sector en la peticion g_peticion_nueva y manda la orden
 * CdlSeekP (0x16) sin esperar. */
void Pill_MueveLector(int pos)
{
    int m, s, f, n;

    n = g_peticion_nueva;
    pos += g_pill_inicio;
    m = pos / (60 * 75 * 2048);
    s = pos - m * (60 * 75 * 2048);
    f = s - s / (75 * 2048) * (75 * 2048);
    g_peticiones[n].pos.minute = itob(m);
    g_peticiones[n].pos.second = itob(s / (75 * 2048));
    g_peticiones[n].pos.sector = itob(f / 2048);
    CdControlB(CdlSeekP, (unsigned char *)&g_peticiones[n].pos, 0);
}

/* 0x8005A33C: lee el estado de las 16 peticiones sin usar el valor (como estado es volatile, las
 * lecturas se hacen). En los prototipos escribia las que no habian acabado, "Queue %d %d"
 * (docs/VERSIONES.md); aqui falta el mensaje. Nadie la llama. */
void Pill_MuestraCola(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        g_peticiones[i].estado;
    }
}

/* 0x8005A368: pone g_cd_leyendo a 0. Nadie la llama. */
void func_8005A368(void)
{
    g_cd_leyendo = 0;
}

/* 0x8005A374: aviso del CD (callback de lectura). Si hay un sector listo, lo copia a g_cd_destino y
 * avanza; al leer el ultimo, pausa el CD. Si no, marca la peticion actual con PETICION_FALLA y,
 * tras 3 errores seguidos, llama a Pill_ErrorFatal. */
void Pill_AvisoSector(unsigned char status, unsigned char *result)
{
    if (status == CdlDataReady) {
        CdGetSector(g_cd_destino, 0x200);
        g_cd_errores = 0;
        g_cd_destino += 0x800;
        if (--g_cd_faltan == 0) {
            CdControl(CdlPause, 0, 0);
            g_cd_leyendo = 0;
        }
    } else {
        g_peticiones[g_peticion].estado = PETICION_FALLA;
        if (++g_cd_errores >= 3) {
            Pill_ErrorFatal();
        }
    }
}

/* 0x8005A424: empieza a leer n sectores del CD en dest, en el modo mode:
 * pone el modo, instala el aviso de lectura (Pill_AvisoSector) y manda leer.
 * Devuelve 1 si el CD acepta la orden y 0 si no. */
int Pill_EmpiezaLectura(long n, unsigned char *dest, unsigned char mode)
{
    unsigned char param;

    param = mode;
    CdControl(CdlSetmode, &param, 0);
    CdReadyCallback(Pill_AvisoSector);
    if (CdControl(CdlReadN, 0, 0) == 0) {
        return 0;
    }
    g_cd_destino = dest;
    g_cd_faltan = n;
    g_cd_leyendo = 1;
    return 1;
}
