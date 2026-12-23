# Otras versiones del juego

El proyecto reconstruye la americana (`SLUS_000.27`). Las demás se han comparado con ella para confirmar nombres y saber qué
cambió. `python3 tools/versiones.py OTRO.EXE` empareja las 769 funciones del juego sin contar las direcciones, y con
`--mensajes` enseña los textos que la americana no tiene. Ningún ejecutable ni PILL.BIG va a git.

| Versión | SHA-1 del ejecutable | Funciones iguales | PILL.BIG: archivos (idénticos a los americanos) |
|---|---|---:|---|
| Prototipo, 12 de julio de 1996 | `bef28e5d4832251d293e60b4e1fd3892b3e2ba44` | 179 | 2267 (1013) |
| Prototipo, 15 de julio de 1996 | `aa7835ef90d489b3a04a4aa094845aab0c3a1e44` | 179 | el mismo que el del día 12 |
| Prototipo, 16 de septiembre de 1996 | `e3256507e935ecb70311eaf83a29529a292614e4` | 480 | 2406 (1643) |
| Americana, `SLUS_000.27` | `7872fc3f11db95d92014b152e0e4c43372d93d9d` | 769 | 2321 |
| Japonesa, `SLPS_007.43` | `bd3f8bd2e26674b553eb0f79cb2ec47361ba8184` | 745 | no se tiene |
| PAL, `SLES_000.75` | `5ae1daf04a9250e2ac4012e56c51ced8eea205ce` | 762 | no se tiene |
| Evercade, `SLUS_000.27` | `ff32d70ac003f0efbad41fe1495554447caa580c` | 766 | 2321 (2316) |
| Windows, `KAIN.EXE`, 14 de agosto de 1997 | `4fbdb1cac57b3bda0faab466733fcc40119c3b4a` | otro procesador | 2572 (1823) |

Las fechas de los prototipos son las del nombre con el que se guardan; la de Windows, la que lleva el ejecutable.

## Qué cambia en cada una

**PAL.** Solo siete funciones:
- `main` pone el modo PAL (50 Hz) con `SetVideoMode`, y las que preparan la pantalla la bajan 28 líneas
  (`Pantalla_PreparaBuferes`, `Pantalla_MuestraFija`, `Video_Reproduce`). `Pantalla_BorraBuferes` borra una línea más.
- `Juego_Ejecuta` enseña `WARNING2.TIM` al empezar.
- En `Kain_AtiendeMando`, el botón del hechizo no hace nada mientras dura la ofrenda del altar (`g_altar`).
- No hay nada que compense los 50 Hz.

**Japonesa.** Lo del altar (también en `Juego_Ejecuta` y `Kain_OfreceEnAltar`) y `WARNING2.TIM`, y además:
- La pantalla de inicio tiene dos opciones en vez de tres.
- El suelo no hiere a Kain si ya no le queda vida (`Kain_SufreSuelo`).
- No se dicen algunas voces: la 0x20 de la lucha contra Bane y la 0x172 al caer Elzevir, y otras de `Voz_EncolaDeSeccion`.
- Cambian las letras de los créditos y los nombres de las partidas guardadas.

**Evercade.** Es la americana retocada: 3530 bytes distintos en el ejecutable y cinco imágenes (`KAINLOG2`, `HICONFIG`,
`LOCONFIG`, `STARTUP2` y `STARTUP3`). El inicio tiene dos opciones, y los créditos van comprimidos, con el código que los
descomprime metido en el sitio de los antiguos.

**Windows.** Las tablas de hechizos (`g_hechizo_datos`, `g_hechizo_coste`), daños (`g_formas_dano`), animaciones
(`g_animaciones`, `g_tipos_animaciones`) y luz (`g_reloj_colores`) son iguales, byte a byte.

**Prototipo de septiembre.** `g_formas_dano` y `g_hechizo_coste` ya son los definitivos. Lo que se retocó después:

| Qué | En septiembre | Al final |
|---|---|---|
| Duración del proyectil de SPWRACK (`g_hechizo_datos`) | 1000 | 30 |
| Duración del de CONTROL | 200 | 60 |
| Refuerzos de las batallas, modo 0 (`g_batalla_refuerzos`) | 100 y 40 | 1000 y 400 |
| Refuerzos, modo 1 | 200 y 100 | 2000 y 1000 |

**Prototipos de julio.** Los dos tienen el mismo PILL.BIG. Los mapas ocupan más (69136 bytes, y no 63584) y las tablas de
hechizos están ordenadas de otra forma. La luz de la noche (`g_reloj_colores`) era otra, sin el azul de la luna llena, que
en septiembre ya es la definitiva. El PILL.BIG guarda listas de los archivos del equipo: su carpeta era
`c:\pillars\game`.

## Lo que los prototipos confirman

Los prototipos conservan los mensajes de depuración. Los únicos nombres originales que salen son los de tres archivos,
`main.c`, `TILE.C` y `SPELLS.C`, y el de una función, `maintain_Audio_Hint`. Son de septiembre:

| Función | Mensaje |
|---|---|
| `Audio_Atiende` | `Audio Vista: main.c`, `NEW SONG: main.c`: iba en `main.c` |
| `Mapa_CargaSeccion` | `TILE.C: startred` (sic): iba en `TILE.C` |
| `Pantalla_QuitaVelo` | `SPELLS.C: startred`: iba en `SPELLS.C` |
| `Audio_Rellena` | `MONO Stopped (maintain_Audio_Hint)!`: probablemente se llamaba así |
| `Objeto_EligeAtaque` | `Summon Successful!`, `Summon Failed!`, `Undefined NPC Attack Type1` |
| `Objeto_Avanza` | `Unkown character AI State` (sic) |
| `Objeto_Desaparece` | `Death Voice Over : %d` |
| `Efecto_LanzaKain`, `Efecto_LanzaPoseido`, `Efecto_LanzaObjeto` | `Missile not fired!  No Free Missile Stuctures` (sic) |
| `Kain_MueveMurcielagos` | `Playing Flight Sequence: %s` |
| `Kain_Muere` | `Trying to Kill Kain the Sod Again!` |
| `Batalla_Empieza`, `Batalla_Prepara` | `Section Spawning for section! Interval = %d` |
| `Partida_Copia` | `This Load Game is Different From the Current Version!` |
| `Nupraptor_LanzaFila` (julio) | `NupPass = %d, NupWave = %d`: `g_nupraptor_fase` y `g_nupraptor_grupo` |
| `Pill_MuestraCola` | `Queue %d %d`: escribía las peticiones sin acabar. En la final se quitó el mensaje y quedó el recorrido vacío |
