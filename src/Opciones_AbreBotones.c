#include "funciones.h"

/* 0x8005D110: menu de 5 opciones (g_opcion_boton, BOTON_). Sube las imagenes
 * (Opciones_CargaBotones) y repite hasta salir: arriba/abajo cambian la opcion (con efecto
 * Sonido_TocaLatido), las cuatro figuras (PAD_FIGURAS) la cambian con Opciones_AsignaBoton, y si
 * cambia la redibuja (Opciones_DibujaBotones). Al salir copia los cuatro valores de
 * g_botones_elegidos en g_boton_ataque, g_boton_hechizo, g_boton_accion y g_boton_formas. */
void Opciones_AbreBotones(void)
{
    PutDrawEnv(&g_bufer->draw);
    PutDispEnv(&g_bufer->disp);
    Opciones_CargaBotones();
    Opciones_DibujaBotones();
    Pantalla_CambiaBufer();
    Pantalla_CopiaVisible();
    g_botones_sale = 0;
    do {
        Mando_Lee();
        if (((g_botones & PADLup) && !(g_botones_antes & PADLup)) ||
            ((g_botones & PADLleft) && !(g_botones_antes & PADLleft))) {
            Sonido_TocaLatido();
            if (--g_opcion_boton < 0) {
                g_opcion_boton = BOTON_SALIR;
            }
        } else if (((g_botones & PADLdown) && !(g_botones_antes & PADLdown)) ||
                   ((g_botones & PADLright) && !(g_botones_antes & PADLright))) {
            Sonido_TocaLatido();
            if (++g_opcion_boton > BOTON_SALIR) {
                g_opcion_boton = BOTON_ATAQUE;
            }
        } else if (g_opcion_boton == BOTON_SALIR && (g_botones & PAD_FIGURAS) && !(g_botones_antes & PAD_FIGURAS)) {
            g_botones_sale = 1;
        } else if ((g_botones & PADRup) && !(g_botones_antes & PADRup) && g_opcion_boton != BOTON_SALIR) {
            Opciones_AsignaBoton(PADRup, FIGURA_TRIANGULO);
        } else if ((g_botones & PADRdown) && !(g_botones_antes & PADRdown) && g_opcion_boton != BOTON_SALIR) {
            Opciones_AsignaBoton(PADRdown, FIGURA_X);
        } else if ((g_botones & PADRleft) && !(g_botones_antes & PADRleft) && g_opcion_boton != BOTON_SALIR) {
            Opciones_AsignaBoton(PADRleft, FIGURA_CUADRADO);
        } else if ((g_botones & PADRright) && !(g_botones_antes & PADRright) && g_opcion_boton != BOTON_SALIR) {
            Opciones_AsignaBoton(PADRright, FIGURA_CIRCULO);
        }
        if (g_opcion_boton_dibujada != g_opcion_boton) {
            g_opcion_boton_dibujada = g_opcion_boton;
            Opciones_DibujaBotones();
            Pantalla_CambiaBufer();
            Pantalla_CopiaVisible();
        }
    } while (g_botones_sale == 0);
    g_boton_ataque = g_botones_elegidos[BOTON_ATAQUE];
    g_boton_hechizo = g_botones_elegidos[BOTON_HECHIZO];
    g_boton_accion = g_botones_elegidos[BOTON_ACCION];
    g_boton_formas = g_botones_elegidos[BOTON_FORMAS];
}
