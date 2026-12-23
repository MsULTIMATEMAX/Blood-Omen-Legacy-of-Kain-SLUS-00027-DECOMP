#include "funciones.h"

/* 0x8005A5A4: error fatal de lectura del CD. Prepara la fuente de depuracion,
 * muestra "a cd read error has occurred! please reset your system" y termina. */
void Pill_ErrorFatal(void)
{
    Depura_CargaFuente();
    Depura_MuestraTexto("a cd read error has occurred!\nplease reset your system", 2);
    exit();
}
