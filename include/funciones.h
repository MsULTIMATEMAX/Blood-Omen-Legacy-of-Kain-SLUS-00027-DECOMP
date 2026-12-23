#ifndef FUNCIONES_H
#define FUNCIONES_H

#include "variables.h" /* tipos y variables del juego */

/* Todas las funciones del juego, en el orden del ejecutable. Cada una esta en el archivo de src/
 * que se llama como ella; las que comparten archivo van juntas debajo de su nombre. Lo escribe
 * tools/cabecera.py a partir de sus definiciones: para cambiar una firma, cambia la definicion y
 * vuelve a ejecutarlo. Lo que hace cada una esta en docs/NOMBRES.md. */

void Juego_Ejecuta(void);
void Kain_GastaEnergia(int t);
void Hechizo_ApagaTodos(void);
void Juego_AtiendeBotones(void);
void Pantalla_MuestraFija(int n);
void Pantalla_Borra(void);
void Juego_CalculaPaginas(void);

/* Juego_Varios.c */
void Juego_ReparteBuferes(void);
void Juego_HaceTransicion(int n);
void Pantalla_BorraVram(void);
void Pantalla_BorraBuferes(void);
void Inventario_DaVarios(int a, int n);
void Kain_OfreceEnAltar(void);
void Kain_EmpiezaSacrificio(void);
void Audio_Atiende(void);
void Juego_BorraPartida(void);
void Objeto_Retira(Objeto *obj);
void Juego_PreparaGraficos(void);
void Imagen_CompruebaConcept(unsigned char *s, long *buf);

int Imagen_SumaNombre(unsigned char *s);
int Azar_Entre(int min, int max);
void Mapa_PoneValoresIniciales(void);

/* Pantalla_Buferes.c */
void Pantalla_PreparaBufer(BuferDibujo *b);
void Pantalla_DibujaFondos(void);
void Pantalla_PreparaBuferes(void);

void Luz_Rellena(int luz);
void Luz_AcercaAlFondo(void);
void Luz_PoneEnPoligono(POLY_GT4 *p, int x, int y);
void Luz_PoneEnSprite(POLY_GT4 *p, int x, int y);
void Luz_RellenaAlAzar(int n, int y, int x, int a, int b, int c);
void Luz_RellenaCuadrado(int n, int y, int x, int a, int b, int c);
void Luz_Ilumina(int alto, int ancho, int x, int y, int r, int g, int b, unsigned char modo, int azar);
void Luz_CuentaParpadeo(void);
void Luz_IluminaCercanas(void);
void Luz_IluminaTodas(void);
void Pantalla_PreparaBloque(EntornoMapa *b, int x, int y, int w, int h);
void Pantalla_PreparaPoligonos(EntornoMapa *b);
void Mapa_CalculaPaginas(void);
void Mapa_Dibuja(void);
void Mapa_DibujaBajas(EntornoMapa *e, unsigned long *ot0, unsigned long *ot1, unsigned long *ot2);
void Mapa_DibujaAltas(EntornoMapa *e, BuferDibujo *b);
void Pantalla_DibujaTabla(unsigned long *ot);
void Mapa_CargaSeccion(int mapa, int seccion, int modo, int musica);

/* Sprite_Personajes.c */
void Mapa_MiraTeleport(int a, int b);
void Sprite_OlvidaPersonajes(void);
void Sprite_CargaPersonajes(void);
void Sprite_CargaEfectos(void);
void Mapa_PasaAVecina(int dx, int dy);
void Sprite_CargaPersonaje(int n, int fila);
void Sprite_CargaKain(void);
void Sprite_CargaForma(int n);
void Pantalla_PoneTrozoCarga(int x, int y, int n);
void Depura_MuestraTexto(char *s, int espera);
void Mapa_SecaFuente(void);
void Paleta_SecaFuente(void);
void Paleta_SecaPoco(void);
void Paleta_LateRojo(void);
void Paleta_GiraFila220(void);
void Pantalla_AnimaCarga(void);
void Paleta_GiraTramo(int n, int atras);
void Pantalla_PreparaCarga(void);

void Pantalla_LimpiaTablas(void);
void Mando_Lee(void);
void Juego_HaceTruco(unsigned char tipo);
void Imagen_Carga(ImagenTIM *t, char *name, int tp, int abr, int x, int y, int w, int h, int cx, int cy);
void Imagen_Lee(ImagenTIM *tim, char *name);
void Mapa_CargaTextura(char *name, int x, int y, int w, int h, int cx, int cy, int a7, int segundo);

/* Inventario_Menu.c */
void Inventario_Abre(void);
void Inventario_Vacia(void);
void Inventario_CalculaPaginas(void);
void Inventario_CargaImagenes(void);
void Imagen_Sube(ImagenTIM *tim, int mode, int x, int y, int w, int h, int cx, int cy);
void Inventario_PreparaIconos(void);
void Inventario_ReparteIconos(void);
void Inventario_PreparaPrimitivas(FichaCuadro *fichas, unsigned char *pixeles0, unsigned char *pixeles1,
                                  unsigned char *pixeles2);
void Inventario_AbreLista(int n, int total);
void Inventario_AbreEquipo(int n);

void Inventario_AbreFicha(int n);
void Inventario_EligeHueco(int sel, int n, int a2);
void Inventario_DibujaHuecos(int sel, int n);
void Inventario_MueveCursor(int *cursor, int *primera, int total, int dir);
void Inventario_DibujaLista(int k, int start, int count, int sel);
int Inventario_LeeLista(int tipo, int i);
void Inventario_RefrescaPantalla(void);
void Inventario_DibujaElegido(void);
void Inventario_AnimaIconos(void);
void Inventario_DibujaIconos(int n);
void Marcador_DibujaRetrato(void);
void Inventario_DibujaKain(int visible);
void Inventario_SubeRapida(int n);
void Inventario_DibujaCantidad(int slot, int n);
void Inventario_DibujaFlechas(int modo, int arriba, int abajo);
void Inventario_DibujaPiezas(void);
void Paleta_SubeRGB(RECT *rect, ColorRGB *paleta, int sepia);
void Inventario_SubeImagen(Imagen *img, unsigned char *base);

/* Sprite_Lectura.c */
void Paleta_Sube(RECT *rect);
void Paleta_Convierte(void);
void Sprite_RestaOrigen(FichaCuadro *f, int n, unsigned short dx, unsigned short dy);
void Inventario_DibujaIcono(int n, int a, FichaCuadro *tabla);
void Sprite_SubeCuadroSprt(SPRT *p, int n, FichaCuadro *fichas, unsigned char *pixeles);
void Sprite_LeeBytes(void *dst, int n);
void Sprite_LeeBytesGrande(void *dst, int n);
void Sprite_AbreArchivo(char *name);
int Sprite_CargaArchivo(char *name, SpriteObjeto *dest, int tipo);
void Sprite_LeeForma(int n);
void Sprite_LeeKain(void);
void Sprite_LeeConjuro(int a);
void Inventario_CargaIconos(void);
void Marcador_CargaPartes(void);
void Sprite_CargaEntero(char *name, FichaCuadro *fichas, unsigned char *pixeles);
void Sprite_CargaCartas(void);
void Sprite_CargaConPaletas(char *name, Imagen *fichas, unsigned char *pixeles);
void Sprite_LeeConPaletas(char *name, Imagen **fichas, unsigned char **pixeles);
int Sprite_LeeAbierto(unsigned char *pixeles, FichaCuadro *fichas, int tipo);
void Sprite_CargaProyectil(void);
void Sprite_CargaGlobmiss(void);
void Sprite_CargaHechizo(void);

void Escena_Dibuja(int ot);
void Poligono_DibujaGrisFT4(POLY_FT4 *prim, unsigned char v);
void Poligono_DibujaGrisGT4(POLY_GT4 *p, int v);
int Escena_ArmaLista(void);
int Escena_ApuntaZonas(void);
int Escena_ApuntaRecogidas(void);
int Escena_ApuntaEfectos(void);
int Escena_ApuntaLuces(void);
int Escena_Compara(ElementoEscena *a, ElementoEscena *b);
void Recogida_Dibuja(int i);
void Luz_Dibuja(int n);
void Zona_Dibuja(int n);
void Recogida_DibujaObjeto(Recogida *e, int a);
void Recogida_DibujaEnergia(int t, int i);
void Recogida_BalanceaEnergia(void);
void Recogida_DibujaVida(int i, int n);
void Recogida_BalanceaVida(void);
void Recogida_GiraObjeto(void);
void Recogida_DibujaEnergiaMax(int i);
void Recogida_MueveEnergiaMax(void);
void Recogida_DibujaVidaMax(int i);
void Recogida_MueveVidaMax(void);
void Recogida_DibujaSinLuz(int i, int n, int lado);
void Juego_PreparaPoligonos(void);
void Poligono_IniciaFT4(POLY_FT4 *p, int abe, int tge);
void Poligono_IniciaGT4(POLY_GT4 *p, int abe, int tge);
void Poligono_IniciaSprt(SPRT *p, int semi, int shade, int u, int v, int x, int y, int w, int h);
void Recogida_PreparaPoligono(POLY_FT4 *ft4, POLY_F4 *f4);
void Kain_Dibuja(int ot);
void Kain_DibujaRastro(void);
void Objeto_Dibuja(ElementoEscena *e, int ot);
void Objeto_DibujaConParticulas(Objeto *o, SpriteObjeto *b, FichaCuadro *f, POLY_GT4 *p, int ot);
void Objeto_DibujaSegunTipo(Objeto *o, SpriteObjeto *b, FichaCuadro *f, POLY_GT4 *p, ElementoEscena *e);
void Objeto_DibujaRealce(Objeto *o, POLY_GT4 *p, ElementoEscena *e);
void Objeto_DibujaNormal(Objeto *o, POLY_GT4 *p, ElementoEscena *e);
void Objeto_DibujaParpadeo(Objeto *o, SpriteObjeto *s, POLY_GT4 *p, ElementoEscena *e);
void Objeto_QuitaParticulas(int v);

/* Kain_Movimiento.c */
void Kain_EmpiezaDestello(void);
int Kain_AtiendeMando(void);
int Casilla_Activa(int x, int y, int a2);
void Kain_Viaja(DestinoMapa *d);
void Regla_Aplica(CasillaEspecial *e, Regla *c);
void Luz_CambiaGrupo(short v, int modo);
void Senal_Cambia(short n, int modo);
void Mapa_AplicaSenales(void);
void Regla_RevisaLuna(void);
int Regla_EstaPuesta(short bit);
int Senal_EstaPuesta(short bit);
void Senal_CompruebaFinal(int a);
void Kain_PoneValoresIniciales(void);
void Kain_EmpiezaPrologo(void);
void Kain_EntraEnVecina(int dx, int dy);
int Kain_PreparaSalto(int largo);
void Kain_PisaSuelo(int x, int y);
int Kain_PruebaCasilla(int x, int y);
void Camara_SigueAKain(void);
void Camara_Coloca(void);
void Camara_Recorta(void);
int Kain_AvanzaSolo(void);
int Kain_DaPaso(int dir);
void Kain_SufreSuelo(void);
int Mando_Direccion(unsigned long botones);
void Kain_Avanza(void);
void Kain_GolpeaDelante(void);
void Kain_GolpeaAlrededor(void);
void Kain_GolpeaObjeto(Objeto *o, int a);
void Kain_IntentaActivar(void);
void Kain_Mueve(void);

void Kain_ActivaDelante(void);
void Kain_AgarraFuente(void);
void Kain_OyeCercano(void);
void Kain_Agarra(void);
int Kain_BuscaCercano(void);
void Kain_PoneEnCasilla(unsigned char x, unsigned char y);
void Kain_PoneEnPunto(long px, long py);
void Camara_GuardaAnterior(void);
void Kain_Destella(void);
int Luz_BuscaApagada(int a, int b);
void Luz_Enciende(int n);
void Senal_AvanzaRelojes(void);
void Regla_AplicaNumero(short id);
void Senal_AcabaRelojes(void);
int Objeto_TocaAKain(Objeto *o);
int Objeto_TocaCuadroKain(Objeto *o);
int Efecto_TocaAKain(Efecto *e);
int Efecto_TocaObjeto(Objeto *o, Efecto *e);
void Objeto_MarcaCasillas(void);
void Objeto_OlvidaDestinos(void);
void Objeto_AvanzaTodos(void);

/* Objeto_Movimiento.c */
int Objeto_DaPaso(Objeto *o);
int Objeto_MiraCasilla(unsigned char x, unsigned char y, Objeto *o);
int Objeto_DaDireccion(int x, int y, Objeto *o);
int Objeto_DaDireccionCasilla(int x, int y, Objeto *obj);
int Casilla_DaDireccion(int x1, int y1, int x2, int y2);
void Objeto_Gira(Objeto *o, int d);
void Objeto_Avanza(Objeto *o, SpriteObjeto *s);
void Objeto_PersigueSiVe(Objeto *o);
void Objeto_PersigueKain(Objeto *o);
void Objeto_PersigueCercano(Objeto *o);
void Objeto_PersigueSenalado(Objeto *o);
void Objeto_AcechaEnZona(Objeto *o);
int Objeto_EligeAtaque(Objeto *o);
int Objeto_MiraADestino(Objeto *o);
int Objeto_EstaAlineado(Objeto *o, int flag);
int Objeto_PuedeCrear(Objeto *o, int segundo);
int Objeto_AlcanzaDestino(Objeto *o);
void Objeto_EmpiezaAtaque(Objeto *o, int a1);
void Objeto_GolpeaAlrededor(Objeto *o, int n);
void Objeto_GolpeaDelante(Objeto *o, int n);

void Objeto_QuitaVida(int d, Objeto *o);
void Kain_RecibeGolpe(Objeto *o, int a);
void Objeto_VuelveASuZona(Objeto *o);
void Kain_CompruebaVida(void);
int Objeto_SigueEnMapa(unsigned int bit);
void Objeto_RevisaQuitados(void);

/* Objeto_Apariciones.c */
void Objeto_ApuntaQuitado(unsigned int n, int modo);
void Objeto_DibujaAparece(Objeto *o, POLY_GT4 *p);
void Objeto_DibujaDesvanece(Objeto *o, POLY_GT4 *p);
void Objeto_PoneAlAzar(Objeto *o);
void Objeto_PoneJuntoAKain(Objeto *o);
void Objeto_DibujaSaltoAzar(Objeto *o);
void Objeto_DibujaSaltoKain(Objeto *o);
void Objeto_SaltaAlAzar(Objeto *o);
void Objeto_SaltaJuntoAKain(Objeto *o);
void Objeto_PoneEnCasilla(Objeto *obj, unsigned char x, unsigned char y);
void Objeto_CreaCopia(Objeto *p, Objeto *o, int x, int y, int n);
void Objeto_Reaparece(Objeto *o, int x, int y, int d);
int Objeto_CreaCerca(Objeto *o, int segundo);
void Objeto_QuitaTipo(unsigned char t);
void Objeto_Desaparece(Objeto *o, int a);

void Objeto_QuitaSegunHora(void);
void Depura_CargaFuente(void);
void Memoria_CopiaPalabras(unsigned char *d, unsigned char *s, int n);
void Memoria_Rellena(void *p, unsigned char c, int n);

/* Memoria_Ceros.c */
void Memoria_Borra(void *destino, int n);
void Sprite_DescomprimeCeros(unsigned char *src, int n);

void Memoria_Copia(unsigned char *d, unsigned char *s, int n);
void Particula_PreparaTiles(void);
void Particula_PreparaDeSprite(long dir, FichaCuadro *f, Objeto *o, SpriteObjeto *b);
void Particula_PreparaSangre(int dir, SistemaParticulas *s, Objeto *o, SpriteObjeto *b);

/* Particula_Sangre.c */
void Objeto_RecibeAtaque(Objeto *o, int a, int b, int c);
void Particula_MueveSangre(Objeto *o, int ot, SistemaParticulas *s);
void Particula_MueveCuerpo(int ot, int cae, SistemaParticulas *s, Objeto *o);
void Particula_MueveTrozos(int ot, Objeto *o, SistemaParticulas *s);
int Particula_LlevaAKain(Objeto *o, int ot, SistemaParticulas *s);
int Particula_HayPixelEnCuadrado(int x, int y, int n, Objeto *o);
int Particula_HayPixel(int x, int y, int w, Objeto *o);
int Particula_TomaColor(unsigned char *p, int x, int y, int w, int flip, int todo);
void Particula_DaOrigen(int *x, int *y, Objeto *o, FichaCuadro *f);
int Particula_Avanza(int ot, SistemaParticulas *s, Objeto *o);
void Particula_AtiendeObjeto(int ot, Objeto *o, SpriteObjeto *b);

void Poligono_GiraFT4(POLY_FT4 *p, int g);
void Particula_DibujaKain(int ot);
void Objeto_DibujaLlamas(Objeto *o);
void Efecto_PreparaChispas(Efecto *e);
void Efecto_DibujaChispas(int ot);
void Camara_Sacude(void);
void Particula_QuitaTodas(void);
void Objeto_Anima(Objeto *o);

/* Kain_Animacion.c */
void Kain_AnimaHachas(void);
void Kain_Anima(void);
void Kain_AnimaCambio(void);
void Objeto_CalculaCuadros(int n, int fila);
void Kain_CalculaCuadros(void);
void Kain_EntraEnObjeto(Objeto *o, int doble);

void Kain_VuelveASuCuerpo(void);
void Kain_CalculaCuadrosAjenos(int n);
void Objeto_PoneEmpujado(Objeto *obj);
int Objeto_DaCuadroGolpeado(Objeto *o);
void Kain_CreaDoble(void);
void Marcador_PreparaSprites(void);
void Marcador_CalculaPaginas(void);
void Marcador_DibujaFranja(void);
void Marcador_CargaImagenes(int n);
void Paleta_CopiaQuieta(void);
void Marcador_SubePaletaTramo(void);
void Marcador_Atiende(void);
void Marcador_RevisaCambios(void);
void Marcador_DibujaCambios(void);
void Marcador_CopiaFranja(void);
void Marcador_SigueGolpes(void);
void Marcador_PoneVida(void);
void Marcador_PoneVidaMax(void);
void Marcador_PoneEnergia(void);
void Marcador_PoneEnergiaMax(void);
void Marcador_MueveVida(void);
void Marcador_SubeVidaMax(void);
void Marcador_MueveEnergia(void);
void Marcador_SubeEnergiaMax(void);
void Marcador_EmpiezaTramo(void);
void Marcador_AnimaPartes(void);
void Marcador_TineSangre(void);
void Marcador_DibujaTramo(void);
void Marcador_DibujaSalpicadura(void);
void Marcador_PintaVida(void);
void Marcador_PintaVidaMax(void);
void Marcador_DibujaTapa(void);
void Marcador_DibujaReloj(void);
void Marcador_PintaEnergia(void);
void Marcador_EmpiezaSangre(void);
void Marcador_RepiteSalpicadura(void);
void Marcador_DibujaPieEnergia(void);

/* Marcador_Golpes.c */
void Marcador_DibujaGolpes(void);
void Marcador_PreparaSangre(void);

void Marcador_BorraSangre(void);
void Marcador_DibujaSangre(void);
void Marcador_ColocaSangre(void);
void Marcador_DibujaSangreDentro(int s);
void Marcador_GuardaPaletas(void);
void Paleta_Tine(unsigned short *pal, short n, short modo, short k);

/* Kain_Veneno.c */
void Marcador_PintaVeneno(void);
void Marcador_SubeVeneno(void);
void Kain_BajaVeneno(unsigned char cantidad);
void Kain_SufreVeneno(void);

void Depura_AbreContador(void);
void Depura_ArrancaContador(void);

/* Depura_Contador.c */
short Depura_DevuelveContador(void);
void Depura_MuestraEstado(void);
void Depura_GuardaContador(void);
void Depura_BorraContador(void);
void Depura_ParaContador(void);
void Depura_MideMemset(void);
void Depura_MideBorra(void);

/* Particula_Tiempo.c */
void Particula_PreparaTiempo(int modo, int a, unsigned int n);
void Particula_EmpiezaTiempo(int a);
void Particula_MueveTiempo(int n);

void Particula_AnimaLlama(int n, int kain);
void Inventario_AbreRapida(int n);
void Inventario_PreparaRapida(void);
void Inventario_CargaRapida(int n);

/* Inventario_ListaRapida.c */
void Inventario_DibujaRapida(int n);
void Hechizo_Elige(void);
void Marcador_DibujaElegido(void);
void Inventario_DibujaMarcoRapida(int a, int b);

void Plano_DibujaBalizas(void);

/* Juego_Principio.c */
void Plano_PoneValoresIniciales(void);
void Juego_PreparaPartida(void);

unsigned char Plano_Muestra(int modo, int b);
void Plano_TapaDesconocidas(void);
void Plano_Prepara(void);
void Plano_DibujaParte(int modo);
void Pantalla_MuestraVP(void);
void Pantalla_MuestraBatalla(void);
void Pantalla_BorraVista(void);
void Plano_PreparaZona(void);
void Plano_DibujaZona(int a, int b);
void Paleta_CopiaSemitransparentes(void);
void Pantalla_CopiaAlOtro(void);
void Pantalla_CopiaVisible(void);
void Pantalla_CambiaBufer(void);
void Pantalla_CambiaBufer2(void);

/* Plano_Objetivos.c */
void Plano_DescubreSecciones(unsigned char n);
void Plano_PoneObjetivo(unsigned char n);

void Plano_SubePaleta(unsigned char flag);
void Plano_LateObjetivo(unsigned char n);
void Hechizo_VaciaPropio(void);
void Hechizo_BorraPoligono(void);
void Hechizo_PreparaPoligonos(void);
void Hechizo_LlenaEnergia(void);
void Pantalla_PreparaVelo(void);
void Hechizo_Usa(void);
void Hechizo_HaceTeleport(void);
void Hechizo_DibujaDetras(void);
void Hechizo_DibujaDelante(void);
void Objeto_Dispara(Objeto *o);
void Efecto_Dibuja(int n);
void Hechizo_PreparaRayos(void);

/* Hechizo_Acciones.c */
void Hechizo_MataTodos(int modo);
void Hechizo_MueveRayos(void);
void Hechizo_TineKain(void);
void Kain_DibujaTeleport(void);
void Kain_PoneAlAzar(void);
void Hechizo_CargaTeleport(void);
void Objeto_MuevePorPaso(Objeto *o, int avanza);
void Hechizo_CuraVida(void);
void Hechizo_CuraVeneno(void);
void Hechizo_ParalizaObjeto(Objeto *obj);
void Kain_AlargaRastro(void);
void Hechizo_FrenaObjetos(int modo, Objeto *sel);
void Hechizo_PoseeDoble(Objeto *obj);
void Hechizo_RemataObjeto(Objeto *o, Efecto *e);
void Hechizo_PoseeObjeto(Objeto *obj);
void Hechizo_AturdeObjeto(Objeto *obj);
void Kain_Muere(void);
void Pantalla_QuitaVelo(void);
void Efecto_PoneMancha(Objeto *o);
void Efecto_PreparaMancha(Objeto *o, Efecto *e);
void Efecto_AnimaMancha(Efecto *e);
void Malek_PoneProyectil(Objeto *o, unsigned char n);
void Malek_DisparaAbanico(Objeto *o);
void Hechizo_PreparaBeguile(void);
void Hechizo_DibujaBeguile(void);
void Hechizo_CargaBeguile(void);

void Pantalla_PreparaFondos(void);
void Efecto_LanzaKain(void);
void Efecto_LanzaPoseido(int dir);
void Efecto_GolpeaDelante(Efecto *e);
void Hechizo_EmpiezaPropio(void);
int Efecto_ChocaEnPunto(int x, int y, Efecto *e);
int Efecto_ChocaAlrededor(int x, int y, Efecto *e);

/* Efecto_Impactos.c */
int Efecto_ChocaConObjeto(Objeto *o, Efecto *e);
void Hechizo_AlcanzaObjeto(Objeto *o, Efecto *e);
void Efecto_GolpeaObjeto(Objeto *o, Efecto *e);
void Efecto_BuscaObjetivo(Efecto *e);
void Efecto_GolpeaZona(int x, int y, Efecto *e);
void Efecto_Avanza(Efecto *e);

void Efecto_Rebota(Efecto *e);
void Hechizo_AnimaPropio(void);
void Kain_CambiaForma(int n);
void Kain_PreparaMurcielagos(void);
void Kain_MueveMurcielagos(POLY_GT4 *p);
void Zona_Golpea(int n);
void Kain_DibujaHumo(int nuevo, int rojo, int tipo);
void Kain_DibujaOndas(int h);
void Bane_DibujaOndas(Objeto *o, int h);
void Particula_DibujaHumo(int nuevo, int rojo, long x, long y, int n);
void Kain_DibujaAparece(void);
void Kain_DibujaParpadeo(void);
void Kain_SueltaParticulas(void);
void Efecto_GiraHaciaObjetivo(POLY_FT4 *p, Efecto *e);
void Kain_EmpiezaVueloForzado(unsigned char *p);
void Azar_LlenaTabla(void);
unsigned char Azar_DeTabla(void);
int Particula_ReservaSistema(void);
void Poligono_DaTamanoFT4(POLY_FT4 *p, int w, int h);
void Poligono_DaTamanoGT4(POLY_GT4 *p, int w, int h);
void Poligono_PreparaFT4(POLY_FT4 *p, unsigned short tpage, int shade, int semi);
void Poligono_PreparaGT4(POLY_GT4 *p, unsigned short tpage, int shade, int semi);
void Sprite_SubeCuadroCeros(unsigned char *src, FichaCuadro *f, int a, int b);
void Sprite_SubeCuadro(unsigned char *src, FichaCuadro *f, int a, int b);
void Sprite_SubeCuadroEn(unsigned char *base, FichaCuadro *f, int x, int y);
int Sprite_CalculaPosiciones(FichaCuadro *f, int n);
void Paleta_SubeConSombra(RECT *rect, int a1, int modo);
void Paleta_SubeAGrupo(int n, int a1, int modo, int grupo);
void Poligono_VolteaFT4(POLY_FT4 *p, int a, int b);
void Poligono_VolteaGT4(POLY_GT4 *p, int a, int b);
void Poligono_AgrandaFT4(POLY_FT4 *p, int pct);
void Poligono_AgrandaGT4(POLY_GT4 *p, int pct);
void Poligono_ColocaCuadroFT4(POLY_FT4 *p, long px, long py, FichaCuadro *f);
void Poligono_ColocaCuadroGT4(POLY_GT4 *p, long x, long y, FichaCuadro *f);
void Poligono_ColocaFT4(POLY_FT4 *p, long x, long y, int w, int h, int flag);
void Poligono_ColocaGT4(POLY_GT4 *p, long x, long y, int w, int h, int flag);
void Pantalla_EsperaSegundos(int segundos);
void Recogida_QuitaHechas(void);
void Zona_AbreHechas(void);
void Casilla_ApuntaHecha(CasillaEspecial *e);
void Casilla_MarcaHechas(void);
void Voz_ApuntaAviso(int n);
int Voz_FaltaAviso(int n);
void Juego_BorraHechos(void);
void Objeto_DesvaneceQuitado(Objeto *o, POLY_GT4 *p, ElementoEscena *e);
void Objeto_DesvaneceDespellejado(Objeto *o, POLY_GT4 *p, ElementoEscena *e);
void Sprite_CargaTexto(void);
int Zona_Empuja(Zona *e, int dir);
int Zona_Busca(int x, int y, int a, int b);

/* Inventario_Hallazgos.c */
int Inventario_RecogeDelSuelo(int x, int y);
int Inventario_Da(int n);
void Inventario_DaHechizo(int v);
int Inventario_DaObjeto(int n);
void Inventario_DaEquipo(int v);
void Inventario_DaForma(int n);
void Inventario_PoneEnRapida(int k, int v);
void Zona_Activa(Zona *e);

int Zona_BuscaDelante(void);
unsigned char Inventario_TieneObjeto(int v);
unsigned char Inventario_TieneEquipo(int v);
void Zona_MarcaTodas(void);
void Efecto_PreparaTodos(void);
void Efecto_QuitaDeKain(void);
int Kain_RecibeEfecto(Efecto *e);
void Efecto_LanzaObjeto(Objeto *o, unsigned char tipo, unsigned char dir);
void Efecto_GolpeaAlSalir(Efecto *e);
void Efecto_Anima(Efecto *e);
void Efecto_SigueLanzamiento(Efecto *e);

/* Batalla_Bandos.c */
int Batalla_EsDelBando1(unsigned char tipo);
void Batalla_Empieza(void);
void Batalla_Prepara(void);

void Batalla_CreaPrimero(void);

/* Objeto_Plantillas.c */
void Objeto_CreaDePlantilla(Objeto *o, int x, int y, int n, unsigned char dir, unsigned char casilla, int seguir);
int Objeto_CreaEnBorde(int a);

int Objeto_EligeGolpe(Objeto *o);

/* Video.c */
void Video_PoneExtra(int n);
void Video_Pone(int n);
void Video_PoneVuelo(int n);
void Video_Reproduce(char *nombre);
void Video_PreparaZonas(DecVideo *dec, int x0, int y0, int x1, int y1);
void Video_PreparaLectura(unsigned char *pos, unsigned long end_frame, void (*callback)(), void (*frame_callback)());
void Video_AvisoTira(void);
int Video_DecodificaCuadro(DecVideo *dec);
unsigned long *Video_TomaCuadro(DecVideo *dec);

void Video_EsperaCuadro(DecVideo *dec, int modo);
void Video_EmpiezaCD(unsigned char *pos);

/* Sonido.c */
void Sonido_CopiaASpu(unsigned long spu_addr, unsigned char *data, unsigned long size);
void Audio_CalculaVolumenes(void);
void Sonido_TocaEnVoz(int n, int pitch, int left, int right, int voice);
void Sonido_CambiaVoz(int unused, int pitch, int left, int right, int voice);
void Sonido_ApagaVoz(int voice);
int Sonido_SuenaVoz(void);
void Sonido_ApagaTodo(void);
void Sonido_Toca(int n, int pitch, int left, int right);
void Sonido_ReparteMemoria(void);
void Sonido_CargaEfecto(char *name, int n);
void Sonido_SubeSiguiente(char *name, int n);
void Sonido_CargaEfectoAparte(char *name, int n);
void Sonido_CargaTrueno(int siempre);
void Sonido_TocaCafe(void);
void Sonido_CargaCafe(void);
void Sonido_CargaTodos(void);
void Sonido_CargaPocos(void);
void Sonido_TocaInv(int n);
void Voz_PoneDes(int n);
void Sonido_TocaGolpeGrave(int x, int y);
void Sonido_TocaGolpeMujer(int x, int y);
void Sonido_TocaGolpeHombre(int x, int y);
void Sonido_TocaMaldeath(int x, int y);
void Sonido_TocaMdeath(int x, int y);
void Sonido_TocaDemr(int x, int y);
void Sonido_TocaSkey(void);
void Sonido_TocaGolpeObjeto(Objeto *o);
void Sonido_TocaGrunido(void);
void Sonido_TocaChoque(void);
int Sonido_CalculaVolumen(long *left, long *right, int x, int y);
void Sonido_TocaTorch(Objeto *obj);
void Sonido_TocaSnor(Objeto *obj);
void Sonido_TocaMuerteObjeto(Objeto *o);
void Sonido_TocaEn(int n, int pitch, int x, int y);
void Sonido_TocaPitch(int n, int pitch);
void Sonido_TocaBats(void);
void Sonido_TocaArmaObjeto(Objeto *o, int a1);
void Sonido_TocaArmaTipo(int t);
void Sonido_TocaArmaKain(void);
void Sonido_TocaLlama(void);
void Sonido_TocaFlay(int x, int y);
void Sonido_TocaVictoria(void);
void Sonido_TocaExplosion(Efecto *o);
void Sonido_TocaFlayEfecto(Efecto *e);
void Sonido_TocaRecogida(unsigned char tipo);
void Sonido_TocaZombie(int x, int y);
void Sonido_TocaSuck(void);
void Sonido_TocaTrueno(void);
void Sonido_TocaTruenoLejano(void);
void Sonido_TocaLatidoEn(int x, int y);
void Sonido_TocaLatido(void);
void Sonido_TocaLatidoKain(void);
void Sonido_TocaMissile(int x, int y);
void Sonido_TocaClic(void);
void Sonido_TocaUnlock(void);
void Sonido_TocaHeridaKain(void);
void Sonido_PreparaSpu(void);
void Sonido_CierraSpu(void);
void Audio_PreparaVozUnVolumen(int unused, int pitch, int volume);
void Audio_PreparaVoz(int unused, int pitch, int volume, int volume_right);
void Sonido_CargaSuelto(char *name);
void Audio_EnciendeVoz(int volume, int pitch);

/* Pill.c */
void Pill_AvisoOrden(unsigned char status, unsigned char *result);
void Pill_AvanzaPeticion(void);
int Pill_PideLectura(int pos, unsigned char *destino, int sectores, void (*aviso)(int tamano));
int Pill_Abre(char *name);
void Pill_LeeSeguido(unsigned char *dest, int size);
int Pill_PideArchivo(char *name, void *dest, int unused, void (*aviso)(int tamano));
int Pill_HaTerminado(int n);
int Pill_CargaArchivo(char *name, void *dest, int unused);
int func_80059DF8(void);
int func_80059E00(void);
unsigned char *Pill_HashGrupo(unsigned char *name, unsigned long *out);
unsigned long Pill_HashNombre(unsigned char *name);
int Pill_BuscaArchivo(char *name);
void Pill_MueveLector(int pos);
void Pill_MuestraCola(void);
void func_8005A368(void);
void Pill_AvisoSector(unsigned char status, unsigned char *result);
int Pill_EmpiezaLectura(long n, unsigned char *dest, unsigned char mode);

void Pill_LiberaPrimera(int n);
void Pill_LeeSectores(int sectores, unsigned char *buf, int modo);
void Pill_ErrorFatal(void);
void Pill_ReiniciaCD(void);

/* Jefe_Preparacion.c */
void Jefe_Prepara(int a, int b);
void Jefe_CargaImagen(void);

/* Lzss.c */
int Lzss_LeeByte(unsigned char *p, int size, int *count);
void Lzss_Descomprime(unsigned char *src, int size, unsigned char *dst);

/* Audio.c */
int Audio_Empieza(int n, int tipo);
int Audio_Pausa(void);
int Audio_Calla(void);
int Audio_Reanuda(void);
int Audio_PoneVolumen(int left, int right);
int Audio_AvisoSpu(void);
int Audio_Desvanece(int a0, int a1, int n);
void Audio_Prepara(void);
void Audio_Rellena(void);

void Audio_Detiene(void);

/* Opciones_Menu.c */
void Opciones_AbreMenu(unsigned char a0);
void Opciones_CargaMenu(void);

void Opciones_DibujaMenu(void);
void Opciones_AbreVolumen(void);
void Opciones_CargaVolumen(void);
void Opciones_DibujaBarra(int n);
void Opciones_DibujaVolumen(void);
void Opciones_AbreVideos(void);
void Opciones_CargaVideos(void);
void Opciones_DibujaVideo(void);
void Opciones_DibujaSalir(void);
void Opciones_AbreBotones(void);
void Opciones_CargaBotones(void);
void Opciones_DibujaBotones(void);
void Opciones_AsignaBoton(long v, unsigned char b);
void Reloj_PoneColorLuz(void);
void Reloj_PoneTramo(void);
void Reloj_Avanza(void);
void Nupraptor_Avanza(void);
void Nupraptor_LanzaFila(void);
void Nupraptor_MueveFila(Efecto *e);
void Nupraptor_DibujaFila(Efecto *e, POLY_FT4 *p);
void Jefe_DibujaAparece(POLY_FT4 *p, int n, int flag);
void Jefe_DibujaDesvanece(POLY_FT4 *p, int n, int flag);
void Nupraptor_DaVueltaFilas(void);
int Nupraptor_FilaTocaAKain(int a, int b);
void Nupraptor_GolpeaConFila(Efecto *e);

/* Nupraptor_Corro.c */
void Nupraptor_ApagaEfectos(void);
void Nupraptor_LanzaCorro(void);
void Nupraptor_MueveCorro(Efecto *e);
void Nupraptor_DibujaCorro(Efecto *e, POLY_FT4 *p);
int Nupraptor_CorroTocaAKain(int x, int y);
void Nupraptor_GolpeaConCorro(int d);
void Nupraptor_DibujaSalto(Objeto *o, POLY_GT4 *p);
void Nupraptor_EmpujaAKain(void);
void Nupraptor_RecibeGolpe(Objeto *o, int n);

void Partida_LeeNombre(unsigned char n);

/* Partida_Menus.c */
void Partida_DibujaAviso(short a, short b, short c, short d, unsigned char e, unsigned char f, unsigned char g,
                         unsigned char h, unsigned char px, unsigned char py);
unsigned short Tarjeta_DaCifraSjis(unsigned char cifra);
unsigned char Tarjeta_LeeCifraSjis(unsigned short letra);
void Partida_Copia(unsigned char cargar);
int Partida_PreguntaAviso(int n);
unsigned char Partida_MuestraAviso(int n, unsigned char modo);
void Partida_DibujaEntrada(unsigned char n, unsigned char a1);
void Partida_EligeEntrada(unsigned char *n, unsigned char modo);
unsigned char Partida_EligeTarjeta(unsigned char *r, unsigned char modo);
unsigned char Partida_EligeArchivo(unsigned char *n, unsigned char cargar);
void Partida_DibujaCartel(unsigned char n);
void Partida_DibujaFondo(void);
void Partida_DibujaMenu(unsigned char n, unsigned char esperar);
signed char Partida_Reemplaza(unsigned char *n);
void Partida_MenuGuarda(void);
void Partida_PreparaPoligonos(void);
void Juego_CargaInicio(void);
void Partida_DibujaFranja(void);
void Juego_DibujaInicio(signed char n);
unsigned char Partida_MenuCarga(void);
unsigned char Juego_MuestraInicio(void);

void Marcador_Reinicia(unsigned char modo);
void Partida_EligeNombre(void);
unsigned int Partida_CalculaSuma(int entero);
unsigned int Partida_AvanzaCrc(unsigned int crc, int byte);
void Malek_Avanza(Objeto *obj);
int Kain_DaGolpeado(void);
void Malek_Empieza(void);
void Malek_AtiendeGolpe(Objeto *obj);
void Malek_RepiteAtaque(Objeto *o);
void Malek_SigueFase(Objeto *o);
void Malek_EmpiezaBarrido(void);
void Malek_AnimaBarrido(Efecto *e);
void Malek_GolpeaBarrido(long y, Efecto *e);
void Azimuth_DibujaSalto(Objeto *o, POLY_GT4 *p);
void Azimuth_DibujaAparece(Objeto *obj, POLY_GT4 *p);
void Azimuth_LlamaAyudante(int n);
void Azimuth_DibujaCaidaAyudante(Objeto *o, POLY_GT4 *p);
void Azimuth_CreaAyudante(Objeto *o, int n, int x, int y, int casilla);
void Azimuth_EsquivaEfectos(void);
void Moebius_Avanza(void);

/* Moebius.c */
void Moebius_LlamaAyudantes(Objeto *o);
void Moebius_SeVa(Objeto *o);
int Kain_EstaCerca(int x, int y, int n);
void Moebius_CuentaObjetos(void);
void Moebius_PreparaAyudantes(void);
void Moebius_Habla(void);
void Moebius_PoneEtapa(int n);

void Objeto_MandaA(Objeto *o, int x, int y, unsigned char d);
void Objeto_EmpiezaCaida(Objeto *o);
void Mortanius_Avanza(void);
void Mortanius_LlamaPrimeros(void);
void Mortanius_LlamaMas(void);
void Mortanius_CuentaAyudantes(void);
void Mortanius_LuchaSolo(void);
int Casilla_BuscaCercaDeKain(int *x, int *y, int r);
int Mortanius_DaRadio(int x0, int y0, int x1, int y1);
void Objeto_CentraEnCasilla(Objeto *obj);
void Objeto_BuscaHueco(void);
void Mortanius_Empieza(void);
void Elzevir_Avanza(Objeto *o);
void Elzevir_AvanzaAyudante(Objeto *o);
void Elzevir_LevantaMuerto(void);
void Elzevir_LlamaAyudante(void);
void Elzevir_RevientaAyudante(Objeto *obj, unsigned char v);
void Bane_Avanza(Objeto *o);
void Bane_PoneCharco(int x, int y);
void DeJoule_LanzaCorro(void);
void DeJoule_MueveCorro(Efecto *e);
void DeJoule_DibujaCorro(Efecto *e, POLY_FT4 *p);
int DeJoule_CorroTocaAKain(int y, int x);
int DeJoule_GastaProyectil(int x, int y);
int DeJoule_GastaCorro(int x, int y);
void DeJoule_GolpeaConCorro(int d);
void DeJoule_RecibeGolpe(Objeto *o, int d);
void DeJoule_ApagaCorro(void);
void DeJoule_EnciendeCorro(void);

/* Unspoken.c */
void Unspoken_Avanza(void);
void Unspoken_SeEsconde(void);
void Unspoken_Empieza(void);

void Unspoken_SacudeVista(void);

/* William.c */
void William_Empieza(void);
void William_AvisaCaida(Objeto *obj);
void William_Avanza(Objeto *o);

void Tarjeta_Inicia(void);

/* Tarjeta_Acceso.c */
void Tarjeta_AbreEventos(void);
void Tarjeta_CierraEventos(void);
void Tarjeta_MiraRanuras(void);
long Tarjeta_MiraPuerto(long chan);
signed char Partida_Lee(unsigned char cabecera);
void Tarjeta_ActivaEventos(void);
void Tarjeta_DesactivaEventos(void);
signed char Partida_Escribe(void);
long Tarjeta_EsperaSw(void);
long Tarjeta_EsperaHw(void);
void Tarjeta_ConsultaEventos(void);
long Tarjeta_PideEstado(long chan);

/* Tarjeta_Archivos.c */
signed char Tarjeta_Formatea(int n);
int Tarjeta_ListaArchivos(void);

void Resultados_Muestra(void);
void Resultados_Carga(void);
void Resultados_Dibuja(void);

/* Creditos.c */
void Creditos_Muestra(int otra);
void Creditos_DibujaFrases(int otra);
void Creditos_AnadeFrase(long *n, int a1);
void Creditos_EscribeTexto(unsigned char *s, int x, int y0, int alreves);
void Creditos_DibujaLetra(int c, int x, int y, int fuente);
void Creditos_CargaFondo(int otra);
int Creditos_MideTexto(unsigned char *s, int a1);
void Creditos_RellenaDatos(void);
void Partida_EscribeNombre(int n);

void Voz_EsperaCola(void);

/* Voz_Escenas.c */
void Voz_Encola(int v);
void Voz_EncolaAviso(int n);
void Voz_EncolaDeSeccion(void);
void Kain_DejaPiezas(void);
void Voz_SigueEscena(void);

void Objeto_PreparaEscena(Objeto *obj);
void Objeto_PoneCuadroInicial(Objeto *o);
void Imagen_CargaPowerup(void);
void Pantalla_PreparaMVP(void);
void Pantalla_MuestraMVP(void);
void Juego_PoneEtapa(int n);
void Juego_PoneValoresIniciales(void);

#endif
