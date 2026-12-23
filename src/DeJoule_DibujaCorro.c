#include "funciones.h"

/* 0x8006C7D4: coloca el POLY_FT4 p en la posicion de la entrada e (18x24 escalado), deja una marca
 * con Luz_Ilumina y lo dibuja segun BRILLO: si es negativo aparece (Jefe_DibujaAparece) y al llegar
 * a 0 toma la pagina g_pagina_objetos_suma y la paleta 0x3E70; si es positivo desaparece
 * (Jefe_DibujaDesvanece) y al llegar a 0 se libera (con CORRO_DEJOULE_SE_ACABA) o espera 1200
 * cuadros; con 0 se dibuja tal cual. */
void DeJoule_DibujaCorro(Efecto *e, POLY_FT4 *p)
{
    Poligono_ColocaFT4(p, e->px, e->py, (g_escala * 18) >> 12, (g_escala * 24) >> 12, 0);
    Luz_Ilumina(3, 3, e->px >> 21, e->py >> 21, 0, 0, 0x1E, ALUMBRA_CUADRO, 0);
    if (BRILLO(e) < 0) {
        if (BRILLO(e) >= -0x2F) {
            Jefe_DibujaAparece(p, BRILLO(e), 1);
        }
        BRILLO(e)++;
        if (BRILLO(e) == 0) {
            e->prim.clut = 0x3E70;
            e->prim.tpage = g_pagina_objetos_suma;
        }
    } else if (BRILLO(e) > 0) {
        Jefe_DibujaDesvanece(p, BRILLO(e), 1);
        BRILLO(e)--;
        if (BRILLO(e) == 0) {
            if (e->estado & CORRO_DEJOULE_SE_ACABA) {
                e->estado = EFECTO_LIBRE;
            } else {
                BRILLO(e) = -1200;
            }
        }
    } else {
        DrawPrim(p);
    }
}
