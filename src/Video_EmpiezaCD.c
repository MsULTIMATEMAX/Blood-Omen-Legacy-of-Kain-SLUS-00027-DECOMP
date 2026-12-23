#include "variables.h"

/* 0x8004FE8C: busca la posicion pos del CD y empieza a leer en modo stream
 * a doble velocidad con audio XA. Repite cada orden hasta que se acepta. */
void Video_EmpiezaCD(unsigned char *pos)
{
    while (CdControl(CdlSeekL, pos, 0) == 0) {
    }
    while (CdRead2(CdlModeStream | CdlModeSpeed | CdlModeRT) == 0) {
    }
}
