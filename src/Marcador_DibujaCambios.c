#include "funciones.h"

/* 0x8003A4FC: aplica el entorno de dibujo con la pagina g_marcador_paginas[2] y llama a las
 * funciones de dibujo que marcan los bits de g_marcador_cambios (CAMBIO_), a Marcador_DibujaReloj
 * si g_marcador_reloj y al final a Marcador_AnimaPartes. */
void Marcador_DibujaCambios(void)
{
    g_bufer->draw.tpage = g_marcador_paginas[2];
    PutDrawEnv(&g_bufer->draw);
    if (g_marcador_cambios & CAMBIO_VIDA_MAX) {
        Marcador_PintaVidaMax();
    }
    if (g_marcador_cambios & CAMBIO_VIDA) {
        Marcador_PintaVida();
    }
    if (g_marcador_cambios & CAMBIO_ENERGIA_MAX) {
        Marcador_EmpiezaTramo();
    }
    if (g_marcador_cambios & CAMBIO_ENERGIA) {
        Marcador_PintaEnergia();
    }
    if (g_marcador_cambios & CAMBIO_SALPICADURA) {
        Marcador_RepiteSalpicadura();
    }
    if (g_marcador_reloj != 0) {
        Marcador_DibujaReloj();
    }
    Marcador_AnimaPartes();
}
