/* 0x800425DC-0x80042800: las secciones del plano que se descubren y el objetivo de la historia. */
#include "funciones.h"

/* 0x800425DC: marca con 1 g_destinos_vistos[k], con k = orden[n - 1], y las
 * g_secciones_vistas[lista[k][i]] de las cnt[k] entradas de la lista de k. */
void Plano_DescubreSecciones(unsigned char n)
{
    unsigned char orden[8] = { DESTINO_PILARES, DESTINO_NUPRAPTOR, DESTINO_MALEK, DESTINO_ORACULO, DESTINO_VORADOR,
                               DESTINO_EDEN, DESTINO_AVERNUS, DESTINO_WILLENDORF };
    unsigned char lista[8][5] = {
        { 0x1E, 0x14, 0x00, 0x00, 0x00 },
        { 0x15, 0x0C, 0x16, 0x20, 0x00 },
        { 0x17, 0x18, 0x0D, 0x00, 0x00 },
        { 0x03, 0x04, 0x0E, 0x00, 0x00 },
        { 0x2E, 0x37, 0x38, 0x2F, 0x39 },
        { 0x41, 0x4B, 0x42, 0x4C, 0x00 },
        { 0x2B, 0x2C, 0x2D, 0x00, 0x00 },
        { 0x3D, 0x3E, 0x3F, 0x40, 0x00 },
    };
    unsigned char cnt[8] = { 2, 4, 3, 3, 5, 4, 3, 4 };
    unsigned char k;
    int i;

    k = orden[n - 1];
    g_destinos_vistos[k] = 1;
    for (i = 0; i < cnt[k]; i++) {
        g_secciones_vistas[lista[k][i]] = 1;
    }
}

/* 0x8004276C: recibe un nivel n (1..8; lo llaman con constantes, por ejemplo
 * Malek_EmpiezaBarrido con 4). Si el nivel de la eleccion actual g_objetivo (tabla
 * nivel, en .rodata) es menor que n, la cambia por orden[n - 1] (tabla en
 * .sdata). */
void Plano_PoneObjetivo(unsigned char n)
{
    unsigned char orden[8] = { DESTINO_PILARES, DESTINO_NUPRAPTOR, DESTINO_MALEK, DESTINO_ORACULO, DESTINO_VORADOR,
                               DESTINO_EDEN, DESTINO_AVERNUS, DESTINO_WILLENDORF };
    unsigned char nivel[9] = { OBJETIVO_NUPRAPTOR, OBJETIVO_MALEK, OBJETIVO_ORACULO, OBJETIVO_EDEN, OBJETIVO_AVERNUS,
                               OBJETIVO_WILLENDORF, OBJETIVO_VORADOR, OBJETIVO_PILARES, 0 };

    if (nivel[g_objetivo] < n) {
        g_objetivo = orden[n - 1];
    }
}
