/* 0x80089310: que personajes estan ya cargados, que es solo un dato. No se sabe en que archivo del
 * original estaba. */
#include "funciones.h"

/* 0xFF, ninguno. Las dos ultimas empiezan a 0, pero Juego_PoneValoresIniciales y
 * Sprite_OlvidaPersonajes ponen las diez a 0xFF */
u8 g_personajes_cargados[10] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }; /* tipo de personaje de cada plantilla que
                                                                                    * ya esta cargado */
