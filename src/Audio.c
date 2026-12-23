/* 0x8005AC3C-0x8005B924: el audio en streaming: canciones y voces (docs/AUDIO.md). */
#include "funciones.h"

long D_800A807C = 0; /* no la usa nadie */
long D_800A8080 = 0; /* no la usa nadie */
long D_800A8084 = 0; /* no la usa nadie */
long g_audio_estado = 0; /* como estaba la voz 21 de la SPU al hacer la pausa. Nadie lo lee */

/* 0x8005AC3C: pone en marcha un audio en streaming (docs/AUDIO.md). Con AUDIO_MUSICA es la cancion
 * n (SONGnn.VAG, 22050 Hz); con 1, la voz AVnnnn.FAG, y con otro, la voz DESnn.FAG (11025 Hz las
 * dos). Escribe el numero en el nombre, busca el archivo en el indice de PILL.BIG
 * (Pill_BuscaArchivo), apaga la voz 21 de la SPU y deja el estado listo para Audio_Rellena.
 * Devuelve siempre 1. ruta no se usa. */
int Audio_Empieza(int n, int tipo)
{
    char ruta[80] = "GAME/";
    char *musica = "SONG00.VAG";
    char *voz = "AV0000.FAG";
    char *des = "DES00.FAG";
    unsigned char antes;
    int mil;
    int cien;
    int diez;
    int uno;

    antes = g_carga_animada;
    g_carga_animada = 0;
    if (tipo == AUDIO_MUSICA) {
        g_audio_tipo = AUDIO_MUSICA;
        diez = n % 100 / 10;
        uno = n % 10;
        musica[4] = diez + '0';
        musica[5] = uno + '0';
        Audio_PreparaVoz(0, 0x800, g_volumen_musica, g_volumen_musica);
        g_audio_archivo = Pill_BuscaArchivo(musica);
        g_cancion = n;
        g_voz_en_marcha = 0;
    } else {
        g_voz_en_marcha = n;
        mil = n % 10000 / 1000;
        cien = n % 1000 / 100;
        diez = n % 100 / 10;
        uno = n % 10;
        if (tipo == AUDIO_VOZ) {
            voz[2] = mil + '0';
            voz[3] = cien + '0';
            voz[4] = diez + '0';
            voz[5] = uno + '0';
            strcat(ruta, voz);
            g_audio_archivo = Pill_BuscaArchivo(voz);
        } else {
            des[3] = diez + '0';
            des[4] = uno + '0';
            strcat(ruta, des);
            g_audio_archivo = Pill_BuscaArchivo(des);
        }
        g_audio_tipo = tipo;
        Audio_PreparaVoz(0, 0x400, g_volumen_voz, g_volumen_voz);
    }
    g_audio_leido = 0;
    g_audio_espera = 0;
    g_audio_empezando = 1;
    g_audio_alterna = 1;
    g_audio_mitad = 0;
    g_audio_pide = 1;
    g_audio_paso = 0;
    g_audio_queda = g_audio_tamano = g_pill_tamano;
    SpuSetKey(SPU_OFF, SPU_21CH);
    SpuSetIRQ(SPU_OFF);
    g_audio_carga = 1;
    g_audio_activo = 1;
    g_audio_terminado = 0;
    g_audio_parado = 0;
    g_carga_animada = antes;
    return 1;
}

/* 0x8005B024: corta el audio en streaming (si no estaba ya cortado,
 * g_audio_parado). Si queda lectura pendiente (g_audio_tipo) espera hasta 3600
 * cuadros llamando a Audio_Rellena; si termina a tiempo no hace nada mas. Si
 * no, apaga la voz 21 y la interrupcion de la SPU. Devuelve 1. */
int Audio_Pausa(void)
{
    int n;

    n = 0;
    if (g_audio_parado == 0) {
        if (g_audio_tipo != AUDIO_MUSICA) {
            do {
                Audio_Rellena();
                n++;
                VSync(0);
            } while (g_audio_tipo != AUDIO_MUSICA && n < 3600);
            if (n < 3600 && g_audio_tipo == AUDIO_MUSICA) {
                return 1;
            }
            SpuSetKey(SPU_OFF, SPU_21CH);
            SpuSetIRQ(SPU_OFF);
            SpuSetKey(SPU_OFF, SPU_21CH);
        } else {
            Pill_LiberaPrimera(g_audio_peticion);
            SpuSetKey(SPU_OFF, SPU_21CH);
            SpuSetIRQ(SPU_OFF);
            SpuSetKey(SPU_OFF, SPU_21CH);
            g_audio_estado = SpuGetKeyStatus(SPU_21CH);
        }
        g_audio_carga = 0;
        g_audio_paso = 0;
        g_audio_pide = 0;
        g_audio_parado = 1;
    }
    return 1;
}

/* 0x8005B130: si no estaba parado, para el audio en streaming:
 * apaga la voz 21 de la SPU y su interrupcion. Devuelve 1. */
int Audio_Calla(void)
{
    if (g_audio_parado == 0) {
        SpuSetKey(SPU_OFF, SPU_21CH);
        SpuSetIRQ(SPU_OFF);
        g_audio_carga = 0;
        g_audio_paso = 0;
        g_audio_pide = 0;
        g_audio_parado = 1;
    }
    return 1;
}

/* 0x8005B190: si hay voces en la cola (g_voces, de g_voces_primera a
 * g_voces_ultima) y no hay lectura pendiente, empieza la siguiente con
 * Audio_Empieza (AUDIO_FICHA si su numero es VOZ_FICHA o mas, AUDIO_VOZ si no). Si no, y
 * el audio estaba cortado (g_audio_parado), lo reanuda: con g_audio_queda por
 * encima de 0xCFFF reinicia las variables del streaming; si no, espera 60
 * cuadros (g_audio_pausa). Devuelve 1. */
int Audio_Reanuda(void)
{
    unsigned int v;

    if (g_voces_primera != g_voces_ultima && g_audio_tipo == AUDIO_MUSICA) {
        v = g_voces[g_voces_primera];
        g_apaga_volumen = 0;
        g_apaga_paso = 0;
        if (v >= VOZ_FICHA) {
            Audio_Empieza(v - VOZ_FICHA, AUDIO_FICHA);
            return 1;
        }
        Audio_Empieza(v, AUDIO_VOZ);
        return 1;
    }
    if (g_audio_parado != 0) {
        g_audio_parado = 0;
        if (g_audio_queda <= 0xCFFF) {
            g_audio_pausa = 60;
            g_audio_terminado = 1;
        } else {
            g_audio_empezando = 1;
            g_audio_alterna = 1;
            g_audio_mitad = 0;
            g_audio_pide = 1;
            g_audio_paso = 0;
            g_audio_carga = 1;
        }
    }
    return 1;
}

/* 0x8005B2A0: pone el volumen (izquierdo y derecho) de la voz 21 de la SPU, la
 * del audio en streaming. Devuelve 1. */
int Audio_PoneVolumen(int left, int right)
{
    SpuVoiceAttr attr;

    attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
    attr.voice = SPU_21CH;
    attr.volume.left = left;
    attr.volume.right = right;
    SpuSetVoiceAttr(&attr);
    return 1;
}

/* 0x8005B2DC: aviso de la SPU (SpuSetIRQCallback) cuando el audio que se lee del CD
 * pasa por la marca que Audio_Rellena pone en cada mitad del bufer: si queda algo
 * por leer, pide que se rellene la otra (g_audio_pide); si no, y es una cancion,
 * apaga la voz 21 y la da por terminada. */
int Audio_AvisoSpu(void)
{
    SpuSetIRQ(SPU_OFF);
    if (g_audio_queda > 0) {
        g_audio_pide = 1;
    } else if (g_audio_terminado == 0 && g_audio_tipo == AUDIO_MUSICA) {
        SpuSetKey(SPU_OFF, SPU_21CH);
        g_audio_terminado = 1;
        g_audio_pausa = 30;
    }
    SpuSetIRQ(SPU_ON);
    return 0;
}

/* 0x8005B374: calcula g_apaga_paso = volumen de la musica / (n x 60) x 7 (minimo 2)
 * y g_apaga_volumen = volumen de la musica (minimo 1). Devuelve 1. a0 y a1 no se usan. */
int Audio_Desvanece(int a0, int a1, int n)
{
    int v;

    g_apaga_paso = g_volumen_musica / (n * 60) * 7;
    if (g_apaga_paso < 2) {
        g_apaga_paso = 2;
    }
    v = g_volumen_musica;
    if (v <= 0) {
        v = 1;
    }
    g_apaga_volumen = v;
    return 1;
}

/* 0x8005B3FC: prepara el audio en streaming: guarda las direcciones del bufer,
 * instala Audio_AvisoSpu como interrupcion de la SPU y prepara la voz 21 a
 * 22050 Hz con el volumen de la musica. */
void Audio_Prepara(void)
{
    g_audio_bufer = g_audio_trozo;
    g_audio_spu = g_spu_audio;
    g_audio_spu2 = g_spu_audio2;
    SpuSetIRQCallback((SpuIRQCallbackProc)Audio_AvisoSpu);
    Audio_PreparaVoz(0, 0x800, g_volumen_musica, g_volumen_musica);
}

/* 0x8005B46C: sigue con el audio en streaming (Audio_Atiende la llama en cada
 * vuelta). Mientras hay que rellenar medio bufer de la SPU (g_audio_pide),
 * g_audio_paso dice por donde va: 0 pide 13 sectores (0x6800 bytes) de PILL.BIG;
 * 1 espera la lectura y marca en los datos el principio del bucle (primer
 * bloque de la primera mitad) o su final (ultimo de la segunda); 2 y 3 los
 * suben a la mitad g_audio_mitad del bufer; 4 y 5 esperan; 6 pone la interrupcion
 * de la SPU en la mitad recien subida, cambia de mitad y, con las dos llenas,
 * empieza a sonar la voz 21 (g_audio_empezando). Sin nada que rellenar, cuando se
 * acaban los datos y la voz calla, pasa a la siguiente de la cola g_voces y
 * espera 60 cuadros. */
void Audio_Rellena(void)
{
    SpuVoiceAttr attr;
    int vol;

    if (g_audio_carga != 0) {
        if (g_audio_pide != 0) {
            switch (g_audio_paso) {
            case 0:
                g_audio_peticion = Pill_PideLectura(g_audio_archivo + g_audio_leido, (unsigned char *)g_audio_bufer,
                                                    13, 0);
                g_audio_paso = 1;
                break;
            case 1:
                if (Pill_HaTerminado(g_audio_peticion) != 0) {
                    if (g_audio_mitad == 0) {
                        ((unsigned char *)g_audio_bufer)[1] |= 4;
                    } else if (g_audio_queda >= 0) {
                        ((unsigned char *)g_audio_bufer)[0x67F1] |= 1;
                    }
                    g_audio_paso = 2;
                }
                break;
            case 2:
                if (SpuIsTransferCompleted(SPU_TRANSFER_PEEK) != 0) {
                    SpuSetIRQ(SPU_OFF);
                    SpuSetTransferStartAddr(g_audio_mitad * 0x6800 + g_audio_spu);
                    func_8007D47C((unsigned char *)g_audio_bufer, 0x6800);
                    g_audio_espera = 1;
                    g_audio_paso = 3;
                }
                break;
            case 3:
                if (SpuIsTransferCompleted(SPU_TRANSFER_PEEK) != 0) {
                    if (++g_audio_espera == 2) {
                        g_audio_paso = 4;
                        g_audio_espera = 0;
                    }
                }
                break;
            case 4:
                g_audio_paso = 5;
                break;
            case 5:
                if (++g_audio_espera == 2) {
                    g_audio_paso = 6;
                }
                break;
            case 6:
                if (g_audio_mitad == 0) {
                    SpuSetIRQAddr(g_audio_spu + 0x3C38);
                } else {
                    SpuSetIRQAddr(g_audio_spu + 0xA438);
                }
                SpuSetIRQ(SPU_RESET);
                g_audio_mitad ^= 1;
                g_audio_alterna ^= 1;
                if (g_audio_empezando != 0) {
                    if (g_audio_mitad != 0) {
                        if (g_audio_tipo != AUDIO_MUSICA) {
                            vol = g_volumen_voz;
                            attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
                            attr.voice = SPU_21CH;
                            attr.volume.left = vol;
                            attr.volume.right = vol;
                            SpuSetVoiceAttr(&attr);
                        } else {
                            vol = g_volumen_musica;
                            attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
                            attr.voice = SPU_21CH;
                            attr.volume.left = vol;
                            attr.volume.right = vol;
                            SpuSetVoiceAttr(&attr);
                        }
                        SpuSetKey(SPU_ON, SPU_21CH);
                        g_audio_empezando = 0;
                    }
                } else {
                    g_audio_pide = 0;
                }
                g_audio_paso = 0;
                g_audio_leido += 0x6800;
                g_audio_queda -= 0x6800;
                if (g_audio_queda <= 0) {
                    g_audio_pide = 0;
                }
                CdSyncCallback((CdlCB)Pill_AvisoOrden);
                break;
            }
        } else if (g_audio_empezando == 0 && g_audio_terminado == 0 && g_audio_queda <= 0
                   && SpuGetKeyStatus(SPU_21CH) == SPU_ON_ENV_OFF) {
            if (g_audio_queda <= 0) {
                if (g_voces_primera != g_voces_ultima && g_audio_tipo != AUDIO_MUSICA) {
                    g_voces_primera = (g_voces_primera + 1) & 0xF;
                    if (g_voces[g_voces_primera] == 0x133) {
                        g_mando_bloqueado = 0;
                    }
                }
                vol = g_volumen_musica;
                g_audio_tipo = AUDIO_MUSICA;
                g_voz_en_marcha = 0;
                attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
                attr.voice = SPU_21CH;
                attr.volume.left = vol;
                attr.volume.right = vol;
                SpuSetVoiceAttr(&attr);
                g_audio_parado = 1;
            }
            g_audio_terminado = 1;
            g_audio_pausa = 60;
        }
    }
    Pill_AvanzaPeticion();
}
