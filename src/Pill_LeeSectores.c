#include "funciones.h"

/* 0x8005A4BC: lee sectores del CD. Si la lectura falla, reposiciona el lector
 * en la peticion actual (CdlSeekP) y lo reintenta; tras 2 fallos llama al
 * error fatal de lectura del CD (Pill_ErrorFatal). */
void Pill_LeeSectores(int sectores, unsigned char *buf, int modo)
{
    int resultado;
    int intentos;

    intentos = 0;
    do {
        CdRead(sectores, (unsigned long *)buf, modo);
        resultado = CdReadSync(0, 0);
        g_cd_resultado = resultado;
        if (resultado != -1) {
            break;
        }
        intentos++;
        Pill_ReiniciaCD();
        CdControlB(CdlSeekP, (unsigned char *)&g_peticiones[g_peticion].pos, 0);
    } while (g_cd_resultado == resultado && intentos < 2);
    if (intentos >= 2) {
        Pill_ErrorFatal();
    }
}
