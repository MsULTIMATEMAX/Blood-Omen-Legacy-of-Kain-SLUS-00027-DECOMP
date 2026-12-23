#include "funciones.h"

/* 0x80012F0C: main. Evidencia del nombre: __SN_ENTRY_POINT la llama tras InitHeap,
 * y la llamada a __main del principio la pone gcc solo en una funcion llamada main.
 * Prepara la consola y las librerias, abre PILL.BIG y entra en el juego. */
void main(void)
{
    SetMem(2);
    ResetCallback();
    CdInit();
    PadInit(0);
    Tarjeta_Inicia();
    ResetGraph(0);
    SetGraphDebug(0);
    Pill_Abre("pill.big");
    srand(0);
    Pantalla_BorraVram();
    Juego_ReparteBuferes();
    Particula_PreparaTiles();
    Kain_EmpiezaPrologo();
    InitGeom();
    SetGeomOffset(120, 120);
    Sonido_PreparaSpu();
    Sonido_ReparteMemoria();
    Juego_BorraHechos();
    Juego_Ejecuta();
}
