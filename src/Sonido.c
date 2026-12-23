/* 0x8004FED8-0x800593B4: el audio: efectos, voces y canciones (docs/AUDIO.md). */
#include "funciones.h"

unsigned char g_voz_spu = 0; /* voz de la SPU en la que suena el ultimo efecto, de 0 a 16 */
long g_efectos_leido = 0; /* bytes de efectos de sonido que ya se han leido */
unsigned long g_spu_audio; /* sitio en la SPU del audio en streaming, dos mitades de 0x6800 bytes */
unsigned long g_spu_efectos; /* sitio en la SPU de los efectos de sonido, 0x70000 bytes (Sonido_PreparaSpu) */
s32 g_spu_audio2; /* sitio en la SPU de la segunda mitad del audio en streaming */

/* Los mismos numeros que en Sonido_ReparteMemoria */
int g_efectos_tamano[45] = {
    7472, 11792, 16144, 26416, 2096, 11312, 12608, 3072, 5408,
    14128, 8944, 13376, 1520, 4992, 9264, 18528, 10928, 8512,
    6784, 14032, 21952, 3936, 11040, 4672, 3776, 10848, 4912,
    11856, 3472, 1904, 2816, 5808, 2672, 2448, 5280, 20112,
    6480, 20544, 14832, 5920, 9152, 9504, 13648, 9664, 41000
};

/* 0x8004FED8: copia size bytes de datos a la memoria de la SPU en spu_addr y
 * espera a que termine la transferencia. */
inline void Sonido_CopiaASpu(unsigned long spu_addr, unsigned char *data, unsigned long size)
{
    SpuSetTransferStartAddr(spu_addr);
    func_8007D47C(data, size);
    SpuIsTransferCompleted(SPU_TRANSFER_WAIT);
}

/* 0x8004FF20: calcula los volumenes del audio a partir de los ajustes
 * (ajuste x 0xA3) y aplica el de la musica. Con las voces a 0 copia
 * g_voces_ultima en g_voces_primera. */
void Audio_CalculaVolumenes(void)
{
    g_volumen_voz = g_ajustes[VOLUMEN_VOCES] * 0xA3;
    g_volumen_musica = g_ajustes[VOLUMEN_MUSICA] * 0xA3;
    Audio_PoneVolumen(g_volumen_musica, g_volumen_musica);
    if (g_volumen_voz == 0) {
        g_voces_primera = g_voces_ultima;
    }
}

/* 0x8004FFB4: toca el efecto de sonido n (direccion g_efectos_spu[n] en la SPU)
 * en la voz voice, con ese pitch y volumen izquierdo y derecho: apaga la voz,
 * la prepara y la enciende. */
inline void Sonido_TocaEnVoz(int n, int pitch, int left, int right, int voice)
{
    SpuVoiceAttr attr;

    SpuSetKey(SPU_OFF, 1 << voice);
    attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH | SPU_VOICE_WDSA
              | SPU_VOICE_ADSR_AMODE | SPU_VOICE_ADSR_SMODE | SPU_VOICE_ADSR_RMODE
              | SPU_VOICE_ADSR_AR | SPU_VOICE_ADSR_DR | SPU_VOICE_ADSR_SR
              | SPU_VOICE_ADSR_RR | SPU_VOICE_ADSR_SL;
    attr.voice = 1 << voice;
    attr.volume.left = left;
    attr.volume.right = right;
    attr.pitch = pitch;
    attr.addr = g_efectos_spu[n];
    attr.a_mode = SPU_VOICE_LINEARIncN;
    attr.s_mode = SPU_VOICE_LINEARIncN;
    attr.r_mode = SPU_VOICE_LINEARDecN;
    attr.ar = 0;
    attr.dr = 0;
    attr.sr = 0;
    attr.rr = 0;
    attr.sl = 0xF;
    SpuSetVoiceAttr(&attr);
    SpuSetKey(SPU_ON, attr.voice);
}

/* 0x8005008C: cambia el volumen (izquierdo y derecho) y el pitch de la voz voice. */
void Sonido_CambiaVoz(int unused, int pitch, int left, int right, int voice)
{
    SpuVoiceAttr attr;

    attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH;
    attr.volume.left = left;
    attr.volume.right = right;
    attr.pitch = pitch;
    attr.voice = 1 << voice;
    SpuSetVoiceAttr(&attr);
}

/* 0x800500D0: apaga la voz de la SPU numero voice. */
void Sonido_ApagaVoz(int voice)
{
    SpuSetKey(SPU_OFF, 1 << voice);
}

/* 0x800500F8: devuelve 1 si la voz actual (g_voz_spu) esta sonando. */
int Sonido_SuenaVoz(void)
{
    return SpuGetKeyStatus(1 << g_voz_spu) == SPU_ON;
}

/* 0x80050128: apaga las voces 0 a 16 que esten sonando. */
inline void Sonido_ApagaTodo(void)
{
    int i;

    for (i = 0; i < 17; i++) {
        if (SpuGetKeyStatus(1 << i) == SPU_ON) {
            SpuSetKey(SPU_OFF, 1 << i);
        }
    }
}

/* 0x8005018C: toca el efecto de sonido n con ese pitch y volumen en la voz
 * siguiente (g_voz_spu, de 0 a 16). Mientras habla una voz (g_audio_tipo), a un
 * cuarto del volumen. */
inline void Sonido_Toca(int n, int pitch, int left, int right)
{
    g_voz_spu++;
    if (g_voz_spu > 16) {
        g_voz_spu = 0;
    }
    if (g_audio_tipo) {
        Sonido_TocaEnVoz(n, pitch, left >> 2, right >> 2, g_voz_spu);
    } else {
        Sonido_TocaEnVoz(n, pitch, left, right, g_voz_spu);
    }
}

/* 0x800502D4: reparte la memoria de la SPU entre los 45 efectos de sonido:
 * el primero empieza en g_spu_efectos y cada uno en el siguiente multiplo de 16
 * tras el anterior (tamanos en bytes de ADPCM). */
void Sonido_ReparteMemoria(void)
{
    int sizes[45] = {
        7472, 11792, 16144, 26416, 2096, 11312, 12608, 3072, 5408,
        14128, 8944, 13376, 1520, 4992, 9264, 18528, 10928, 8512,
        6784, 14032, 21952, 3936, 11040, 4672, 3776, 10848, 4912,
        11856, 3472, 1904, 2816, 5808, 2672, 2448, 5280, 20112,
        6480, 20544, 14832, 5920, 9152, 9504, 13648, 9664, 41000
    };
    int i;

    g_efectos_spu[0] = g_spu_efectos;
    for (i = 1; i < 45; i++) {
        g_efectos_spu[i] = (g_efectos_spu[i - 1] + sizes[i - 1] + 15) & ~15;
    }
}

/* 0x80050380: apaga las voces 0 a 16 que sigan sonando y carga el sonido name
 * como efecto numero n: como Sonido_CargaSuelto, pero lo copia a la SPU en
 * g_efectos_spu[n] y suma su tamano a g_efectos_leido. */
inline void Sonido_CargaEfecto(char *name, int n)
{
    unsigned char fin[16] = { 0, 7 };
    unsigned long size;

    Sonido_ApagaTodo();
    Pill_CargaArchivo(name, g_bufer_trabajo, 0);
    g_bufer_trabajo[g_pill_tamano - 15] |= 7;
    memcpy(&g_bufer_trabajo[g_pill_tamano], fin, 16);
    size = g_pill_tamano - 0x20;
    Sonido_CopiaASpu(g_efectos_spu[n], g_bufer_trabajo + 0x30, size);
    g_efectos_leido += g_pill_tamano;
}

/* 0x8005051C: copia a la SPU, en g_efectos_spu[n], el efecto numero n del archivo
 * de sonidos que esta en g_bufer_pixeles. g_efectos_leido es la posicion dentro del
 * archivo y avanza el tamano del efecto. name no se usa: es el nombre del sonido
 * suelto (Sonido_CargaTodos y Sonido_CargaPocos lo pasan en cada llamada). */
inline void Sonido_SubeSiguiente(char *name, int n)
{
    unsigned char *origen = g_bufer_pixeles + g_efectos_leido;
    unsigned char fin[16] = { 0, 7 };
    int size = g_efectos_tamano[n];
    unsigned char *q;
    unsigned char *datos;
    int largo;

    memcpy(g_bufer_trabajo, origen, size);
    q = g_bufer_trabajo + size;
    memcpy(q, fin, 16);
    q[-15] |= 7;
    datos = g_bufer_trabajo + 0x30;
    largo = size - 0x20;
    Sonido_CopiaASpu(g_efectos_spu[n], datos, largo);
    g_efectos_leido += size;
}

/* 0x80050658: como Sonido_CargaEfecto, pero lee el sonido en g_bufer_pixeles, 500000
 * bytes mas alla, y el bloque final lo escribe al principio, no detras del sonido. */
void Sonido_CargaEfectoAparte(char *name, int n)
{
    unsigned char *p = g_bufer_pixeles + 500000;
    unsigned char fin[16] = { 0, 7 };
    unsigned long size;

    Sonido_ApagaTodo();
    Pill_CargaArchivo(name, p, 0);
    p[g_pill_tamano - 15] |= 7;
    memcpy(p, fin, 16);
    size = g_pill_tamano - 0x20;
    Sonido_CopiaASpu(g_efectos_spu[n], p + 0x30, size);
    g_efectos_leido += g_pill_tamano;
}

/* 0x800507E8: apaga las voces 0 a 16 y, si g_tormenta o siempre no son 0, carga como SONIDO_TRUENO
 * un sonido al azar: GAME/THN1.VAG a GAME/THN4.VAG (Sonido_CargaEfecto). */
void Sonido_CargaTrueno(int siempre)
{
    int k;

    Sonido_ApagaTodo();
    if (g_tormenta != 0 || siempre != 0) {
        k = Azar_Entre(0, 3);
        {
            unsigned char nombre[] = "GAME/THN1.VAG";

            nombre[8] += k;
            Sonido_CargaEfecto(nombre, SONIDO_TRUENO);
        }
    }
}

/* 0x80050A1C: toca SONIDO_TRUENO (pitch 0x800) en la voz siguiente (g_voz_spu, de 0 a 16), a un
 * cuarto del volumen si esta hablando una voz (g_audio_tipo). */
void Sonido_TocaCafe(void)
{
    Sonido_Toca(SONIDO_TRUENO, 0x800, g_volumen_voz, g_volumen_voz);
}

/* 0x80050B60: carga GAME/COFFEE.VAG como SONIDO_TRUENO (Sonido_CargaEfecto). */
void Sonido_CargaCafe(void)
{
    unsigned char nombre[] = "GAME/COFFEE.VAG";

    Sonido_CargaEfecto(nombre, SONIDO_TRUENO);
}

/* 0x80050D34: apaga las voces 0 a 16, lee GAME/ALL.VAG (44 efectos seguidos) en
 * g_bufer_pixeles y los copia uno a uno a la SPU (Sonido_SubeSiguiente). */
void Sonido_CargaTodos(void)
{
    g_efectos_leido = 0;
    Sonido_ApagaTodo();
    Pill_CargaArchivo("GAME/ALL.VAG", g_bufer_pixeles, 0);
    Sonido_SubeSiguiente("GAME/BATS.VAG", SONIDO_BATS);
    Sonido_SubeSiguiente("GAME/BLOODUP.VAG", SONIDO_BLOODUP);
    Sonido_SubeSiguiente("GAME/BURN.VAG", SONIDO_BURN);
    Sonido_SubeSiguiente("GAME/CHOIR2.VAG", SONIDO_CHOIR2);
    Sonido_SubeSiguiente("GAME/CLICK.VAG", SONIDO_CLICK);
    Sonido_SubeSiguiente("GAME/DEMR.VAG", SONIDO_DEMR);
    Sonido_SubeSiguiente("GAME/EXPLODE.VAG", SONIDO_EXPLODE);
    Sonido_SubeSiguiente("GAME/FHIT1.VAG", SONIDO_FHIT1);
    Sonido_SubeSiguiente("GAME/FHIT2.VAG", SONIDO_FHIT2);
    Sonido_SubeSiguiente("GAME/FLAMESW.VAG", SONIDO_FLAMESW);
    Sonido_SubeSiguiente("GAME/FLAMESW2.VAG", SONIDO_FLAMESW2);
    Sonido_SubeSiguiente("GAME/FLAY.VAG", SONIDO_FLAY);
    Sonido_SubeSiguiente("GAME/HEARTB.VAG", SONIDO_HEARTB);
    Sonido_SubeSiguiente("GAME/MACE.VAG", SONIDO_MACE);
    Sonido_SubeSiguiente("GAME/MALDEATH.VAG", SONIDO_MALDEATH);
    Sonido_SubeSiguiente("GAME/MDEATH.VAG", SONIDO_MDEATH);
    Sonido_SubeSiguiente("GAME/MDEATH2.VAG", SONIDO_MDEATH2);
    Sonido_SubeSiguiente("GAME/MISSILE.VAG", SONIDO_MISSILE);
    Sonido_SubeSiguiente("GAME/PYRAMID.VAG", SONIDO_PYRAMID);
    Sonido_SubeSiguiente("GAME/SOUL.VAG", SONIDO_SOUL);
    Sonido_SubeSiguiente("GAME/SUCK.VAG", SONIDO_SUCK);
    Sonido_SubeSiguiente("GAME/SWING.VAG", SONIDO_SWING);
    Sonido_SubeSiguiente("GAME/SWORD2.VAG", SONIDO_SWORD2);
    Sonido_SubeSiguiente("GAME/SWORD3.VAG", SONIDO_SWORD3);
    Sonido_SubeSiguiente("GAME/SWORD4.VAG", SONIDO_SWORD4);
    Sonido_SubeSiguiente("GAME/TELE.VAG", SONIDO_TELE);
    Sonido_SubeSiguiente("GAME/UNLOCK.VAG", SONIDO_UNLOCK);
    Sonido_SubeSiguiente("GAME/VAE.VAG", SONIDO_VAE);
    Sonido_SubeSiguiente("GAME/ZOMBIE2.VAG", SONIDO_ZOMBIE2);
    Sonido_SubeSiguiente("GAME/MALEHIT1.VAG", SONIDO_MALEHIT1);
    Sonido_SubeSiguiente("GAME/MALEHIT2.VAG", SONIDO_MALEHIT2);
    Sonido_SubeSiguiente("GAME/MONHIT1.VAG", SONIDO_MONHIT1);
    Sonido_SubeSiguiente("GAME/FTORCH1.VAG", SONIDO_FTORCH1);
    Sonido_SubeSiguiente("GAME/TORCH1.VAG", SONIDO_TORCH1);
    Sonido_SubeSiguiente("GAME/TORCH2.VAG", SONIDO_TORCH2);
    Sonido_SubeSiguiente("GAME/KAINHIT.VAG", SONIDO_KAINHIT);
    Sonido_SubeSiguiente("GAME/KAINHIT2.VAG", SONIDO_KAINHIT2);
    Sonido_SubeSiguiente("GAME/KAINHIT3.VAG", SONIDO_KAINHIT3);
    Sonido_SubeSiguiente("GAME/KLAUGH.VAG", SONIDO_KLAUGH);
    Sonido_SubeSiguiente("GAME/SNOR05.VAG", SONIDO_SNOR05);
    Sonido_SubeSiguiente("GAME/GROWL1.VAG", SONIDO_GROWL1);
    Sonido_SubeSiguiente("GAME/GROWL2.VAG", SONIDO_GROWL2);
    Sonido_SubeSiguiente("GAME/HOWL05.VAG", SONIDO_HOWL05);
    Sonido_SubeSiguiente("GAME/SKEY2.VAG", SONIDO_SKEY2);
}

/* 0x800535B4: como Sonido_CargaTodos, con los 11 efectos de GAME/SMALL.VAG, y al
 * final carga uno de los THNn.VAG (Sonido_CargaTrueno). */
void Sonido_CargaPocos(void)
{
    g_efectos_leido = 0;
    Sonido_ApagaTodo();
    Pill_CargaArchivo("GAME/SMALL.VAG", g_bufer_pixeles, 0);
    Sonido_SubeSiguiente("GAME/TORCH1.VAG", SONIDO_TORCH1);
    Sonido_SubeSiguiente("GAME/TORCH2.VAG", SONIDO_TORCH2);
    Sonido_SubeSiguiente("GAME/KAINHIT.VAG", SONIDO_KAINHIT);
    Sonido_SubeSiguiente("GAME/KAINHIT2.VAG", SONIDO_KAINHIT2);
    Sonido_SubeSiguiente("GAME/KAINHIT3.VAG", SONIDO_KAINHIT3);
    Sonido_SubeSiguiente("GAME/KLAUGH.VAG", SONIDO_KLAUGH);
    Sonido_SubeSiguiente("GAME/SNOR05.VAG", SONIDO_SNOR05);
    Sonido_SubeSiguiente("GAME/GROWL1.VAG", SONIDO_GROWL1);
    Sonido_SubeSiguiente("GAME/GROWL2.VAG", SONIDO_GROWL2);
    Sonido_SubeSiguiente("GAME/HOWL05.VAG", SONIDO_HOWL05);
    Sonido_SubeSiguiente("GAME/SKEY2.VAG", SONIDO_SKEY2);
    Sonido_CargaTrueno(1);
}

/* 0x80054054: carga el sonido GAME/INVnn.VAG numero n (Sonido_CargaSuelto) y lo hace
 * sonar con el volumen g_volumen_voz (Audio_EnciendeVoz). */
void Sonido_TocaInv(int n)
{
    unsigned char nombre[] = "GAME/INV00.VAG";
    int d;

    nombre[8] = n % 100 / 10 + '0';
    d = n % 10;
    nombre[9] = d + '0';
    Sonido_CargaSuelto(nombre);
    Audio_EnciendeVoz(g_volumen_voz, 0x400);
}

/* 0x80054160: detiene el audio que este sonando y pone la voz DESnn.FAG numero n. */
void Voz_PoneDes(int n)
{
    if (g_audio_activo != 0) {
        Audio_Detiene();
    }
    Audio_Empieza(n, AUDIO_FICHA);
}

/* 0x800541A4: toca al azar SONIDO_MALEHIT1 o SONIDO_MALEHIT2 (pitch 0x250) con el volumen segun la
 * distancia de (x, y) a g_kain. */
void Sonido_TocaGolpeGrave(int x, int y)
{
    long left, right;

    if (Sonido_CalculaVolumen(&left, &right, x, y)) {
        if (Azar_DeTabla() < 50) {
            Sonido_Toca(SONIDO_MALEHIT1, 0x250, left, right);
        } else {
            Sonido_Toca(SONIDO_MALEHIT2, 0x250, left, right);
        }
    }
}

/* 0x800543D8: toca al azar SONIDO_FHIT1 o SONIDO_FHIT2 (pitch 0x400) con el volumen segun la
 * distancia de (x, y) a g_kain. */
void Sonido_TocaGolpeMujer(int x, int y)
{
    long left, right;

    if (Sonido_CalculaVolumen(&left, &right, x, y)) {
        if (Azar_DeTabla() < 50) {
            Sonido_Toca(SONIDO_FHIT1, 0x400, left, right);
        } else {
            Sonido_Toca(SONIDO_FHIT2, 0x400, left, right);
        }
    }
}

/* 0x8005460C: toca al azar SONIDO_MALEHIT1 o SONIDO_MALEHIT2 (pitch 0x400) con el volumen segun la
 * distancia de (x, y) a g_kain. */
void Sonido_TocaGolpeHombre(int x, int y)
{
    long left, right;

    if (Sonido_CalculaVolumen(&left, &right, x, y)) {
        if (Azar_DeTabla() < 50) {
            Sonido_Toca(SONIDO_MALEHIT1, 0x400, left, right);
        } else {
            Sonido_Toca(SONIDO_MALEHIT2, 0x400, left, right);
        }
    }
}

/* 0x80054840: toca SONIDO_MALDEATH (pitch 0x400) en la voz siguiente, con el volumen segun la
 * distancia de (x, y) a g_kain (Sonido_CalculaVolumen); a un cuarto si esta hablando una voz. Si
 * esta demasiado lejos, no suena. */
void Sonido_TocaMaldeath(int x, int y)
{
    long left, right;

    if (Sonido_CalculaVolumen(&left, &right, x, y)) {
        Sonido_Toca(SONIDO_MALDEATH, 0x400, left, right);
    }
}

/* 0x800549A8: toca SONIDO_MDEATH (pitch 0x400) en la voz siguiente, con el volumen segun la
 * distancia de (x, y) a g_kain (Sonido_CalculaVolumen); a un cuarto si esta hablando una voz. Si
 * esta demasiado lejos, no suena. */
void Sonido_TocaMdeath(int x, int y)
{
    long left, right;

    if (Sonido_CalculaVolumen(&left, &right, x, y)) {
        Sonido_Toca(SONIDO_MDEATH, 0x400, left, right);
    }
}

/* 0x80054B10: toca SONIDO_DEMR (pitch 0x400) en la voz siguiente, con el volumen segun la distancia
 * de (x, y) a g_kain (Sonido_CalculaVolumen); a un cuarto si esta hablando una voz. Si esta
 * demasiado lejos, no suena. */
void Sonido_TocaDemr(int x, int y)
{
    long left, right;

    if (Sonido_CalculaVolumen(&left, &right, x, y)) {
        Sonido_Toca(SONIDO_DEMR, 0x400, left, right);
    }
}

/* 0x80054C78: toca SONIDO_SKEY2 (pitch 0x400) en la voz siguiente (g_voz_spu, de 0 a 16), a un
 * cuarto del volumen si esta hablando una voz (g_audio_tipo). */
void Sonido_TocaSkey(void)
{
    Sonido_Toca(SONIDO_SKEY2, 0x400, g_volumen_voz, g_volumen_voz);
}

/* 0x80054DBC: toca un sonido en la posicion del objeto o: segun la clase y el tipo toca
 * Sonido_TocaGolpeGrave, Sonido_TocaGolpeMujer, Sonido_TocaGolpeHombre o Sonido_TocaChoque (esta
 * ultima siempre con BANDERA_METAL). Con FORMA_LOBO, ademas Sonido_TocaGrunido. */
void Sonido_TocaGolpeObjeto(Objeto *o)
{
    if ((o->banderas & BANDERA_METAL) == 0) {
        switch (o->clase) {
        case CLASE_GENTE:
            switch (o->tipo) {
            case PERSONAJE_MUJER_GRANATE:
            case PERSONAJE_MUJER_TURQUESA:
                Sonido_TocaGolpeMujer(o->x, o->y);
                break;
            default:
                Sonido_TocaGolpeHombre(o->x, o->y);
                break;
            }
            break;
        case CLASE_NO_MUERTO:
        case 2:
        case 6:
            Sonido_TocaGolpeGrave(o->x, o->y);
            break;
        case CLASE_JEFE:
            switch (o->tipo) {
            case PERSONAJE_AZIMUTH:
            case PERSONAJE_ARIEL:
            case PERSONAJE_ZOMBI_GRIS:
            case PERSONAJE_DEJOULE:
                Sonido_TocaGolpeMujer(o->x, o->y);
                break;
            default:
                Sonido_TocaGolpeHombre(o->x, o->y);
                break;
            }
            break;
        case CLASE_GENTE_CIEGA:
            switch (o->tipo) {
            case PERSONAJE_MUJER_AMARILLA: case PERSONAJE_MUJER_AZUL: case PERSONAJE_MUJER_ROSA:
            case PERSONAJE_MUJER_VERDE: case PERSONAJE_MUJER_CUADROS:
            case PERSONAJE_PRESA_VERDE: case PERSONAJE_PRESA_VERDE2: case PERSONAJE_PRESA_VERDE3:
            case PERSONAJE_PRESA_AZUL: case PERSONAJE_PRESA_AZUL2: case PERSONAJE_PRESA_AZUL3:
                Sonido_TocaGolpeMujer(o->x, o->y);
                break;
            default:
                Sonido_TocaGolpeHombre(o->x, o->y);
                break;
            }
            break;
        case CLASE_TORCH:
            switch (o->tipo) {
            case PERSONAJE_PRESA_VERDE: case PERSONAJE_PRESA_VERDE2: case PERSONAJE_PRESA_VERDE3:
            case PERSONAJE_PRESA_AZUL: case PERSONAJE_PRESA_AZUL2: case PERSONAJE_PRESA_AZUL3:
                Sonido_TocaGolpeMujer(o->x, o->y);
                break;
            default:
                Sonido_TocaGolpeHombre(o->x, o->y);
                break;
            }
            break;
        case CLASE_METAL:
            Sonido_TocaChoque();
            break;
        }
    } else {
        Sonido_TocaChoque();
    }
    if (g_kain->forma == FORMA_LOBO) {
        Sonido_TocaGrunido();
    }
}

/* 0x80054F48: toca al azar (Azar_DeTabla, mitad y mitad) SONIDO_GROWL1 o SONIDO_GROWL2, con pitch
 * 0x400. */
void Sonido_TocaGrunido(void)
{
    int r;

    r = Azar_DeTabla();
    if (r < 50) {
        Sonido_Toca(SONIDO_GROWL1, 0x400, g_volumen_voz, g_volumen_voz);
    } else {
        Sonido_Toca(SONIDO_GROWL2, 0x400, g_volumen_voz, g_volumen_voz);
    }
}

/* 0x80055178: el golpe de Kain contra algo que no se rompe (la llaman Kain_GolpeaDelante y
 * Kain_GolpeaAlrededor si la casilla de al lado esta tapada): al azar SONIDO_SWORD2, SONIDO_SWORD3
 * o SONIDO_SWORD4, con pitch 0x500; con FORMA_MAZA, SONIDO_MACE, con pitch 0x300, y con FORMA_LOBO
 * llama a Sonido_TocaGrunido. */
void Sonido_TocaChoque(void)
{
    int n;
    int pitch = 0x500;

    if (g_kain->forma != FORMA_LOBO) {
        if (g_kain->forma != FORMA_MAZA) {
            n = Azar_Entre(SONIDO_SWORD2, SONIDO_SWORD4);
            Sonido_Toca(n, pitch, g_volumen_voz, g_volumen_voz);
        } else {
            Sonido_Toca(SONIDO_MACE, 0x300, g_volumen_voz, g_volumen_voz);
        }
    } else {
        Sonido_TocaGrunido();
    }
}

/* 0x800553F0: volumen de un sonido en (x, y) segun su distancia a g_kain.
 * Baja g_volumen_distancia por cada unidad de distancia (|dx| + |dy|). Si llega a 0,
 * devuelve 0. Si no, el canal del lado contrario se divide entre 2 elevado a
 * la distancia en x. Deja los volumenes en *left y *right y devuelve 1. Es
 * inline: las funciones que vienen detras la llevan dentro. */
inline int Sonido_CalculaVolumen(long *left, long *right, int x, int y)
{
    int d;
    int dx;
    int vol;

    d = abs(x - g_kain->x) + abs(y - g_kain->y);
    dx = g_kain->x - x;
    vol = g_volumen_voz - d * g_volumen_distancia;
    if (vol <= 0) {
        return 0;
    }
    if (dx == 0) {
        *left = vol;
        *right = vol;
    } else if (dx > 0) {
        *left = vol;
        *right = vol >> abs(dx);
    } else {
        *right = vol;
        *left = vol >> abs(dx);
    }
    return 1;
}

/* 0x800554B0: como Sonido_TocaSnor, pero el efecto depende de obj->tipo: de
 * 0x6B a 0x70, el 36; si no, al azar el 37 o el 38 (pitch 0x400). */
void Sonido_TocaTorch(Objeto *obj)
{
    long left, right;

    if (Azar_DeTabla() < 30 && obj->estado < OBJETO_CAE
        && Sonido_CalculaVolumen(&left, &right, obj->x, obj->y)) {
        if (obj->tipo >= PERSONAJE_PRESA_VERDE && obj->tipo <= PERSONAJE_PRESA_AZUL3) {
            Sonido_Toca(SONIDO_FTORCH1, 0x400, left, right);
        } else if (Azar_DeTabla() < 50) {
            Sonido_Toca(SONIDO_TORCH1, 0x400, left, right);
        } else {
            Sonido_Toca(SONIDO_TORCH2, 0x400, left, right);
        }
    }
}

/* 0x80055884: con probabilidad 30 de 100 (Azar_DeTabla), si obj->estado es menor que OBJETO_CAE,
 * toca SONIDO_SNOR05 (pitch 0x200) donde esta obj, con el volumen segun su distancia a g_kain. */
void Sonido_TocaSnor(Objeto *obj)
{
    long left, right;

    if (Azar_DeTabla() < 30 && obj->estado < OBJETO_CAE
        && Sonido_CalculaVolumen(&left, &right, obj->x, obj->y)) {
        Sonido_Toca(SONIDO_SNOR05, 0x200, left, right);
    }
}

/* 0x80055AC0: toca un sonido en la posicion del objeto o: segun la clase y el
 * tipo toca Sonido_TocaGolpeMujer, Sonido_TocaGolpeHombre, Sonido_TocaMaldeath,
 * Sonido_TocaMdeath o Sonido_TocaDemr. Las clases son las de
 * Sonido_TocaGolpeObjeto. */
void Sonido_TocaMuerteObjeto(Objeto *o)
{
    switch (o->clase) {
    case CLASE_GENTE:
        switch (o->tipo) {
        case PERSONAJE_MUJER_GRANATE:
        case PERSONAJE_MUJER_TURQUESA:
            Sonido_TocaGolpeMujer(o->x, o->y);
            break;
        default:
            Sonido_TocaMaldeath(o->x, o->y);
            break;
        }
        break;
    case CLASE_NO_MUERTO:
        Sonido_TocaMdeath(o->x, o->y);
        break;
    case 2:
    case 6:
        Sonido_TocaDemr(o->x, o->y);
        break;
    case CLASE_JEFE:
        switch (o->tipo) {
        case PERSONAJE_AZIMUTH:
        case PERSONAJE_ARIEL:
        case PERSONAJE_ZOMBI_GRIS:
        case PERSONAJE_DEJOULE:
            Sonido_TocaGolpeMujer(o->x, o->y);
            break;
        default:
            Sonido_TocaGolpeHombre(o->x, o->y);
            break;
        }
        break;
    case CLASE_GENTE_CIEGA:
        switch (o->tipo) {
        case PERSONAJE_MUJER_AMARILLA: case PERSONAJE_MUJER_AZUL: case PERSONAJE_MUJER_ROSA:
        case PERSONAJE_MUJER_VERDE: case PERSONAJE_MUJER_CUADROS:
        case PERSONAJE_PRESA_VERDE: case PERSONAJE_PRESA_VERDE2: case PERSONAJE_PRESA_VERDE3:
        case PERSONAJE_PRESA_AZUL: case PERSONAJE_PRESA_AZUL2: case PERSONAJE_PRESA_AZUL3:
            Sonido_TocaGolpeMujer(o->x, o->y);
            break;
        default:
            Sonido_TocaMaldeath(o->x, o->y);
            break;
        }
        break;
    case CLASE_TORCH:
        switch (o->tipo) {
        case PERSONAJE_PRESA_VERDE: case PERSONAJE_PRESA_VERDE2: case PERSONAJE_PRESA_VERDE3:
        case PERSONAJE_PRESA_AZUL: case PERSONAJE_PRESA_AZUL2: case PERSONAJE_PRESA_AZUL3:
            Sonido_TocaGolpeMujer(o->x, o->y);
            break;
        default:
            Sonido_TocaMaldeath(o->x, o->y);
            break;
        }
        break;
    }
}

/* 0x80055C2C: toca el efecto de sonido n con ese pitch en (x, y): el volumen
 * depende de la distancia a Kain (Sonido_CalculaVolumen) y lejos no suena. */
void Sonido_TocaEn(int n, int pitch, int x, int y)
{
    long left, right;

    if (Sonido_CalculaVolumen(&left, &right, x, y)) {
        Sonido_Toca(n, pitch, left, right);
    }
}

/* 0x80055E3C: toca el efecto de sonido n con ese pitch en la voz siguiente
 * (Sonido_Toca), con el volumen de las voces. */
void Sonido_TocaPitch(int n, int pitch)
{
    Sonido_Toca(n, pitch, g_volumen_voz, g_volumen_voz);
}

/* 0x80055F84: toca SONIDO_BATS (pitch 0x400) en la voz siguiente (g_voz_spu, de 0 a 16), a un
 * cuarto del volumen si esta hablando una voz (g_audio_tipo). */
void Sonido_TocaBats(void)
{
    Sonido_Toca(SONIDO_BATS, 0x400, g_volumen_voz, g_volumen_voz);
}

/* 0x800560C8: efecto de sonido y luz del objeto o, segun su tipo: el perro, los dos monjes y el de
 * la antorcha (y PERSONAJE_DEMONIO_VERDE si a1 no es 0) tocan al azar SONIDO_FLAMESW o
 * SONIDO_FLAMESW2 e iluminan de naranja las 5 x 5 casillas de alrededor (Luz_Ilumina; el demonio
 * no); William toca SONIDO_SOUL e ilumina de azul claro; los demas, SONIDO_SWING. Lejos de Kain no
 * hace nada. */
void Sonido_TocaArmaObjeto(Objeto *o, int a1)
{
    long left, right;

    if (Sonido_CalculaVolumen(&left, &right, o->x, o->y)) {
        if (o->tipo == PERSONAJE_PERRO_FUEGO || o->tipo == PERSONAJE_MONJE_NEGRO
               || o->tipo == PERSONAJE_MONJE_GRIS || o->tipo == PERSONAJE_BRUTO_ANTORCHA
            || (o->tipo == PERSONAJE_DEMONIO_VERDE && a1 != 0)) {
            if (Azar_DeTabla() < 50) {
                Sonido_Toca(SONIDO_FLAMESW, 0x800, left, right);
            } else {
                Sonido_Toca(SONIDO_FLAMESW2, 0x800, left, right);
            }
            if (o->tipo != PERSONAJE_DEMONIO_VERDE) {
                Luz_Ilumina(5, 5, o->x - 2, o->y - 2, 0x1F, 0xF, 6, ALUMBRA_CUADRO, 0);
            }
        } else if (o->tipo == PERSONAJE_WILLIAM) {
            Sonido_Toca(SONIDO_SOUL, 0x600, g_volumen_voz, g_volumen_voz);
            Luz_Ilumina(5, 5, o->x - 2, o->y - 2, 0, 0x1F, 0x1F, ALUMBRA_CUADRO, 0);
        } else {
            Sonido_Toca(SONIDO_SWING, 0x400, left, right);
        }
    }
}

/* 0x8005667C: si t es de los que llevan fuego (Sonido_TocaArmaObjeto), toca al azar SONIDO_FLAMESW
 * o SONIDO_FLAMESW2 (pitch 0x800) y llama a Luz_Ilumina cerca de g_kain (la comprobacion de
 * PERSONAJE_DEMONIO_VERDE sobra, pero esta en el original); si no, toca SONIDO_SWING (pitch
 * 0x400). */
void Sonido_TocaArmaTipo(int t)
{
    if (t == PERSONAJE_PERRO_FUEGO || t == PERSONAJE_MONJE_NEGRO || t == PERSONAJE_MONJE_GRIS
           || t == PERSONAJE_BRUTO_ANTORCHA) {
        if (Azar_DeTabla() < 50) {
            Sonido_Toca(SONIDO_FLAMESW, 0x800, g_volumen_voz, g_volumen_voz);
        } else {
            Sonido_Toca(SONIDO_FLAMESW2, 0x800, g_volumen_voz, g_volumen_voz);
        }
        if (t != PERSONAJE_DEMONIO_VERDE) {
            Luz_Ilumina(5, 5, g_kain->x - 2, g_kain->y - 2, 0x1F, 0xF, 6, ALUMBRA_CUADRO, 0);
        }
    } else {
        Sonido_Toca(SONIDO_SWING, 0x400, g_volumen_voz, g_volumen_voz);
    }
}

/* 0x80056A3C: efecto de sonido segun g_kain->forma: 10, Sonido_TocaArmaTipo;
 * 4 (con energia), el 19 (pitch 0x600); 3, al azar el 9 o el 10 (pitch
 * 0x800); 2, el 21 (pitch 0x500); otro, el 21 (pitch 0x400). */
void Sonido_TocaArmaKain(void)
{
    if (g_kain->forma == FORMA_POSEIDO) {
        Sonido_TocaArmaTipo(g_cuerpo_tipo);
    } else if (g_kain->forma == FORMA_ESPADA_ALMAS && g_kain->energia != 0) {
        Sonido_Toca(SONIDO_SOUL, 0x600, g_volumen_voz, g_volumen_voz);
    } else if (g_kain->forma == FORMA_ESPADA_FUEGO) {
        if (Azar_DeTabla() < 50) {
            Sonido_Toca(SONIDO_FLAMESW, 0x800, g_volumen_voz, g_volumen_voz);
        } else {
            Sonido_Toca(SONIDO_FLAMESW2, 0x800, g_volumen_voz, g_volumen_voz);
        }
    } else if (g_kain->forma == FORMA_HACHA) {
        Sonido_Toca(SONIDO_SWING, 0x500, g_volumen_voz, g_volumen_voz);
    } else {
        Sonido_Toca(SONIDO_SWING, 0x400, g_volumen_voz, g_volumen_voz);
    }
}

/* 0x80056EE4: toca al azar (Azar_DeTabla, mitad y mitad) SONIDO_FLAMESW o SONIDO_FLAMESW2, con
 * pitch 0x800. */
void Sonido_TocaLlama(void)
{
    if (Azar_DeTabla() < 50) {
        Sonido_Toca(SONIDO_FLAMESW, 0x800, g_volumen_voz, g_volumen_voz);
    } else {
        Sonido_Toca(SONIDO_FLAMESW2, 0x800, g_volumen_voz, g_volumen_voz);
    }
}

/* 0x80057114: toca SONIDO_FLAY (pitch 0x400) con el volumen segun la distancia de (x, y) a g_kain.
 * Si esta demasiado lejos, no suena. */
void Sonido_TocaFlay(int x, int y)
{
    long left, right;

    if (Sonido_CalculaVolumen(&left, &right, x, y)) {
        Sonido_Toca(SONIDO_FLAY, 0x400, left, right);
    }
}

/* 0x8005731C: toca al azar (Azar_DeTabla, mitad y mitad) SONIDO_VAE o SONIDO_KLAUGH, con pitch
 * 0x400. */
void Sonido_TocaVictoria(void)
{
    if (Azar_DeTabla() < 50) {
        Sonido_Toca(SONIDO_VAE, 0x400, g_volumen_voz, g_volumen_voz);
    } else {
        Sonido_Toca(SONIDO_KLAUGH, 0x400, g_volumen_voz, g_volumen_voz);
    }
}

/* 0x8005754C: toca SONIDO_EXPLODE (pitch 0x900) en la posicion de e. */
void Sonido_TocaExplosion(Efecto *o)
{
    long left, right;

    if (Sonido_CalculaVolumen(&left, &right, o->px >> 21, o->py >> 21)) {
        Sonido_Toca(SONIDO_EXPLODE, 0x900, left, right);
    }
}

/* 0x80057764: toca SONIDO_FLAY en la posicion de e si su tipo es PROYECTIL_BLDGOUT, ENERBOLT, FLAY,
 * IMPLODE o PUTRESCE; el pitch es 0x400 (0x450 con el 7). */
void Sonido_TocaFlayEfecto(Efecto *e)
{
    long left, right;

    if (Sonido_CalculaVolumen(&left, &right, e->px >> 21, e->py >> 21)) {
        switch (e->tipo) {
        case PROYECTIL_PUTRESCE:
            Sonido_Toca(SONIDO_FLAY, 0x400, left, right);
            break;
        case PROYECTIL_FLAY:
            Sonido_Toca(SONIDO_FLAY, 0x450, left, right);
            break;
        case PROYECTIL_ENERBOLT:
            Sonido_Toca(SONIDO_FLAY, 0x400, left, right);
            break;
        case PROYECTIL_IMPLODE:
            Sonido_Toca(SONIDO_FLAY, 0x400, left, right);
            break;
        case PROYECTIL_BLDGOUT:
            Sonido_Toca(SONIDO_FLAY, 0x400, left, right);
            break;
        }
    }
}

/* 0x80057BF4: segun tipo (RECOGIDA_): si da vida, nada; RECOGIDA_ENERGIA_MAX, SONIDO_PYRAMID (pitch
 * 0x400); otro, SONIDO_CHOIR2 (pitch 0x980). */
void Sonido_TocaRecogida(unsigned char tipo)
{
    switch (tipo) {
    case RECOGIDA_VIDA_10:
    case RECOGIDA_VIDA_20:
    case RECOGIDA_VIDA_30:
        break;
    case RECOGIDA_ENERGIA_MAX:
        Sonido_Toca(SONIDO_PYRAMID, 0x400, g_volumen_voz, g_volumen_voz);
        break;
    default:
        Sonido_Toca(SONIDO_CHOIR2, 0x980, g_volumen_voz, g_volumen_voz);
        break;
    }
}

/* 0x80057E3C: toca SONIDO_ZOMBIE2 (pitch 0x200) con el volumen segun la distancia de (x, y) a
 * g_kain. Si esta demasiado lejos, no suena. */
void Sonido_TocaZombie(int x, int y)
{
    long left, right;

    if (Sonido_CalculaVolumen(&left, &right, x, y)) {
        Sonido_Toca(SONIDO_ZOMBIE2, 0x200, left, right);
    }
}

/* 0x80058044: toca SONIDO_SUCK (pitch 0x950) en la voz siguiente (g_voz_spu, de 0 a 16), a un
 * cuarto del volumen si esta hablando una voz (g_audio_tipo). */
void Sonido_TocaSuck(void)
{
    Sonido_Toca(SONIDO_SUCK, 0x950, g_volumen_voz, g_volumen_voz);
}

/* 0x80058188: toca SONIDO_TRUENO (pitch 0x400) a 1/4 del volumen si g_mapa.interior no es 0, o
 * entero si es 0. */
void Sonido_TocaTrueno(void)
{
    if (g_mapa.interior) {
        Sonido_Toca(SONIDO_TRUENO, 0x400, g_volumen_voz >> 2, g_volumen_voz >> 2);
    } else {
        Sonido_Toca(SONIDO_TRUENO, 0x400, g_volumen_voz, g_volumen_voz);
    }
}

/* 0x800583B4: toca SONIDO_TRUENO (pitch 0x200) a 1/16 del volumen si g_mapa.interior no es 0, o a
 * 1/4 si es 0. */
void Sonido_TocaTruenoLejano(void)
{
    if (g_mapa.interior) {
        Sonido_Toca(SONIDO_TRUENO, 0x200, g_volumen_voz >> 4, g_volumen_voz >> 4);
    } else {
        Sonido_Toca(SONIDO_TRUENO, 0x200, g_volumen_voz >> 2, g_volumen_voz >> 2);
    }
}

/* 0x80058590: toca SONIDO_HEARTB (pitch 0x200) con el volumen segun la distancia de (x, y) a
 * g_kain. Si esta demasiado lejos, no suena. */
void Sonido_TocaLatidoEn(int x, int y)
{
    long left, right;

    if (Sonido_CalculaVolumen(&left, &right, x, y)) {
        Sonido_Toca(SONIDO_HEARTB, 0x200, left, right);
    }
}

/* 0x80058798: toca SONIDO_HEARTB (pitch 0x250) en la voz siguiente (g_voz_spu, de 0 a 16), a un
 * cuarto del volumen si esta hablando una voz (g_audio_tipo). */
void Sonido_TocaLatido(void)
{
    Sonido_Toca(SONIDO_HEARTB, 0x250, g_volumen_voz, g_volumen_voz);
}

/* 0x800588DC: toca SONIDO_HEARTB con un pitch que sube cuando g_kain->vida baja de 30: 0x200 + (30
 * - vida) / 5 * 37. */
void Sonido_TocaLatidoKain(void)
{
    Sonido_Toca(SONIDO_HEARTB, (30 - g_kain->vida) / 5 * 37 + 0x200, g_volumen_voz, g_volumen_voz);
}

/* 0x80058A64: toca SONIDO_MISSILE (pitch 0x400) con el volumen segun la distancia de (x, y) a
 * g_kain. Si esta demasiado lejos, no suena. */
void Sonido_TocaMissile(int x, int y)
{
    long left, right;

    if (Sonido_CalculaVolumen(&left, &right, x, y)) {
        Sonido_Toca(SONIDO_MISSILE, 0x400, left, right);
    }
}

/* 0x80058C6C: toca SONIDO_CLICK (pitch 0x400) en la voz siguiente (g_voz_spu, de 0 a 16), a un
 * cuarto del volumen si esta hablando una voz (g_audio_tipo). */
void Sonido_TocaClic(void)
{
    Sonido_Toca(SONIDO_CLICK, 0x400, g_volumen_voz, g_volumen_voz);
}

/* 0x80058DB0: toca SONIDO_UNLOCK (pitch 0x500) en la voz siguiente (Sonido_Toca), con el volumen de
 * las voces. */
void Sonido_TocaUnlock(void)
{
    Sonido_Toca(SONIDO_UNLOCK, 0x500, g_volumen_voz, g_volumen_voz);
}

/* 0x80058EF4: con FORMA_LOBO llama a Sonido_TocaGrunido; si no, toca SONIDO_KAINHIT + Azar_Entre(0,
 * 2) en la voz siguiente, a un cuarto del volumen si esta hablando una voz (g_audio_tipo). */
void Sonido_TocaHeridaKain(void)
{
    if (g_kain->forma == FORMA_LOBO) {
        Sonido_TocaGrunido();
        return;
    }
    Sonido_Toca(SONIDO_KAINHIT + Azar_Entre(0, 2), 0x400, g_volumen_voz, g_volumen_voz);
}

/* 0x80059064: prepara la SPU: la inicia, reserva el bufer del audio en
 * streaming (0xD000 bytes, en dos mitades) y otro bloque de 0x70000 bytes, y
 * pone el volumen general al maximo. */
void Sonido_PreparaSpu(void)
{
    SpuCommonAttr attr;

    SpuInit();
    SpuInitMalloc(3, g_spu_reparto);
    SpuSetTransferMode(SPU_TRANSFER_BY_DMA);
    g_spu_audio = SpuMalloc(0xD000);
    g_spu_efectos = SpuMalloc(0x70000);
    attr.mask = SPU_COMMON_MVOLL | SPU_COMMON_MVOLR;
    attr.mvol.left = 0x3FFF;
    attr.mvol.right = 0x3FFF;
    g_spu_audio2 = g_spu_audio + 0x6800;
    SpuSetCommonAttr(&attr);
    Audio_PoneVolumen(0x3FFF, 0x3FFF);
    g_volumen_distancia = 0x3FF;
}

/* 0x800590F4: cierra la SPU. */
void Sonido_CierraSpu(void)
{
    SpuQuit();
}

/* 0x80059114: como Audio_PreparaVoz, pero con un solo volumen (sin el cuarto
 * argumento): prepara la voz 21 de la SPU con ese pitch y volumen. */
void Audio_PreparaVozUnVolumen(int unused, int pitch, int volume)
{
    SpuVoiceAttr attr;

    attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH | SPU_VOICE_WDSA
              | SPU_VOICE_ADSR_AMODE | SPU_VOICE_ADSR_SMODE | SPU_VOICE_ADSR_RMODE
              | SPU_VOICE_ADSR_AR | SPU_VOICE_ADSR_DR | SPU_VOICE_ADSR_SR
              | SPU_VOICE_ADSR_RR | SPU_VOICE_ADSR_SL;
    attr.voice = SPU_21CH;
    attr.a_mode = SPU_VOICE_LINEARIncN;
    attr.s_mode = SPU_VOICE_LINEARIncN;
    attr.r_mode = SPU_VOICE_LINEARDecN;
    attr.volume.left = volume;
    attr.volume.right = volume;
    attr.pitch = pitch;
    attr.ar = 0;
    attr.dr = 0;
    attr.sr = 0;
    attr.rr = 0;
    attr.sl = 0xF;
    attr.addr = g_spu_audio;
    SpuSetVoiceAttr(&attr);
}

/* 0x80059184: prepara la voz 21 de la SPU para el audio en streaming (canciones
 * SONGxx.VAG y voces AV/DES; ver docs/AUDIO.md). pitch: 0x800 = 22050 Hz,
 * 0x400 = 11025 Hz. a0 no se usa. Los llamadores pasan volumen izquierdo y
 * derecho, pero el original usa el izquierdo para los dos canales. */
void Audio_PreparaVoz(int unused, int pitch, int volume, int volume_right)
{
    SpuVoiceAttr attr;

    attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH | SPU_VOICE_WDSA
              | SPU_VOICE_ADSR_AMODE | SPU_VOICE_ADSR_SMODE | SPU_VOICE_ADSR_RMODE
              | SPU_VOICE_ADSR_AR | SPU_VOICE_ADSR_DR | SPU_VOICE_ADSR_SR
              | SPU_VOICE_ADSR_RR | SPU_VOICE_ADSR_SL;
    attr.voice = SPU_21CH;
    attr.a_mode = SPU_VOICE_LINEARIncN;
    attr.s_mode = SPU_VOICE_LINEARIncN;
    attr.r_mode = SPU_VOICE_LINEARDecN;
    attr.volume.left = volume;
    attr.volume.right = volume;
    attr.pitch = pitch;
    attr.ar = 0;
    attr.dr = 0;
    attr.sr = 0;
    attr.rr = 0;
    attr.sl = 0xF;
    attr.addr = g_spu_audio;
    SpuSetVoiceAttr(&attr);
}

/* 0x800591F4: carga el sonido name de PILL.BIG en g_bufer_trabajo, marca su ultimo
 * bloque ADPCM como final (flags 7), le pone detras un bloque de silencio que
 * tambien termina y lo copia a la SPU en g_spu_audio (sin la cabecera de 0x30
 * bytes). */
void Sonido_CargaSuelto(char *name)
{
    unsigned char fin[16] = { 0, 7 };
    unsigned long size;

    Pill_CargaArchivo(name, g_bufer_trabajo, 0);
    g_bufer_trabajo[g_pill_tamano - 15] |= 7;
    memcpy(&g_bufer_trabajo[g_pill_tamano], fin, 16);
    size = g_pill_tamano - 0x20;
    Sonido_CopiaASpu(g_spu_audio, g_bufer_trabajo + 0x30, size);
}

/* 0x80059314: como Audio_PreparaVoz, pero ademas apaga la voz 21 antes de
 * prepararla y la enciende despues: empieza a sonar el audio en streaming. */
void Audio_EnciendeVoz(int volume, int pitch)
{
    SpuVoiceAttr attr;

    SpuSetKey(SPU_OFF, SPU_21CH);
    attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH | SPU_VOICE_WDSA
              | SPU_VOICE_ADSR_AMODE | SPU_VOICE_ADSR_SMODE | SPU_VOICE_ADSR_RMODE
              | SPU_VOICE_ADSR_AR | SPU_VOICE_ADSR_DR | SPU_VOICE_ADSR_SR
              | SPU_VOICE_ADSR_RR | SPU_VOICE_ADSR_SL;
    attr.voice = SPU_21CH;
    attr.a_mode = SPU_VOICE_LINEARIncN;
    attr.s_mode = SPU_VOICE_LINEARIncN;
    attr.r_mode = SPU_VOICE_LINEARDecN;
    attr.volume.left = volume;
    attr.volume.right = volume;
    attr.pitch = pitch;
    attr.ar = 0;
    attr.dr = 0;
    attr.sr = 0;
    attr.rr = 0;
    attr.sl = 0xF;
    attr.addr = g_spu_audio;
    SpuSetVoiceAttr(&attr);
    SpuSetKey(SPU_ON, attr.voice);
}
