#ifndef TIPOS_H
#define TIPOS_H

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

/* El menor y el mayor de dos. Cada uno se calcula una sola vez, como la macro max del
 * manual de gcc: con la forma corta, (a) < (b) ? (a) : (b), ni Luz_Ilumina ni
 * Objeto_TocaAKain coinciden. */
#define MIN(a, b) ({ int _a = (a), _b = (b); _a < _b ? _a : _b; })
#define MAX(a, b) ({ int _a = (a), _b = (b); _a > _b ? _a : _b; })

#endif
