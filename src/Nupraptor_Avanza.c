#include "funciones.h"

/* 0x8005DE5C: si hay aviso en g_nupraptor_pide_fila lo borra y llama a Nupraptor_LanzaFila.
 * Cuando el angulo g_vueltas llega a g_nupraptor_turno, sin g_nupraptor_muerto y con
 * g_nupraptor_fase de 4 o mas, fija un nuevo destino 360 mas alla (modulo 3600) y
 * llama a Nupraptor_LanzaCorro. */
void Nupraptor_Avanza(void)
{
    if (g_nupraptor_pide_fila != 0) {
        g_nupraptor_pide_fila = 0;
        Nupraptor_LanzaFila();
    }
    if (g_nupraptor_turno == g_vueltas && g_nupraptor_muerto == 0 && g_nupraptor_fase >= 4) {
        g_nupraptor_turno = g_vueltas + 360;
        g_nupraptor_turno %= 3600;
        Nupraptor_LanzaCorro();
    }
}
