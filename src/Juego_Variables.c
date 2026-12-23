/* 0x800A7BF0-0x800A7EC3: las variables del juego que tienen valor inicial y que usan muchos archivos.
 * Son solo datos: ninguna funcion las lee con %gp_rel, asi que en el original tambien estaban en un
 * archivo aparte, enlazado entre el de src/Juego_Varios.c y el de src/Mapa_CargaTextura.c.
 * Juego_PoneValoresIniciales las vuelve a poner casi todas al empezar una partida. */
#include "funciones.h"

long D_800A7BF0 = 0; /* solo se le da su valor inicial */
Kain *g_kain = &g_kain_datos; /* puntero a Kain, el jugador */
DestinoSHD *g_forma_sprite = &g_forma_sprite_datos; /* adonde van los pixeles y las fichas del sprite de la forma de Kain (Sprite_LeeForma) */
Efecto *g_proyectil_sprite = &g_proyectil_sprite_datos; /* adonde van los pixeles y las fichas del sprite de los proyectiles de Kain */
EfectoKain *g_efecto_kain = &g_efecto_kain_datos; /* la animacion del hechizo que actua sobre Kain */
void *g_poli_globmiss = &g_poli_globmiss_datos; /* poligono de los dibujos de GLOBMISS que van sobre Kain, REPEL y el
                                                 * cuerpo que espera */
unsigned char *g_forma_pixeles = g_forma_pixeles_datos; /* memoria para los pixeles del sprite de la forma */
unsigned char *g_sprites_inicio = g_sprites_datos; /* donde empiezan los sprites de la seccion */
s32 g_camara_antes_x = 0; /* esquina de la camara en la vuelta anterior, en x, en pixeles x 65536 */
s32 g_camara_antes_y = 0; /* esquina de la camara en la vuelta anterior, en y, en pixeles x 65536 */
s32 g_camara_antes_px = 0; /* esquina de la camara en la vuelta anterior, en x, en pixeles */
s32 g_camara_antes_py = 0; /* esquina de la camara en la vuelta anterior, en y, en pixeles */
s32 g_camara_x = 0; /* esquina de la camara en el mapa, en x, en pixeles x 65536 */
s32 g_camara_y = 0; /* esquina de la camara en el mapa, en y, en pixeles x 65536 */
s32 g_camara_px = 0; /* esquina de la camara en el mapa, en x, en pixeles */
s32 g_camara_py = 0; /* esquina de la camara en el mapa, en y, en pixeles */
short g_vista_alto = 240; /* alto del trozo de mapa que se ve, en pixeles del mapa (Mapa_DibujaBajas). Nadie lo lee */
u8 g_vista_x = 0; /* primera columna de casillas de la vista */
u8 g_vista_y = 0; /* primera fila de casillas de la vista */
s32 g_vista_px = 0; /* lo que se resta a una x del mapa para dibujar */
s32 g_vista_py = 0; /* lo que se resta a una y del mapa para dibujar */
u8 g_sistemas_libres[4] = { 1, 1, 1, 1 }; /* 1 en los sistemas de particulas libres */
long g_tiempo_turno = 0; /* alterna 0 y 1 en cada Kain_Avanza, y con la vista a tamano normal las particulas del
                          * tiempo solo se mueven con 1 */
unsigned char g_tiempo = TIEMPO_NADA; /* el tiempo que hace (TIEMPO_) */
unsigned char g_casillas_quietas = 0; /* si no es 0, las casillas especiales no hacen nada al pisarlas (Kain_DaPaso),
                                       * siempre 0 */
u8 g_jefe = JEFE_NINGUNO; /* contra quien es la lucha del mapa 5 que esta en marcha (JEFE_) */
long D_800A7C48 = 0; /* no la usa nadie */
short D_800A7C4C = 200; /* no la usa nadie */
short D_800A7C4E = 200; /* no la usa nadie */
s32 g_escala = 4096; /* escala de la vista, 4096 es el tamano normal */
long g_escala_anterior = 4096; /* la escala de la ultima vez que se calculo la vista */
s32 g_casillas_vista = 9; /* casillas que caben a lo ancho de la vista, mas una */
long g_lado_casilla = 32; /* lado en pixeles de una casilla en la pantalla */
unsigned char D_800A7C60 = 0; /* solo se le da su valor inicial */
unsigned char D_800A7C61 = 0; /* siempre 0 */
long D_800A7C64 = 0; /* solo se le da su valor inicial */
s32 g_peticion = 0; /* la peticion que se atiende */
s32 g_peticion_nueva = 0; /* la peticion que usara la proxima lectura */
s32 D_800A7C70 = 0; /* lo devuelve y lo pone a 0 func_80059E00, que no llama nadie */
s32 g_pill_leido = 8192; /* posicion en el bufer de lectura de 8 KB */
s32 g_pill_bloque = 0; /* siguiente bloque de 8 KB por leer */
long g_trozos_turno = 0; /* cuenta de 0 a 2, y los trozos cambian de cuadro con 0 */
short g_sistema_kain = -1; /* sistema de particulas de Kain, -1 ninguno */
long g_llamas_cuantas = 0; /* llamas del cuerpo que arde, 50 como mucho */
unsigned char g_sacude_valor = 0; /* lo que se ha movido la vista en el ultimo temblor */
unsigned char g_sacude_cuenta = 0; /* cuadros que lleva este paso del temblor */
unsigned char g_sacude_paso = 0; /* paso del temblor de la vista, de 0 a 6 */
unsigned char g_sacude = 0; /* 1 mientras tiembla la vista (Camara_Sacude) */
unsigned char g_batalla = 0; /* 1 durante una batalla del mapa 44, en la que los personajes lejanos se quitan */
unsigned char g_batalla_modo = 0; /* que batalla es, de 0 a 2 (Batalla_Empieza) */
unsigned char g_batalla_imagen = 0; /* numero de la imagen que se ensena antes de una batalla, BATTLE0n.TIM
                                     * (Pantalla_MuestraBatalla) */
long g_personajes_cuantas = 0; /* cuantas fichas van cargadas de los personajes de la seccion */
unsigned char g_energia_max_color = 0; /* color que late en la recogida que sube la energia maxima */
unsigned char g_energia_max_sube = 1; /* 1 si sube el color que late en la recogida de la energia maxima y 0 si baja */
unsigned char g_vida_max_color = 0; /* color que late en la recogida que sube la vida maxima */
unsigned char g_vida_max_sube = 1; /* 1 si sube el color que late en la recogida de la vida maxima y 0 si baja */
unsigned char g_recogida_giro = 8; /* giro de las recogidas, de 0 a 32 */
unsigned char g_recogida_giro_sombra = 16; /* giro de la sombra de las recogidas */
unsigned char g_recogida_giro_paso = 2; /* hacia donde giran las recogidas, 2 o -2 */
unsigned char g_recogida_sombra_paso = 2; /* hacia donde gira la sombra de las recogidas, 2 o -2 */
unsigned char g_recogida_giro_espera = 2; /* cuadros que faltan para que giren las recogidas */
unsigned char g_recogida_cara = 1; /* que cara de la carta se ve */
signed char g_energia_max_y = 8; /* altura a la que flota la recogida que sube la energia maxima */
unsigned char D_800A7C9F = 16; /* solo se le da su valor inicial */
signed char g_energia_max_paso = 2; /* hacia donde flota la recogida que sube la energia maxima, 2 o -2 */
unsigned char g_energia_max_espera = 2; /* cuadros que faltan para que se mueva la recogida que sube la energia
                                         * maxima */
unsigned char D_800A7CA2 = 0; /* solo se le da su valor inicial */
signed char g_vida_max_y = 8; /* altura a la que flota la recogida que sube la vida maxima */
unsigned char D_800A7CA4 = 16; /* solo se le da su valor inicial */
signed char g_vida_max_paso = 2; /* hacia donde flota la recogida que sube la vida maxima, 2 o -2 */
unsigned char g_vida_max_espera = 2; /* cuadros que faltan para que se mueva la recogida que sube la vida maxima */
signed char g_energia_y = 0; /* altura a la que flota la recogida que da energia */
signed char g_energia_x = 0; /* lo que se mueve a los lados la recogida que da energia, de 0 a 14 */
signed char g_energia_paso = 2; /* hacia que lado se mueve la recogida que da energia, 2 o -2 */
unsigned char g_energia_espera = 1; /* cuadros que faltan para que se mueva la recogida que da energia */
signed char g_vida_y = 0; /* altura a la que flota la recogida que da vida */
signed char g_vida_x = 0; /* lo que se mueve a los lados la recogida que da vida, de 0 a 14 */
signed char g_vida_paso = 2; /* hacia que lado se mueve la recogida que da vida, 2 o -2 */
unsigned char g_vida_espera = 1; /* cuadros que faltan para que se mueva la recogida que da vida */
short g_enerbank = 0; /* lo que le queda a ENERBANK, los hechizos no gastan energia */
unsigned char g_rastro_cuenta = 3; /* cuadros que faltan para apuntar otra copia en el rastro */
u8 g_rastro_copias = 0; /* cuantas copias tiene el rastro de Kain, 0 si no deja */
u8 g_rastro_guardadas = 0; /* copias que tenia el rastro antes del destello, para volver a ponerlas */
short g_rayos_cuenta = 0; /* vueltas que quedan de los rayos de LITENING */
long g_contador1_total = 0; /* lineas contadas en total desde que empezo la partida. Nadie lo lee */
s32 g_volumen_voz = 0x3FFF; /* volumen de las voces y de los efectos */
s32 g_volumen_musica = 0x3FFF; /* volumen de la musica */
unsigned char g_volando = 0; /* 1 mientras Kain esta hecho murcielagos y no se dibuja */
unsigned char D_800A7CC5 = 4; /* solo se le da su valor inicial */
long D_800A7CC8 = 0; /* solo se le da su valor inicial */
unsigned char g_imagen_visible = IMAGEN_NINGUNA; /* la imagen que hay en pantalla por cerrar (IMAGEN_), si hay alguna */
unsigned short g_imagen_vp = 0; /* numero de la imagen VP o MVP que se muestra */
signed char g_hechizo = HECHIZO_NINGUNO; /* hechizo u objeto elegido (HECHIZO_) */
unsigned char g_marcador_pinta = 0; /* cuadros que faltan por redibujar el marcador, uno por bufer */
short g_vida_mostrada = 0; /* vida de Kain que ya tiene en cuenta el marcador */
short g_energia_mostrada = 0; /* energia que ya tiene en cuenta el marcador */
s16 g_barra_energia = 0; /* altura que debe tener la barra de energia */
s16 g_barra_energia_hecha = 0; /* altura de la barra de energia que se ve */
s16 g_barra_vida = 0; /* altura que debe tener la barra de vida */
s16 g_barra_vida_hecha = 0; /* altura de la barra de vida que se ve */
u8 g_barra_vida_max_hecha = 37; /* altura del tope de la barra de vida que se ve */
u8 g_barra_energia_max_hecha = 0; /* tramos de la barra de energia que se ven */
u8 g_tramo_energia = 0; /* tramo de la barra de energia que se anima al subir la maxima, de 5 en 5 */
unsigned char g_cuerpo_espera = 0; /* 1 mientras Kain mueve a otro y su cuerpo espera */
unsigned char g_kain_sujeto = 0; /* si no es 0, Kain no puede dar pasos, porque un personaje lo tiene sujeto o acaba
                                  * de chocar */
unsigned char D_800A7CE3 = 0; /* solo se le da su valor inicial */
short g_stoptime = 0; /* lo que le queda a STOPTIME, los objetos van a un cuarto de su velocidad */
signed char g_rapidas_elegida[3] = { HUECO_NINGUNO, HUECO_NINGUNO, HUECO_NINGUNO }; /* el sitio elegido de cada lista rapida */
signed char g_hechizo_gasta = RAPIDA_NINGUNA; /* de que lista rapida salio el hechizo elegido (RAPIDA_), que dice si
                                               * gasta energia o cargas */
unsigned char g_iconos_lista[3] = { 1, 2, 0 }; /* que lista abre cada icono, objetos, equipo y hechizos */
u8 g_formas_gastan = 0; /* las formas que gastan energia, un bit cada una (GASTA_, Kain_GastaEnergia) */
u8 g_vida_sube = 0; /* 1 si la barra de vida ha crecido y 0 si ha bajado */
unsigned char g_energia_sube = 0; /* 1 si la barra de energia ha crecido y 0 si ha bajado */
unsigned char g_vida_max_lineas = 1; /* lineas de la barra de vida maxima que hay que volver a dibujar */
unsigned char D_800A7CF3 = 0; /* siempre 0 */
unsigned char D_800A7CF4 = 0; /* siempre 0 */
unsigned char D_800A7CF5 = 0; /* siempre 0 */
unsigned char D_800A7CF6 = 0; /* siempre 0 */
unsigned char g_sangre_dentro = 0; /* 1 si la sangre que gotea cabe entera encima de la barra de vida */
unsigned char g_sangre_borrada = 0; /* 1 si ya se ha borrado el sitio de la sangre y de los golpes en esta vuelta */
u8 g_sangre_empieza = 0; /* 1 si la vida ha subido y tiene que gotear sangre (Marcador_PoneVida) */
u8 g_sangre_llega = 0; /* 1 cuando la gota llega a la barra de vida, que entonces sube */
s16 g_marcador_cambios = 0; /* un bit por cada parte del marcador que hay que volver a dibujar (CAMBIO_) */
unsigned char g_barra_vida_max_mayor = 37; /* la barra de vida maxima mas larga que se ha dibujado */
unsigned char g_barra_vida_tope = 48; /* hasta donde puede llegar la barra de vida */
short g_salpicadura_alto = -1; /* alto de la salpicadura dibujada, -1 si ninguna */
short g_salpicadura_y = -1; /* altura de la salpicadura dibujada */
unsigned char g_sangre_ancho = 0; /* ancho del cuadro de la sangre que gotea */
unsigned char g_sangre_alto = 0; /* alto del cuadro de la sangre que gotea */
unsigned char g_sangre_x = 0; /* sitio de la sangre que gotea, en x */
unsigned char g_sangre_y = 0; /* sitio de la sangre que gotea, en y */
short g_vida_max_mostrada = 0; /* vida maxima que ya tiene en cuenta el marcador */
short g_energia_max_mostrada = 0; /* energia maxima que ya tiene en cuenta el marcador */
unsigned char g_barra_vida_max = 37; /* altura que debe tener el tope de la barra de vida */
unsigned char g_barra_energia_max = 0; /* tramos que debe tener la barra de energia */
short g_repel = 0; /* lo que le queda a REPEL, los golpes no le quitan vida y los proyectiles rebotan */
signed char g_plano_zona = 0; /* imagen del plano que se prepara, de 0 a 2 y da la vuelta (Plano_PreparaZona) */
signed char g_destino = DESTINO_NUPRAPTOR; /* destino del vuelo elegido en el plano (DESTINO_), y DESTINO_NINGUNO es
                                            * quedarse */
unsigned char g_marca_kain_cuenta = 0; /* cuadros del parpadeo de la marca de Kain en el plano */
short g_plano_kain_x = 0; /* sitio de Kain en el plano, en x */
short g_plano_kain_y = 0; /* sitio de Kain en el plano, en y */
unsigned char g_rayos_espera = 0; /* cuadros que faltan para que caiga el rayo siguiente de LITENING */
unsigned char g_rayos_hechos = 0; /* cuantos rayos de LITENING han caido ya */
short g_rayos_alumbran = 0; /* un bit por cada rayo de LITENING que alumbra ahora a su personaje */
signed char g_enerbank_y = 0; /* sitio de la luz de ENERBANK sobre Kain, en y */
signed char g_enerbank_x = 0; /* sitio de la luz de ENERBANK sobre Kain, en x, de 0 a 18 */
signed char g_enerbank_paso = 2; /* hacia donde se mueve la luz de ENERBANK, 2 o -2 */
unsigned char g_enerbank_espera = 1; /* cuadros que faltan para que se mueva la luz de ENERBANK */
signed char g_teleport_cuenta = -1; /* cuadros que quedan de TELEPORT, -1 si no se esta usando */
unsigned char g_velo_cuenta = 0; /* cuadros que quedan de quitar el velo negro (Pantalla_QuitaVelo) */
u8 g_destello = 0; /* cuadros que le quedan al destello de Kain, de 0x60 a 0 (Kain_Destella) */
unsigned char g_realce_dibujado = 0; /* 1 si Objeto_DibujaRealce ha dibujado ya al personaje */
unsigned char g_hechizo_detras = 0; /* si no es 0, el sprite del hechizo se dibuja detras de Kain */
unsigned char g_equipo_forma = FORMA_ESPADA; /* forma que toma Kain al elegir un arma en la lista del equipo. Nadie
                                              * la lee */
unsigned char g_armadura_brillo = 0; /* brillo que sube y baja en Kain con ARMADURA_ESPECTRAL, 0 si no la lleva
                                      * (Luz_PoneEnSprite) */
unsigned char g_azimuth_muerta = 0; /* 1 cuando Azimuth ha caido */
unsigned char g_elzevir_muerto = 0; /* 1 cuando Elzevir ha caido */
unsigned char g_elzevir_acude = 0; /* 1 mientras Elzevir va a su sitio a sacar otro ayudante */
unsigned char g_elzevir_ayudantes = 0; /* ayudantes que le quedan a Elzevir, cuatro al empezar. El que arde se
                                        * descuenta hasta que saca otro */
unsigned char g_nupraptor_muerto = 0; /* 1 cuando Nupraptor ha caido */
unsigned char g_dejoule_muerta = 0; /* 1 cuando ha caido DeJoule, que esta en el centro del corro */
unsigned char g_dejoule_senal = 0; /* 1 si ya se ha dado la senal 0x322, al llegar Kain a la fila 47 */
unsigned char g_dejoule_golpes = 2; /* golpes que le faltan a DeJoule para caer, 2 al empezar */
unsigned char g_golpes_vaiven = 0; /* alterna 0 y 1 para que los golpes del marcador se animen una vuelta si y otra
                                    * no */
unsigned char g_carga_animada = 0; /* si no es 0, las lecturas de PILL.BIG ensenan la animacion de carga
                                    * (Pantalla_AnimaCarga) */
signed char g_truco = TRUCO_NINGUNO; /* el ultimo truco del mando que se ha hecho (TRUCO_, Juego_HaceTruco) */
long g_viaja_sin_truco = 0; /* si no es 0, las casillas ESPECIAL_VIAJE_TRUCO llevan a otro sitio sin haber hecho el
                             * truco (Casilla_Activa). Siempre 0 */
unsigned char D_800A7D38 = 0; /* solo se le da su valor inicial */
short g_plano_x = 0; /* esquina del trozo de plano que se ve, en x */
short g_plano_y = 0; /* esquina del trozo de plano que se ve, en y */
short g_plano_viaje_x = 0; /* adonde se desplaza el plano, en x */
short g_plano_viaje_y = 0; /* adonde se desplaza el plano, en y */
signed char g_opcion_volumen = VOLUMEN_VOCES; /* opcion elegida en el menu del volumen (VOLUMEN_) */
s8 g_ajustes[2] = { 100, 100 }; /* los dos volumenes elegidos en las opciones (VOLUMEN_), de 0 a 100 */
signed char g_volumen_dibujado[2] = { 0, 0 }; /* valor que se ve en la barra de cada volumen (Opciones_AbreVolumen) */
signed char g_opcion_video = 0; /* video elegido en el menu de videos */
signed char g_opcion_boton = BOTON_ATAQUE; /* fila elegida en el menu de botones (BOTON_) */
unsigned char D_800A7D4C = 0; /* solo se le da su valor inicial */
signed char g_opcion_dibujada = -1; /* opcion que se ve marcada, -1 hay que dibujar otra vez (Opciones_AbreMenu) */
signed char g_opcion_video_dibujada = -1; /* video que se ve elegido en el menu de videos, -1 hay que dibujar otra
                                           * vez */
signed char g_opcion_boton_dibujada = -1; /* fila que se ve elegida en el menu de botones, -1 hay que dibujar otra
                                           * vez */
signed char D_800A7D50 = -1; /* solo se le da su valor inicial */
long g_boton_ataque = PADRleft; /* boton para atacar */
long g_boton_hechizo = PADRdown; /* boton para usar el hechizo */
long g_boton_accion = PADRright; /* boton para hablar y accionar cosas */
long g_boton_formas = PADRup; /* boton para la lista de formas de Kain */
s32 g_audio_tipo = AUDIO_MUSICA; /* que suena en streaming (AUDIO_), la musica o una voz */
long g_cancion = 0; /* cancion actual */
unsigned char g_nupraptor_fase = 0; /* cuantas filas o corros ha lanzado Nupraptor, y con 4 o mas ya son corros */
unsigned char g_nupraptor_grupo = 0; /* grupo de proyectiles que lanza ahora Nupraptor */
unsigned char g_dejoule_corros = 0; /* corros de fuegos que ha lanzado DeJoule */
unsigned char g_nupraptor_pide_fila = 0; /* 1 si Nupraptor tiene que lanzar otra fila */
unsigned char D_800A7D70 = 0; /* solo se le da su valor inicial */
unsigned char g_fuente_secando = 0; /* turnos que quedan de secar la fuente de sangre (Paleta_SecaPoco) */
unsigned char g_hueco_fuente = 0; /* hueco de texturas con la fuente de sangre, cuya paleta se seca */
s16 g_light = 0; /* lo que le queda al hechizo LIGHT */
unsigned char g_armadura_espectral = 0; /* 1 mientras protege ARMADURA_ESPECTRAL, que para la mitad del golpe con
                                         * energia */
unsigned char D_800A7D77 = 0; /* solo se le da su valor inicial */
unsigned char g_altar = ALTAR_NO; /* paso de la ofrenda en el altar (ALTAR_, Kain_OfreceEnAltar) */
short g_altar_cuenta = 0; /* turnos que quedan de la ofrenda en el altar */
s8 g_veneno = 0; /* lo que le queda al veneno, quita 10 de vida cada 240 vueltas. -1 mientras se va */
short g_barra_veneno = -1; /* alto del veneno que se ve en la barra de vida, -1 para borrarlo */
short g_veneno_tinte = 0; /* cuanto verde lleva la barra de vida por el veneno, de 0 a 200 */
unsigned char g_sangre_verde = 0; /* 1 si la sangre que gotea es verde, la que envenena */
u8 g_sangre_normal = 0; /* 1 si las paletas de la sangre ya estan en su rojo normal */
unsigned char g_kain_oculto = 0; /* si no es 0, Kain no se dibuja */
unsigned char g_beguile_hay = 0; /* 1 si Kain tiene BEGUILE, que ocupa el sitio del disfraz */
u8 g_beguile = 0; /* 1 mientras dura BEGUILE, los enemigos no persiguen a Kain */
unsigned char g_salto_cuenta = 0; /* vueltas desde el ultimo paso de las recogidas que saltan, que dan otro cada tres */
unsigned char g_salto_dado = 0; /* 1 si alguna recogida que salta ha dado su paso en esta vuelta, y entonces
                                 * g_salto_cuenta vuelve a 0 */
unsigned char g_piezas = 0; /* cuantas de las nueve piezas se dibujan junto a Kain en el inventario */
short g_vueltas = 0; /* vueltas del juego, de 0 a 3600 */
short g_nupraptor_turno = 0; /* vuelta en la que Nupraptor lanza el corro siguiente */
short g_elzevir_turno = 0; /* vuelta en la que Elzevir mira otra vez si le faltan ayudantes */
signed char g_abanico_dir = 0; /* lo que gira cada proyectil del abanico respecto a quien dispara
                                * (Malek_DisparaAbanico) */
signed char g_abanico_fila = 0; /* lo que cambia la fila de g_proyectil_desde para cada proyectil del abanico */
unsigned char g_mando_bloqueado = 0; /* si no es 0, los botones no mueven a Kain */
unsigned char g_vuelve_de = VUELVE_NO; /* de donde se vuelve al recargar la seccion (VUELVE_). Si es del inventario,
                                        * no pierde los sprites */
unsigned char g_elzevir_espera = 0; /* cuadros que faltan para otro ataque de Elzevir */
unsigned char D_800A7D95 = 0; /* siempre 0 */
unsigned char g_elzevir_cuenta = 0; /* cuadros que faltan para apagar la senal 0x26D (Elzevir_AvanzaAyudante) */
u8 g_mortanius_primeros = 2; /* ayudantes de Mortanius que faltan por salir, 2 al empezar */
unsigned char g_kain_bits = 4; /* bits por pixel del sprite de Kain que se dibuja, 4 u 8 */
Beguile *g_beguile_datos = &g_beguile_sprite; /* sprite, poligono y paso de la animacion de BEGUILE */
unsigned char *g_beguile_pixeles = g_beguile_pixeles_datos; /* memoria para los pixeles de la animacion de BEGUILE */
FichaCuadro *g_beguile_fichas = g_beguile_fichas_datos; /* memoria para las fichas de la animacion de BEGUILE */
unsigned char D_800A7DA8 = 0; /* solo se le da su valor inicial */
unsigned char g_hueco_charcos = 0; /* hueco de texturas con los charcos y el agua, el que se anima */
unsigned short g_cuerpo_bit = 0xFFFF; /* numero en g_objetos_quitados del personaje cuyo cuerpo lleva Kain. Nadie lo
                                       * lee */
long g_partida_sitio = 0; /* por donde va la copia de los datos de la partida (Partida_Copia) */
unsigned char g_ranura = 0; /* ranura de la tarjeta, 1 o 2 */
unsigned char D_800A7DB1 = 0; /* solo se le da su valor inicial */
short D_800A7DB2 = 15; /* solo se le da su valor inicial */
long D_800A7DB4 = 5; /* solo se le da su valor inicial */
unsigned char *g_partida = g_bufer_trabajo; /* el bloque de 8 KB de la partida guardada */
short g_marca_brillo[2] = { 0, 0 }; /* brillo de las marcas del plano, la del objetivo y la del destino elegido, que
                                     * sube y baja (Plano_LateObjetivo) */
signed char g_marca_paso[2] = { 8, 8 }; /* lo que cambia el brillo de cada marca en cada cuadro, con signo */
unsigned char D_800A7DC2 = 0; /* solo se le da su valor inicial */
unsigned char D_800A7DC3 = 0; /* solo se le da su valor inicial */
unsigned char g_elige_destino = 1; /* si no es 0, el plano deja elegir adonde volar */
unsigned char g_elige_baliza = 0; /* si no es 0, el plano deja elegir una baliza */
u8 g_voces_ultima = 0; /* donde se mete la siguiente voz */
u8 g_voces_primera = 0; /* la proxima voz que se dira */
unsigned char g_dejoule_voz = 1; /* 1 si queda por decir la frase de la lucha contra DeJoule y Bane */
long g_piezas_faltan = -1; /* un bit por cada objeto que falta por dejar en los Pilares (Kain_DejaPiezas) */
long D_800A7DD0 = 0; /* solo se le da su valor inicial */
long D_800A7DD4 = 1; /* solo se le da su valor inicial */
long g_voces_sin_oir3 = -1; /* un bit por voz que aun no se ha dicho, las de los mapas 20, 24 y 63 */
unsigned char g_hachas_cuenta = 0; /* vueltas que lleva pulsado el golpe con las hachas, y con mas de 5 empieza el
                                    * golpe que da vueltas */
unsigned char g_transicion_cuenta = 0; /* con 1 empiezan las voces y la cancion de la seccion, con mas cuenta atras
                                        * hasta g_transicion */
unsigned char g_elzevir_voces = 0; /* si Elzevir ha dicho ya su frase, 0 no, 1 la esta diciendo y 2 si */
unsigned long g_videos_sin_ver = 0xFFFFFFFF; /* un bit por video que aun no se ha visto */
u8 g_veneno_baja = 0; /* 1 mientras el veneno baja de la barra de vida (Kain_BajaVeneno) */
unsigned char g_sangre_negra = 0; /* 1 si la sangre que gotea es negra, la que hiere a Kain */
unsigned char g_kain_estado_antes = KAIN_ANDA; /* estado de Kain antes del golpe. Nadie lo lee */
unsigned char g_kain_accion_antes = ACCION_ANDA; /* accion de Kain antes del golpe. Nadie la lee */
unsigned char g_camara_prisa = 0; /* si no es 0, la camara corre mas al seguir a Kain (Camara_SigueAKain), siempre 0 */
unsigned char g_azimuth_voces = 0; /* cuantas de sus tres frases ha dicho ya Azimuth */
long g_muerte_paso = 1; /* hacia donde va el velo negro al morir Kain, 1 se cierra y -1 se abre */
unsigned char g_muerte_revive = 0; /* 1 si Kain vuelve a la vida con RESTORE */
long g_muerte_quien = 0; /* sitio en g_mapa.objetos del asesino que remata a Kain cuando cae en el prologo */
unsigned char g_muerte_llega = 0; /* 1 cuando el asesino ha llegado hasta Kain, al caer en el prologo */
unsigned char g_fin_partida = 0; /* si no es 0, se acaba la partida y se vuelve al principio */
unsigned char g_recogida_espera = 5; /* vueltas que faltan para que se animen las recogidas, 1 o 5 con STOP TIME */
unsigned char g_azimuth_primera = 1; /* 1 hasta la primera vez que Azimuth llama a un ayudante */
signed char g_moebius_etapa = -1; /* etapa de la lucha contra Moebius, de -2 a 2 */
unsigned char g_moebius_quedan = 0; /* personajes que quedan en la lucha contra Moebius */
unsigned char g_moebius_voces = 0; /* frases que se han dicho ya al acercarse a Moebius */
Objeto *g_unspoken_objeto = g_mapa.objetos; /* Unspoken, el ultimo jefe */
unsigned char g_unspoken_fase = 1; /* 1 con Unspoken a la vista y 0 escondido */
unsigned char g_unspoken_visible = 100; /* cuadros que faltan para que Unspoken se esconda */
unsigned char g_unspoken_escondido = 100; /* cuadros que faltan para que Unspoken salga junto a Kain */
u8 g_mortanius_fase = 0; /* 1 cuando los dos ayudantes de Mortanius han caido y lucha solo */
Objeto *g_hueco = g_mapa.objetos; /* sitio libre que ha encontrado Objeto_BuscaHueco en g_objetos */
u8 g_mortanius_vivos = 0; /* esqueletos que quedan en pie en la lucha contra Mortanius */
u8 g_mortanius_quedan = 10; /* personajes que pueden llamar todavia los ayudantes de Mortanius, 10 al empezar */
Objeto *g_mortanius_objeto = g_mapa.objetos; /* Mortanius */
u8 g_mortanius_turno = 0; /* a cual de los dos ayudantes de Mortanius le toca llamar */
u8 g_mortanius_copia_espera = 200; /* cuadros que faltan para que Mortanius saque otra copia suya */
u8 g_mortanius_caido = 200; /* cuadros que faltan para que Mortanius se levante */
u8 g_mortanius_vidas = 2; /* veces que Mortanius puede levantarse todavia, 2 al empezar */
long g_truco_paso = 0; /* siguiente boton que se espera en la secuencia de un truco */
s32 g_audio_paso = 0; /* paso de la carga del audio */
s32 g_audio_peticion = 0; /* la peticion de lectura del audio */
s32 g_audio_pide = 0; /* 1 si hay que rellenar medio bufer */
s32 g_audio_carga = 0; /* 1 mientras quedan datos por cargar */
s32 *g_audio_bufer = 0; /* puntero a g_audio_trozo, el trozo recien leido */
s32 g_audio_empezando = 1; /* 1 hasta que se llena la primera mitad y la voz 21 empieza a sonar */
s32 g_audio_espera = 0; /* llamadas que lleva Audio_Rellena esperando a la SPU */
s32 g_audio_activo = 0; /* 1 desde que empieza el primer audio en streaming */
s32 g_audio_terminado = 0; /* 1 cuando el audio ha terminado o se ha detenido */
s32 g_audio_parado = 0; /* 1 si la voz de la SPU esta apagada */
unsigned char D_800A7E44 = 0; /* solo se le da su valor inicial */
s32 g_apaga_volumen = 0; /* volumen que va bajando mientras la musica se apaga, 0 si no */
s32 g_apaga_paso = 0; /* lo que baja g_apaga_volumen en cada vuelta */
unsigned char g_partida_version_leida = 0; /* version de la partida leida */
unsigned char g_partida_otra_version = 0; /* 1 si la partida leida es de otra version */
unsigned char g_menu_guarda = 1; /* 1 en el menu de guardar (Partida_DibujaMenu) */
unsigned char g_menu_carga = 1; /* 1 en el menu de cargar */
unsigned char g_partida_solo_cabecera = 0; /* si no es 0, Partida_Lee solo lee la cabecera, para la lista de archivos */
long g_humo_dibujadas = 0; /* particulas de humo de las luces dibujadas en esta vuelta (Particula_DibujaHumo). Nadie
                            * lo lee */
long g_ondas_cuadro = 0; /* cuadro de las ondas del agua, de 0 a 3 (Kain_DibujaOndas) */
unsigned char g_aparece = 0; /* brillo de Kain mientras aparece, de 0 a 128 (Kain_DibujaAparece) */
unsigned char g_humo_vivas = 0; /* particulas del humo de Kain dibujadas en esta vuelta (Kain_DibujaHumo) */
unsigned char g_luz_turno = 0; /* alterna 0 y 1 en Luz_AcercaAlFondo */
unsigned char g_luz_parpadeo_turno = 0; /* alterna 0 y 1 en Luz_CuentaParpadeo */
long g_dias = 4; /* dias que han pasado */
long g_dia_luna = LUNA_LLENA; /* cuenta los mediodias y da la fase de la luna. Empieza en LUNA_LLENA */
signed char g_hora = 28; /* hora del juego, en cuartos desde el mediodia */
unsigned char g_luz_fuera_fin_r = 4; /* color al que se acerca la luz de fuera, rojo */
unsigned char g_luz_fuera_fin_g = 4; /* color al que se acerca la luz de fuera, verde */
unsigned char g_luz_fuera_fin_b = 4; /* color al que se acerca la luz de fuera, azul */
unsigned char g_luz_fuera_r = 4; /* luz que entra de fuera en los mapas de interior, roja, que sigue al reloj y a los
                                  * rayos */
unsigned char g_luz_fuera_g = 4; /* luz que entra de fuera en los mapas de interior, verde */
unsigned char g_luz_fuera_b = 4; /* luz que entra de fuera en los mapas de interior, azul */
unsigned char D_800A7E73 = 0; /* siempre 0, tambien en la partida guardada */
unsigned char D_800A7E74 = 0; /* solo se le da su valor inicial */
short g_tiempo_cuantas = 320; /* numero de particulas del tiempo que hace */
short g_relampago = 0; /* pasos que le quedan al relampago */
unsigned char g_lluvia_hiere = 0; /* si la lluvia de esta vuelta hiere a Kain */
unsigned char g_nieve_hiere = 0; /* si la nieve de esta vuelta hiere a Kain */
long g_voces_sin_oir2 = -1; /* un bit por voz que aun no se ha dicho, las del mapa 5 y otras */
unsigned char g_videos_en_salir = 0; /* 1 con el cursor en la salida del menu de videos (Opciones_DibujaSalir) */
unsigned char g_rojo_late = 0; /* brillo del color 0xFE, que late de 6 a 57 (Paleta_LateRojo) */
unsigned char g_marcador_reloj = 1; /* 1 si hay que volver a dibujar el reloj del marcador */
unsigned char g_carga_en_viaje = 0; /* 1 mientras el mapa cambia por una transicion o un vuelo, sin animacion de
                                     * carga ni cancion nueva */
unsigned char g_vuelo_pilares = 0; /* vuelo forzado a DESTINO_PILARES, 2 hasta que cambia de forma y 1 volando
                                    * (Kain_SufreSuelo) */
unsigned char g_vuelo_mapa5 = 0; /* vuelo forzado al mapa 5 seccion 24, 2 hasta que cambia de forma y 1 volando */
unsigned char g_respuesta_ancho[8] = { 86, 45, 44, 75, 75, 120, 111, 56 }; /* ancho del dibujo de cada respuesta
                                                                            * marcada */
unsigned char g_respuesta_alto[8] = { 24, 25, 25, 23, 23, 25, 25, 25 }; /* alto del dibujo de cada respuesta marcada */
unsigned char g_cursor_columna = 0; /* columna del cursor en la lista de archivos */
unsigned char g_final = FINAL_NO; /* el final que toca (FINAL_), VICTORY1 tras conseguir el objeto 59 y VICTORY2 con
                                   * otros desde el 58. Llevan a VIDEO_ACT18 y a VIDEO_ACT17 */
long g_voces_sin_oir = -1; /* un bit por voz que aun no se ha dicho */
unsigned char g_suelo_dibujado = 0; /* 1 cuando Mapa_DibujaBajas ya ha dibujado el suelo de esta vuelta */
long g_parpadeo = 0; /* vueltas que Kain parpadea despues de levantarse, sin recibir golpes */
unsigned char g_objetivo = DESTINO_NINGUNO; /* destino que marca la historia y late en el plano (DESTINO_,
                                             * Plano_PoneObjetivo) */
long g_imagen_voz = 0; /* voz que suena con la imagen VP o MVP que se muestra */
unsigned char g_sin_teleport = 0; /* 1 en las secciones en las que no se puede usar TELEPORT (Mapa_MiraTeleport) */
unsigned char g_voz_sin_musica = 0; /* 1 durante la conversacion del mapa 31, en la que la cancion no vuelve entre
                                     * voz y voz */
s32 g_voz_en_marcha = 0; /* numero de la voz que suena, 0 con una cancion. Nadie lo lee */
unsigned char g_puede_volar = 1; /* 0 desde que Kain llega al mapa 44, y ya no puede elegir el murcielago */
short g_kain_frenado = 0; /* cuadros que le quedan a Kain andando a la mitad de velocidad (Kain_RecibeEfecto) */
unsigned char g_videos_todos = 0; /* 1 para poder ver todos los videos */
long D_800A7EC0 = 0; /* no la usa nadie */
