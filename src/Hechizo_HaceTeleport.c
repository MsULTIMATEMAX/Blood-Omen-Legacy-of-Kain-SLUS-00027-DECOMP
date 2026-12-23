#include "funciones.h"

/* 0x8004330C: si quedan usos en g_teleport_cuenta, llama a Hechizo_CargaTeleport y a
 * Hechizo_EmpiezaPropio y da valor a varios campos de g_kain y a g_rastro_copias.
 * Siempre descuenta uno de g_teleport_cuenta. */
void Hechizo_HaceTeleport(void)
{
    if (g_teleport_cuenta > 0) {
        Hechizo_CargaTeleport();
        Hechizo_EmpiezaPropio();
        g_kain->estado = KAIN_HECHIZO;
        g_kain->accion = ACCION_HECHIZO;
        g_kain->paso = 0;
        g_rastro_copias = g_rastro_guardadas;
    }
    g_teleport_cuenta--;
}
