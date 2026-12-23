# Cómo funciona el juego

Lo que se sabe de las reglas del juego, leído en el código. De aquí salen muchos de los nombres de
`docs/NOMBRES.md`. Cada dato dice en qué función se ve. Una "vuelta" es una pasada del bucle de
`Juego_Ejecuta`. Los números de las tablas tienen nombre en el código (`FORMA_LOBO`, `HECHIZO_HATE`...): están en
`include/constantes.h`.

## Kain

`g_kain->forma` dice qué arma lleva o en qué está convertido. El sprite se llama por la armadura y el arma
(`BLK_REG.SHA`, `Sprite_LeeKain`). El daño es el de cada golpe de la serie (tabla `g_formas_dano`, en `src/Kain_Dano.c`; `Kain_GolpeaObjeto`).

| `FORMA_` | N.º | Sprite | Daño por golpe | Otras cosas |
|---|---:|---|---|---|
| `ESPADA` | 0 | `REG` | 2, 2, 2, 4 | |
| `MAZA` | 1 | `MAC` | 1 | Del segundo golpe en adelante, aturde |
| `HACHA` | 2 | `AXE` | 2, 2, 2; girando, 8 | Sin hechizos (`Marcador_DibujaElegido`). Si se sigue pulsando el golpe, más de cinco veces, gira y da a los de alrededor (`Kain_GolpeaAlrededor`) |
| `ESPADA_FUEGO` | 3 | `FLM` | 8, 8, 8, 16 | Los que mata arden |
| `ESPADA_ALMAS` | 4 | `SOL` | la vida del enemigo | El primer golpe gasta tanta energía como vida quita. Los demás quitan 5. Sin hechizos |
| `LOBO` | 5 | `KAINWOLF` | 5, 5 | Lobo: el doble de rápido. De noche y con luna llena, ocho veces más daño |
| `NIEBLA` | 6 | `MIST` | | Niebla: casi ningún golpe le da. Más lento |
| `MURCIELAGO` | 7 | murciélago | | Viaja entre las balizas (`Kain_MueveMurcielagos`) |
| `DISFRAZ` | 8 | `DISGUISE` | | Disfraz: la gente no lo persigue (`Objeto_PersigueSiVe`) |
| `PROLOGO` | 9 | `WKAIN` | 1, 1, 1, 1, 1 | Kain al empezar la partida (`Kain_EmpiezaPrologo`). Cuando muere así, sigue con `FORMA_ESPADA` (`Kain_Muere`), salvo si han cambiado `CONCEPT.TIM` (`docs/SPRITES.md`) |
| `POSEIDO` | 10 | el del otro | la fuerza del otro | Mueve a otro personaje. Su cuerpo espera donde estaba (`Kain_EntraEnObjeto`, `Kain_VuelveASuCuerpo`) |

De noche hace 1 de daño más (`Reloj_PoneTramo`).

| `ARMADURA_` | N.º | Sprite | Qué hace |
|---|---:|---|---|
| `HIERRO` | 0 | `IRON2` | Nada especial |
| `HUESO` | 1 | `BONE2` | Los personajes de `CLASE_NO_MUERTO` no lo persiguen. Cada golpe le quita 2 más |
| `CAOS` | 2 | `CHAS2` | El daño lo recibe quien le golpea (`Kain_RecibeGolpe`) |
| `CARNE` | 3 | `FLSH2` | Bebe solo la sangre de los que mata (`Particula_Avanza`). Cada golpe le quita 5 más |
| `ESPECTRAL` | 4 | `WAD2` | Con energía, los golpes hacen la mitad y también gastan energía (`g_armadura_espectral`) |

### Vida y energía

- Pierde 1 de vida cada 651 vueltas, solo por el paso del tiempo (`Juego_Ejecuta`).
- Recupera 1 de energía, más `regeneracion`, tres veces cada 651 vueltas (`Kain_GastaEnergia`). No la recupera si está
  convertido en lobo, niebla o disfraz: esas formas la gastan (`g_formas_gastan`). La niebla, 1 cada 31 vueltas; el
  disfraz y el lobo, más despacio. Al llegar a 0 vuelve a su forma.
- La vida y la energía tienen un tope que sube de 10 en 10 con lo que recoge, hasta 400 (`Inventario_RecogeDelSuelo`).
- Veneno (`Kain_SufreVeneno`): −10 de vida cada 240 vueltas. Lo quita ANTITOXN, y beber sangre buena lo baja a la mitad.
- Al beber (`Particula_Avanza`), la sangre depende del personaje (`Objeto.sangre`): `SANGRE_NEGRA` quita vida,
  `SANGRE_VERDE` la da pero envenena, `SANGRE_AZUL` da energía y las demás dan vida.
- Las fuentes de sangre (`PERSONAJE_FUENTE`) dan algo la primera vez, según su sección (`Particula_AtiendeObjeto`): 0 a 2, un
  nivel más; 3 a 5, más `regeneracion`; 6 y 7, protección contra las partículas del tiempo que hieren; 8, BEGUILE.

## Hechizos y objetos que se usan

Los nombres son los de sus archivos `.SDR` (`Sprite_CargaProyectil` y `Sprite_CargaHechizo`). `g_hechizo` es el elegido;
los hechizos gastan energía (`g_hechizo_coste`) y los objetos, cargas (`g_hechizo_cargas`). Los costes, los proyectiles
(`g_hechizo_datos`) y cuáles actúan sobre Kain (`g_hechizo_propio`) están en `src/Hechizo_Reglas.c`. La vida que quita cada proyectil: SPDEATH 1500, PUTRESCE 50, IMPLODE 30,
BLDGOUT y FLAY 10, y ENERBOLT 5. Los demás no hieren.

| N.º | `HECHIZO_` | Coste | Qué hace | Función |
|---:|---|---:|---|---|
| 0 | HATE | 80 | Los enemigos se atacan entre ellos durante 600 vueltas (`g_hate`). Contra un jefe no se puede | `Hechizo_AnimaPropio` |
| 1 | STUN | 20 | Aturde a uno | `Hechizo_AturdeObjeto` |
| 2 | SPWRACK | 60 | Kain mueve a otro, con el doble de vida y de fuerza | `Hechizo_PoseeDoble` |
| 3 | BLDGOUT | 30 | Hiere, y saca la sangre si la tiene | `Hechizo_AlcanzaObjeto` |
| 4 | BLSHOWER | 50 | Mata a todos los que se ven | `Hechizo_MataTodos(1)` |
| 5 | SPDEATH | 40 | Hiere, y si mata hace desaparecer al enemigo | `Hechizo_RemataObjeto` |
| 6 | LIGHT | 10 | Da luz durante 1200 vueltas (`g_light`) | `Hechizo_AnimaPropio` |
| 7 | LITENING | 70 | Ocho rayos. Bajo techo no se puede | `Hechizo_PreparaRayos` |
| 8 | REPEL | 50 | Casi ningún golpe quita vida y los proyectiles vuelven el doble de rápido, 1280 vueltas (`g_repel`) | `Efecto_Rebota` |
| 9 | ENERBOLT | 5 | Un disparo | `Hechizo_AlcanzaObjeto` |
| 10 | SLOWCHAR | 30 | Deja quieto a uno durante 600 vueltas | `Hechizo_ParalizaObjeto` |
| 11 | CONTROL | 50 | Kain mueve a otro. La energía se gasta al alcanzarlo | `Hechizo_PoseeObjeto` |
| 12 | TELEPORT | 0 | Lleva a Kain a la sección 11 del mapa 6. Pregunta antes, y hay sitios donde no se puede (`Mapa_MiraTeleport`) | `Hechizo_HaceTeleport` |
| 13 | FLAY | cargas | Hiere, y si mata lo despelleja | `Efecto_GolpeaObjeto` |
| 14 | DEATHMIX | cargas | Mata a todos los que se ven, cada uno de una manera al azar | `Hechizo_MataTodos(0)` |
| 15 | IMPLODE | cargas | Hiere a los de las 7 x 7 casillas de alrededor | `Efecto_Avanza` |
| 16 | PUTRESCE | cargas | Hiere. El que muere alcanza a los de al lado y deja una mancha: quien la pisa, muere | `Efecto_PreparaMancha` |
| 17 | ENERBANK | cargas | Llena la energía, y un rato los hechizos no gastan (`g_enerbank`) | `Hechizo_LlenaEnergia` |
| 18 | RESTORE | cargas | Un tercio de la vida máxima. Si Kain muere y queda uno, lo levanta con un quinto, sin veneno y con 240 vueltas en las que parpadea y no recibe golpes | `Hechizo_CuraVida`, `Kain_Muere` |
| 19 | ANTITOXN | cargas | Cura el veneno | `Hechizo_CuraVeneno` |
| 20 | STOPTIME | cargas | Los personajes van a un cuarto de su velocidad durante 600 vueltas (`g_stoptime`) | `Hechizo_FrenaObjetos` |

`Inventario_Da(n)` reparte lo que Kain consigue según el número: 0 a 12, hechizos; 13 a 31, objetos (de 21 en adelante no
se gastan); 32 a 36, armas, y 37 a 41, armaduras (`EQUIPO_`); 43 a 46, las formas de murciélago, lobo, disfraz y niebla
(`DA_FORMA_`). Con 48 o más llama a `Juego_PoneEtapa`, que deja la partida como si se hubiera llegado a un punto: parece para
pruebas de sus autores.

### El altar

En `CASILLA_ALTAR` sale un aviso, y si el jugador acepta, Kain da tres cuartos de su vida (30 por lo menos) a cambio
de un objeto, que depende de la última cifra de la sección: 10 FLAY, 5 DEATHMIX, 10 IMPLODE, 10 PUTRESCE, 5 ENERBANK, 2
RESTORE, 10 ANTITOXN o 5 STOPTIME (`Kain_OfreceEnAltar`). Si llega dentro de otro cuerpo, el que muere es el otro, y le
dan 99.

## La historia

`Plano_PoneObjetivo` marca en el mapa a dónde hay que ir, y solo cambia hacia delante. El orden (`OBJETIVO_`) y los nombres
salen de los vídeos de llegada (`docs/VIDEO.md`):

| Orden | Destino | Cuándo se marca |
|---:|---|---|
| 1 | los Pilares | al llegar al mapa 6 (`Voz_EncolaDeSeccion`) |
| 2 | Nupraptor | en los Pilares, después del vídeo `ACT4` |
| 3 | Malek | al conseguir el objeto 27 |
| 4 | el Oráculo | al vencer a Malek (`Malek_EmpiezaBarrido`) |
| 5 | Vorador | con el vídeo `ACT7` |
| 6 | Eden | con el vídeo `ACT8` |
| 7 | Avernus | al conseguir el objeto 24 |
| 8 | Willendorf | al conseguir el objeto 25 |

Para acabar, Kain deja en los Pilares seis objetos: 21, 22, 24, 25, 27 y 28. Cada uno enciende una señal
(`Kain_DejaPiezas`). Hay dos finales, según cuál de los dos últimos
objetos coja: con el 59, el vídeo `ACT18`, y con el otro, `ACT17` (`Inventario_Da`). Detrás van los créditos.

## Mapa

- **Casillas especiales** (`Casilla_Activa`): llevan a otro sitio, dicen una voz, enseñan una imagen o aplican una regla.
- **Reglas** (`Regla_Aplica`): cambian el valor de una casilla, como una puerta o un resorte. Algunas solo valen en las
  noches de luna llena (`Regla_RevisaLuna`).
- **Señales** (`g_senales`): un bit cada una. Una regla o la muerte de un personaje las cambian (`Senal_Cambia`), y de ellas
  dependen otras casillas. Cuando se cumplen las condiciones de la sección, `Senal_CompruebaFinal` enciende la última.
- **Zonas** (`Zona_Empuja`, `Zona_Golpea`, `Zona_Activa`): bloques que se empujan o se rompen, si Kain tiene bastante nivel, y
  sitios que guardan cosas. Cada una dice con qué formas se rompe y cuántos golpes aguanta; las que solo rompe el hacha
  salen volando. Pueden soltar hasta tres recogidas.
- **Balizas de murciélago** (`CASILLA_BALIZA`): al pisarlas quedan apuntadas y con `FORMA_MURCIELAGO` se vuela a
  cualquiera. Caben 25; con más, el juego escribe en la consola de depuración `BAD ASS MINOR BAT ERROR!`. Bajo techo no
  se puede volar, y al llegar al mapa 44 se acaba para siempre (`g_puede_volar`).
- **Lo que ya se ha hecho** se apunta con un bit por objeto y se guarda en la partida (`docs/PARTIDA.md`):
  `g_objetos_quitados`, `g_recogidas_hechas`, `g_zonas_abiertas`, `g_casillas_hechas` y `g_reglas_puestas`.

## Reloj y tiempo

`Reloj_Avanza` suma un cuarto de hora cada 601 vueltas (3001 con STOPTIME). `g_hora` va de 0 a 95 y empieza al mediodía.

| `g_tramo_dia` | N.º | Horas |
|---|---:|---|
| `TRAMO_NOCHE` | 0 | de 22 a 6 |
| `TRAMO_AMANECER` | 1 | de 6 a 8 |
| `TRAMO_DIA` | 2 | de 8 a 20 |
| `TRAMO_ANOCHECER` | 3 | de 20 a 22 |

- `g_dias` cambia a medianoche y `g_dia_luna`, al mediodía. La fase de la luna es `g_dia_luna` entre 8 (el resto): 4 es luna
  llena (`LUNA_LLENA`), y esa noche suena el aullido `HOWL05` a cada hora.
- Cada mediodía hay 20 posibilidades de 100 de que empiece una tormenta (`g_tormenta`). Dura de 20 a 95 cuartos de hora, y lo que
  cae depende del mapa (`g_tiempo`): lluvia, nieve o fuego. Bajo techo no cae nada, pero se oyen los truenos y los
  relámpagos se ven por las ventanas.
- La luz de cada cuarto de hora está en `src/Reloj_PoneColorLuz.c` (`g_reloj_colores`): de día, 16 en los tres colores. De noche,
  rojo 6, verde 8 y azul 10; con luna llena, el azul sube a 18, y anochece y amanece un poco distinto.
- La lluvia y la nieve hieren a Kain de vez en cuando: 1 posibilidad de 1000 en cada vuelta, y le quitan 2 de vida, salvo
  que tenga su protección (`resiste_lluvia` y `resiste_nieve`), que dan las fuentes de las secciones 7 y 6. El fuego
  (`TIEMPO_FUEGO`) solo lo hiere si lleva una armadura distinta de la primera.

## Trucos

`Mando_Lee` busca tres secuencias de botones mientras se juega, y al acabar una llama a `Juego_HaceTruco`. Las tres acaban
igual: cuadrado, círculo, arriba, abajo, derecha, izquierda.

| `TRUCO_` | Empieza por | Qué hace |
|---|---|---|
| `VIDEOS` | izquierda, derecha | Deja ver todos los vídeos en las opciones |
| `VIDA` | arriba, derecha | Toda la vida |
| `ENERGIA` | derecha, derecha | Toda la energía |

El primero tiene otro efecto: las casillas especiales de `ESPECIAL_VIAJE_TRUCO` solo llevan a su sitio si es el último
truco que se ha hecho (`Casilla_Activa`). No se ha mirado en qué mapas están.

Entre un botón y el siguiente hay que soltar el que está pulsado: las secuencias (`g_trucos_botones`, en
`src/Juego_Transiciones.c`) llevan un 0 en medio. En los prototipos de julio y septiembre solo
está la de los vídeos; las otras dos no aparecen.

## Batallas (mapa 44)

En las secciones 21, 31 y 41 luchan dos bandos, y Kain en medio. Al llegar de fuera a la 41, el modo es 0; al entrar en otra
batalla toca el siguiente, hasta el 2 (`g_batalla_modo`; `Mapa_CargaSeccion` y `Batalla_Prepara`):

| Modo | Empiezan | Refuerzos del bando 0 | Refuerzos del bando 1 |
|---:|---|---:|---:|
| 0 | tres del bando 0 y dos del 1 | 1000 | 400 |
| 1 | uno en medio de la vista y tres de cada bando | 2000 | 1000 |
| 2 | seis del bando 1 | 0 | 10000 |

Los que se alejan de la vista desaparecen y otros entran por el borde (`Objeto_CreaEnBorde`). Quién es del bando 1 lo dice
`g_bando1_tipos`. Las dos tablas están en `src/Batalla_Reglas.c`. Según los mapas de PILL.BIG, luchan estos sprites:

| Sección | Bando 0: el Ejército de la Última Esperanza | Bando 1: el ejército de Nemesis |
|---:|---|---|
| 41 | 48 | 54 |
| 31 | 19 y Ottmar (32) | 55 |
| 21 | 19 | 55 y 56 |

El del bando 0 es el de Willendorf, que manda Ottmar. Nemesis es William el Justo.

El orden es 41, 31 y 21, y encaja con los modos: el que empieza en medio de la vista en el modo 1 es el segundo del bando 0
(`Batalla_CreaPrimero`), y solo la sección 31 tiene segundo: Ottmar. Sus refuerzos son siempre del 19 (`Objeto_CreaEnBorde`).

## Jefes (mapa 5)

Las luchas contra los jefes están todas en el mapa 5, cada una en su sección. `Jefe_Prepara` pone en `g_jefe` cuál toca
(`JEFE_`), y el código reconoce a cada jefe por el número de su sprite (`PERSONAJE_`). Los nombres salen de la lista de
sprites y del orden de la historia que dio quien lleva el proyecto, y cada uno se ha comparado con lo que hace el código.
Van en el orden de la historia:

| Jefe | `g_jefe` | Sección | Sprite | Cómo se ve en el código que es él |
|---|---:|---|---:|---|
| Nupraptor | 1 | 0 | 17 | Carga `NUPPIES.TIM`. Sus filas y sus corros llevan el 17 como lanzador (`Nupraptor_LanzaFila`, `Nupraptor_LanzaCorro`) |
| Malek | 4 | 1 | 66 | Carga `MALEKS.TIM`. El 66 es a quien empuja Kain (`Kain_GolpeaObjeto`) y quien barre la sala (`Malek_EmpiezaBarrido`). Al vencerlo, el objetivo pasa a ser el Oráculo |
| DeJoule | 9 | 20 | 64 | Se llega con el vídeo `ACT10`, después de la escena de los cuatro guardianes. El 64 es el de los corros (`DeJoule_RecibeGolpe`) y se queja con voz de mujer (`Sonido_TocaGolpeObjeto`) |
| Bane | 9 | 20 | 50 | El otro de esa lucha, que en la historia es contra los dos: salta por la sala y deja charcos (`Bane_Avanza`). Su dibujo lleva las mismas astas que el 193 de la escena |
| Azimuth | 2 | 2 | 51 | El 51 es quien salta de sitio (`Objeto_DibujaSegunTipo`) y se queja con voz de mujer. Su caída acaba la lucha |
| Elzevir | 3 | 7 | 25 | El 25 es quien levanta a sus ayudantes (`Objeto_Anima`) y pide otro con cada golpe (`Kain_GolpeaObjeto`) |
| William (Guillermo) | 10 | 21 | 78 | Su arma suena como la espada de almas (`SONIDO_SOUL`) y da luz azul: es la Soul Reaver (`Sonido_TocaArmaObjeto`). Sus voces, 0x10B a 0x10E, van seguidas entre la escena con Moebius (sección 31) y la lucha |
| Moebius | 5 | 3 a 6 y 16 | 157 | El 190, que habla con William, dice las voces 0xC1 a 0xC3, que siguen a las de esta lucha (0xBB a 0xC0), y tiene las mismas animaciones que el 157. Solo ellos dos tienen ese ataque |
| Mortanius | 7 | 10 | 67 | Al 67 el código no lo da por muerto cuando cae (`Objeto_Avanza`), y se levanta dos veces (`Mortanius_LuchaSolo`). Cuando ya no puede, el vídeo `ACT15B` lleva a la lucha siguiente |
| Unspoken (un Hylden) | 8 | 12 | 173 | Es la última lucha: al caer sale la pantalla de guardar y el vídeo `ACT16` (`Unspoken_Avanza`) |

El número 6 de `g_jefe` no lo usa nadie. Así es cada lucha:

| Jefe | Cómo es la lucha |
|---|---|
| Nupraptor | Lanza filas de nueve fuegos que cruzan la sala y, después del cuarto golpe, corros de cuatro que giran a su alrededor y salen rectos. Tras cada golpe salta a otro sitio. Al sexto cae |
| Malek | No pierde vida: lo empuja el golpe que remata una serie, y a los tres empujones cae. A la tercera caída vuelve a su sitio y, cuando Kain se aleja, barre la sala con dos filas |
| DeJoule y Bane | A DeJoule la protege un corro de 8 fuegos y, desde el primer golpe o la caída de Bane, otro de 16. Un hechizo de Kain que toque un fuego lo apaga un rato. Al segundo golpe cae. Bane salta de un sitio a otro y deja charcos que hieren. REPEL, que para los golpes de todos los demás, solo deja los suyos en la mitad (`Kain_RecibeGolpe`) |
| Azimuth | Si un proyectil se le acerca a 4 casillas, desaparece y sale en otro sitio. Trae ayudantes, dos a la vez como mucho |
| Elzevir | Tiene cuatro ayudantes que solo la espada de fuego quita del todo; cuando falta alguno, va a levantar otro. Con cada golpe que recibe manda uno que persigue a Kain y revienta al alcanzarlo o a las 600 vueltas |
| William | En la sección 31, una escena: habla con Moebius, que desaparece, y William se va. En la 21, la lucha: su caída enciende una señal |
| Moebius | Cinco etapas, una por sección. En las tres últimas, si Kain se acerca, trae ayudantes (tres, uno y uno); sin ellos, se marcha. El de la sección 16 es el falso Kain. Al vencerlo Moebius se va, vuelve a salir en otro sitio y basta un golpe para acabar (vídeo `ACT14B`) |
| Mortanius | Empieza con dos ayudantes, que van trayendo a otros diez. Cuando caen los dos lucha solo, hace aparecer otros que mueren al momento cerca de Kain y se levanta dos veces (vídeo `ACT15B`) |
| Unspoken | Está a la vista 250 vueltas y escondido otras 250, y reaparece al lado de Kain. Si lo empujan, se esconde enseguida (vídeo `ACT16`) |

## Personajes

`Objeto.tipo` dice qué personaje es, y es el número de su sprite: `Sprite_CargaPersonaje` carga `CHARnnnn.SHA`. Tienen
nombre los que se sabe quiénes son (`PERSONAJE_`). `g_tipos_animaciones` da las nueve animaciones de cada uno: cuando dos
números comparten las que no tiene nadie más, son el mismo personaje.

| Personaje | Sprite | Qué se sabe |
|---|---|---|
| Nupraptor, Azimuth, Elzevir, Mortanius y Unspoken | 17, 51, 25, 67 y 173 | Los de sus luchas |
| Malek | 66 y 195 | El 66, en su lucha. El 195, en la escena de los cuatro guardianes: es el que aparece el último (`Objeto_SaltaAlAzar`) |
| DeJoule | 64 y 194 | El 64, en su lucha, y el 194 en la escena |
| Bane | 50 y 193 | El 50, en la lucha, y el 193 en la escena. Llevan las mismas astas en la cabeza |
| Anarcrothe | 192 | Solo sale en la escena. Sería el que trae a Malek y se va (`Voz_SigueEscena`; deducción) |
| Vorador | 38 | Solo tiene la animación de estar en su sitio, y ninguna sección lo pone de personaje: no lucha |
| William | 78 y 46 | El 78, en su lucha. El 46 es del bando 1 (`g_bando1_tipos`), aunque ningún mapa del 44 lo usa: sale en los mapas 1, 45, 47, 48, 49 y 59. Tienen iguales todas las animaciones menos una |
| Moebius | 157 y 190 | El 157, en su lucha, y el 190 en la escena con William (`William_Avanza`). Tienen las mismas animaciones |
| Falso Kain | 149 | Es el ayudante que Moebius llama en la sección 16: allí la plantilla 1 es el 149 (`Moebius_LlamaAyudantes`), y su dibujo es el de Kain. Tiene 500 de vida |
| Ottmar | 32 y 133 | El 32 lucha en las secciones 2 y 11 del mapa 41 y en la 31 del 44. El 133, con la misma armadura, solo sale en la sección 12 del mapa 41, donde se oyen las voces 0xCF a 0xD1. La del 32 al morir, 0xD2, es la siguiente |
| Soldados de la Última Esperanza | 19 y 48 | El ejército de Willendorf (lo dice quien lleva el proyecto). Armadura blanca; el 19, espada y escudo, y el 48, dos espadas. Son el bando 0 de las batallas |
| Soldados de Nemesis | 28, 43, 45 y 54 a 57 | Son el bando 1 (`g_bando1_tipos`). El 54, el 55 y el 56 los reconoce quien lleva el proyecto; los otros llevan la misma armadura roja y negra |
| Muñecos de Elzevir | 39 y 40 | Los cuatro que levanta. Caen y se vuelven a levantar, también fuera de esa lucha (mapas 1 y 43) |
| Osito de Elzevir | 168 | Un oso de peluche que persigue a Kain y revienta |
| Demonio morado | 143 | Los ayudantes de Azimuth. Solo salen en su lucha |
| Esqueleto | 73 | Los ayudantes de Mortanius; también en el mapa 18 |
| Zombis | 9 y 63 | Escondidos hasta que Kain entra en su zona; entonces se levantan (`Objeto_AcechaEnZona`). El 63, gris, tiene voz de mujer y vuelve a levantarse después de caer |
| El asesino de Kain | 198 | Acude cuando Kain cae en el prólogo y lo remata (`Kain_Muere`) |
| Fuente de sangre | 137 | `Kain_AgarraFuente` |
| Altar | 138 | Sale cuando Kain ofrece el cuerpo de otro (`Kain_EmpiezaSacrificio`) |

Los dibujos se ven con `tools/sha.py`. El sitio de cada uno sale de `Mapa.personajes`, que dice los sprites de cada sección
(`docs/MAPAS.md`), en los 585 mapas de PILL.BIG.

La escena de los cuatro guardianes es la de la sección 0 del mapa 31 (`Voz_SigueEscena`): hablan tres, y el último trae al
cuarto y después se va. Los números 192 a 195 no tienen más que la animación de estar en su sitio, y son cuatro seguidas
(28 a 31).

### Los demás

De los otros no se sabe el nombre, si es que lo tienen. Los que el código trata aparte llevan en `include/constantes.h` el
de lo que se ve en su dibujo, y la voz, la sangre y los ataques se han mirado en los mapas:

| Personaje | Sprite | Qué hace |
|---|---|---|
| Ariel | 58 | Es la única de los Pilares (sección 0 del mapa 63), donde Kain oye sus voces y deja las piezas. Es un fantasma de mujer al que nada hiere. También está en la sección 14 del mapa 5 |
| Mujeres que atacan | 7 y 8 | De granate y de turquesa |
| Mujeres que no atacan | 83, 87, 90, 92 y 95 | Vestidas de amarillo, azul, rosa, verde y a cuadros |
| Presos encadenados | 99 a 113 | Se les puede beber la sangre sin aturdirlos (`Kain_Agarra`). Del 107 al 112 son mujeres |
| Gente dormida | 158 a 163 | En su cama. Lo mismo, y los golpes no los empujan |
| Sombra | 10 | Todo su dibujo es del color 15, el de las sombras. Los hechizos que deshacen los cuerpos no valen con ella |
| Lanzadores de cuchillos | 27, 117, 125 y 153 | De blanco, rojo, marrón y morado |
| Perro de fuego, bruto de la antorcha y monjes | 21, 31, 126 y 191 | Su ataque es fuego: suena como el de Kain y da luz naranja (`Sonido_TocaArmaObjeto`). A los monjes les sale de un libro |
| Demonio verde | 35 | Su segundo ataque es un chorro de gas |
| Demonio gris | 36 | Lanza un rayo |
| Espantapájaros | 72 | Lanza sus cuervos. Los golpes no lo empujan |
| Espectros | 154, 155 y 169 | Naranja, morado y gris. Disparan, y el morado, además, crea espectros naranjas |
| Tentáculos, púas y lanzasangre | 6, 77 y 61 | Disparan los tres. El 77 suelta sus púas a los ocho lados a la vez |
| Muñeco que dispara | 187 | El mismo dibujo que el 39. Está sobre todo en el mapa 43, como ellos |
| Esqueletos rojos | 184 a 186 | De espada, de alfanje y escudo y de hacha. Se levantan después de caer |
| Esqueleto verde | 172 | Mortanius los hace aparecer cerca de Kain: revientan enseguida y lo hieren si está al lado |
| Creadores | 128 a 130 | No se ven ni se les puede herir: van poniendo soldados morados (22, 41 y 42) en el mapa 20 |
| Babosa verde | 152 | En los mapas solo hace de creador, invisible como los de arriba: pone babosas pequeñas (151) |
| Bolas de pinchos | 114 y 124 | Hieren a Kain al tocarlas, y no mueren como los demás que revientan (`Objeto_MiraCasilla`) |
| Hachas que giran | 118 y 134 a 136; 178 a 181 | Asoman por arriba, por abajo, por la izquierda y por la derecha de una pared. Las cuatro segundas giran al revés |
| Hoja del poste | 119 | Gira alrededor del 131, un poste con una calavera: están siempre en las mismas secciones |
| Flechas y fuego | 120 a 122; 141, 142 y 144 | Trampas que disparan en una sola dirección |
| Plantas | 123 y 145 | La primera echa gas; la segunda, un pincho a cada lado |
| Bola roja | 139 | Dispara, pero no está en ningún mapa |

Cada uno tiene su proyectil (`PROYECTIL_`), y se ve cuál es de dos maneras: el código dice qué personaje lo lanza
(`Objeto_Dispara`) y, cuando Kain posee a uno, qué lanza él (`Kain_Animacion.c`).

Los que el código no distingue siguen con su número. Por el dibujo, son: hombres armados (0 a 5, 12, 16, 22, 24, 26, 29, 30,
37, 41, 42, 62, 164, 165, 182, 183 y 188), soldados blancos (20, 47, 49, 52, 53 y 166), un abanderado rojo (44), lobos
(13 y 14), demonios (23 y 34), una bestia negra (33), mujeres (59, 60 y 167), esqueletos (74, 75 y 156), babosas (18, 150 y
151), un espectro (15), gente de los pueblos (79 a 98, menos las cinco mujeres), estatuas (146 a 148), pinchos que salen por
cada lado (174 a 177) y otros sueltos. No están en ningún mapa el 44, 62, 132, 139, 140, 146, 166, 179 ni 189, y los números
170, 196, 197 y 199 no tienen sprite.

## Fallos del juego original

Se dejan como están, porque el ejecutable tiene que salir igual:

- `Particula_PreparaTiles` prepara 0x300 cuadros en `g_tiles_sangre`, que solo tiene sitio para 0x200, y escribe encima de lo
  que viene detrás. Lo hace al arrancar (`main`), antes de que haya nada en ese sitio.
- `Kain_DibujaHumo`, con su parámetro `rojo`, cambia el color de otro polígono (`g_poli_ondas`) en vez del suyo. Nadie lo llama
  con `rojo`.
- `Hechizo_Usa` mira `g_hechizo_propio[g_hechizo == HECHIZO_STUN]`: el corchete está mal cerrado. Lee siempre la primera entrada, que
  vale 1, y por eso no pasa nada.
- `Pill_LeeSeguido` copia más bytes de los que le piden. Al arrancar, el índice de PILL.BIG se sale así 2452 bytes de su sitio
  (`docs/PILL_BIG.md`); tampoco se nota, por lo mismo.
- `Elzevir_LevantaMuerto` no comprueba si ha encontrado a alguien: sin ninguno, escribe detrás de la tabla de objetos.
- `Objeto_Avanza` solo dice las voces de la muerte de Ottmar en la sección 21 del mapa 44, y él está en la 31. En los
  prototipos de julio de 1996 sí estaba en la 21: al moverlo, la condición se quedó atrás (`docs/VERSIONES.md`).
- El giro de las hachas quita 8 y no 2: es el golpe 5, y su fila de `g_formas_dano` solo llega al 4, así que lee el primer golpe de
  la espada de fuego (`Kain_GolpeaObjeto`). Los pasos (`g_golpes_pasos`) y el daño del giro están puestos en el 4, que no se usa.
- Los creadores de enemigos (128 a 130 y 152) no usan su propia casilla: `Objeto_CreaCerca` pregunta si el tipo está entre 128 y
  130 y a la vez es 152, que no puede ser. Debía de ser un "o". Por eso los enemigos salen al azar a su alrededor.
- El giro de las hachas no golpea arriba a la izquierda: `Kain_GolpeaAlrededor` mira siete direcciones de las ocho (`i < 7`).
- El ataque de William tiene un número mal escrito en su lista de cuadros (`g_personajes_lista_ataca[41]`): 25, 26, **37**, 28, 29.
  Tendría que ser 27; el ataque solo tiene 29 cuadros, así que durante un paso sale uno de otra animación. Le pasa al 46, al 47 y
  al 78. La fila es igual en todas las versiones miradas, también en los prototipos.
- El ataque de DeJoule (64) dura 27 pasos y su lista tiene 24, y el del 117 y el 125 dura 39 y la suya tiene 35. En los que faltan
  se dibuja el último cuadro de la animación de antes (`Objeto_Anima`).
- `Kain_CalculaCuadros` lee una entrada de más de `g_kain_listas`. No se nota: nadie usa el resultado.
- Las cartas de los tesoros que saltan de algo al abrirlo se quedan a medio camino de lado: `Recogida_DibujaObjeto` da solo 14
  pasos, y mira la altura paso a paso (`g_salto_y[c]`), pero lo que se mueve de lado, cada dos (`c >> 1`), como las demás
  recogidas, que dan 28. Parece un descuido.
- Dos funciones con fallos a las que nadie llama. `Kain_DaGolpeado` lee una entrada de más de su tabla `giro` (basura de la
  pila) al acabar cada fila de tres casillas, así que las filas segunda y tercera pueden no ser las de delante, y si una
  casilla cae fuera del mapa, su bucle no acaba nunca. `Particula_HayPixelEnCuadrado` lee de un puntero sin iniciar.
