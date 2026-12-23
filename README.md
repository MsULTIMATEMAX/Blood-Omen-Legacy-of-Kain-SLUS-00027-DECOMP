# Blood Omen: Legacy of Kain (SLUS-00027) DECOMP

<p align="center">
  <img src="docs/imagenes/portada.jpg" height="420" alt="Portada de Blood Omen: Legacy of Kain: Kain levanta su espada frente a un enemigo con cuernos">
  <img src="docs/imagenes/ilustracion.jpg" height="420" alt="Ilustración de Blood Omen: Legacy of Kain: los ojos de Kain entre hojas afiladas, sobre calaveras y fuego">
</p>

Reconstrucción en C, legible y comentada, del código de **Blood Omen: Legacy of Kain** para PlayStation (versión americana, `SLUS-00027`, 1996). Al compilarla con las herramientas de su época sale un ejecutable **idéntico al original, byte a byte**.

[![ejecutable](docs/insignias/resultado.svg)](#cómo-se-reconstruye-el-ejecutable) [![código del juego](docs/insignias/juego_codigo.svg)](docs/PROGRESO.md) [![funciones del juego](docs/insignias/juego_funciones.svg)](docs/PROGRESO.md)

```text
IDENTICO 7872fc3f11db95d92014b152e0e4c43372d93d9d
```

> [!IMPORTANT]
> Este repositorio **no contiene el juego**: ni ejecutables, ni imágenes, ni sonidos, ni textos sacados de él. Las dos ilustraciones de arriba solo sirven de presentación y no salen de sus archivos. Para compilarlo hace falta **tu propia copia** de `SLUS_000.27`.

## Contenido

- [Qué es esto](#qué-es-esto)
- [Estado del proyecto](#estado-del-proyecto)
- [Empezar](#empezar)
- [Cómo se reconstruye el ejecutable](#cómo-se-reconstruye-el-ejecutable)
- [El compilador original](#el-compilador-original)
- [Cómo es el código](#cómo-es-el-código)
- [Las partes del juego](#las-partes-del-juego)
- [Lo que se ha descubierto](#lo-que-se-ha-descubierto)
- [Otras versiones](#otras-versiones)
- [Carpetas](#carpetas)
- [Herramientas](#herramientas)
- [Documentación](#documentación)
- [Cómo trabajar en él](#cómo-trabajar-en-él)
- [Preguntas frecuentes](#preguntas-frecuentes)
- [Agradecimientos](#agradecimientos)
- [Créditos y aviso legal](#créditos-y-aviso-legal)

## Qué es esto

Un juego se escribe en un lenguaje que se puede leer (aquí, C) y un compilador lo convierte en instrucciones para el procesador. El disco solo trae esas instrucciones. **Decompilar** es recorrer el camino al revés: leer las instrucciones y volver a escribir el C del que pudieron salir.

En una decompilación **byte a byte** no basta con que el código haga lo mismo. Se compila y se compara con el original: tiene que salir el mismo archivo, con los mismos 626 688 bytes en el mismo orden. Eso es lo que da confianza en el resultado, porque un error que cambie una sola instrucción se nota al momento.

La comparación no lo demuestra todo. Dos formas de escribir algo pueden dar los mismos bytes, y los nombres y los comentarios no dejan rastro en el ejecutable. Por eso:

- los **nombres** son de este proyecto, no de los autores del juego, y cada uno lleva apuntada la prueba en la que se basa;
- lo que solo es una **suposición** se dice («probablemente», «deducción»);
- los **fallos del original** se conservan y se explican, no se corrigen.

Sirve para entender cómo funciona el juego por dentro, para hacer herramientas que traten bien sus archivos y como punto de partida para otros proyectos.

## Estado del proyecto

| Archivo | Qué es | Progreso |
|---|---|---|
| `SLUS_000.27` | El código del juego | ![código](docs/insignias/juego_codigo.svg) ![funciones](docs/insignias/juego_funciones.svg) |
| `SLUS_000.27` | Las librerías de Sony (no son código del juego: se quedan en ensamblador) | ![código](docs/insignias/librerias_codigo.svg) ![funciones](docs/insignias/librerias_funciones.svg) |

Lo mismo, por cada parte del juego, está en [Las partes del juego](#las-partes-del-juego). Las insignias las dibuja `tools/progreso.py` después de compilar y comparar.

En detalle:

| Parte | Estado |
|---|---|
| Código del juego | **769 de 769 funciones en C** (410 444 bytes), sin ensamblador dentro y sin ningún `goto` |
| Tablas y variables del juego | En C, menos el icono de las partidas guardadas y las frases del final y de los créditos: son material del juego y se sacan de tu copia |
| Librerías de Sony (PsyQ 3.5) | 380 funciones (73 640 bytes) en ensamblador, que también se saca de tu copia. 371 están identificadas por su nombre |
| Nombres de funciones | 765 de 770 (las del juego y el arranque). De las del juego quedan cuatro sin nombre, que no llama nadie |
| Nombres de variables | 827 de 879. Las demás no influyen en nada |
| Números con nombre | 746 constantes (`FORMA_LOBO`, `HECHIZO_REPEL`, `CASILLA_ALTAR`...) |

El trabajo se ha hecho por fases, cada una con una meta que se puede comprobar:

| Fase | Meta | |
|---:|---|:---:|
| 1 | Separar el ejecutable en ensamblador y volver a montarlo idéntico | ✅ |
| 2 | Delimitar el código y los datos, y reconocer las librerías de Sony | ✅ |
| 3 | Averiguar el compilador y sus opciones | ✅ |
| 4 | Las primeras 20 funciones en C | ✅ |
| 5 | Las rutinas de los archivos: `PILL.BIG`, audio, sprites | ✅ |
| 6 | Todo el código del juego en C, sin trucos | ✅ |
| 7 | Nombres con pruebas para funciones, variables, campos, números y archivos | casi acabada |

Las librerías de Sony se quedan como están: no son código del juego.

## Empezar

### Qué hace falta

- **Linux de 64 bits en un PC (x86-64)** con `apt`: se usa en Ubuntu 24.04. En Windows debería valer WSL con Ubuntu, pero no se ha probado.
- `git`, `python3` con `venv`, `cpp` (viene con `gcc`) y permiso para instalar paquetes.
- Conexión a internet la primera vez.
- Tu copia de **`SLUS_000.27`**, el ejecutable que está en el disco americano. Su SHA-1 tiene que ser:

  ```text
  7872fc3f11db95d92014b152e0e4c43372d93d9d
  ```

### Preparar

```bash
sudo apt-get install -y git gcc python3 python3-venv
```

```bash
git clone https://github.com/MsULTIMATEMAX/Blood-Omen-Legacy-of-Kain-SLUS-00027-DECOMP.git && cd Blood-Omen-Legacy-of-Kain-SLUS-00027-DECOMP
```

```bash
bash tools/setup.sh /ruta/a/tu/SLUS_000.27
```

`setup.sh` instala las binutils de MIPS, crea un entorno de Python en `.venv`, descomprime los compiladores de `vendor/` y copia tu ejecutable a `disks/`. Se puede repetir sin miedo: se salta lo que ya está hecho. Al final llama a `check_env.sh`, que revisa cada pieza y escribe `OK` o `FALLA`.

### Compilar y comprobar

```bash
bash tools/baseline.sh
```

Tarda unos segundos y la última línea dice el resultado:

- `IDENTICO 7872fc3f…`: lo compilado es igual que tu ejecutable.
- `DIFERENTE: …`: no lo es, y dice en qué byte empieza la primera diferencia.

El ejecutable reconstruido queda en `build/main.exe`.

### Si algo falla

| Mensaje | Qué hacer |
|---|---|
| `FALTA SLUS_000.27` | Pasa la ruta de tu copia a `setup.sh`, o ponla a mano en `disks/SLUS_000.27` |
| `FALLA binutils mipsel` | Instala `binutils-mipsel-linux-gnu` con `apt-get` |
| `FALLA splat` | Borra `.venv` y repite `setup.sh` |
| `FALLA gcc …` | Los compiladores son programas de Linux para PC (x86): en ARM no arrancan sin un emulador |
| `DIFERENTE` sin haber tocado nada | Mira con `sha1sum disks/SLUS_000.27` si tu copia es la americana. Otras versiones no sirven aquí |

## Cómo se reconstruye el ejecutable

```mermaid
flowchart LR
    X["Tu SLUS_000.27"] --> S["splat"]
    Y["config/main.yaml<br/>qué hay en cada posición"] --> S
    S --> A["asm/<br/>librerías y datos sueltos"]
    C["src/*.c<br/>el juego"] --> CC["gcc 2.6.3"]
    CC --> M["maspsx<br/>imita a ASPSX 2.34"]
    M --> AS["as"]
    A --> AS
    AS --> L["ld"]
    L --> E["build/main.exe"]
    E --> R{"¿Mismo SHA-1?"}
    X --> R
    R -->|sí| OK["IDENTICO"]
    R -->|no| NO["DIFERENTE"]
```

1. **splat** corta tu ejecutable según `config/main.yaml`. De ahí salen las librerías de Sony y los pocos datos que no están en C.
2. Cada archivo de `src/` pasa por el compilador de entonces, y **maspsx** adapta su resultado como lo hacía el ensamblador de Sony.
3. El enlazador lo pone todo en su sitio y el resultado se rellena con ceros hasta un múltiplo de 2048 bytes, como el original.
4. Se comparan los dos SHA-1. **Ese es el único criterio de éxito del proyecto.**

Así queda el ejecutable en la memoria de la consola:

| Direcciones | Contenido |
|---|---|
| `0x80010000`-`0x80012F0C` | Datos de solo lectura: textos, tablas locales y tablas de saltos |
| `0x80012F0C`-`0x80077258` | Código del juego: 769 funciones. La primera es `main` |
| `0x80077258`-`0x80089310` | Librerías de Sony: 380 funciones |
| `0x80089310`-`0x800A8198` | Tablas y variables con valor inicial |
| `0x800A8198`-`0x801F6B68` | Variables que empiezan a cero: el mapa, los sprites, los búferes... |

## El compilador original

El ejecutable no dice con qué se hizo. Se averiguó compilando varias funciones con cada combinación posible hasta que solo una familia las daba todas idénticas:

| Pieza | Valor |
|---|---|
| Compilador | gcc 2.6.3 (la 2.6.0 da lo mismo en todo lo probado) |
| Ensamblador | ASPSX 2.34, el de Sony, imitado con maspsx |
| Opciones | `-O2 -G8` |
| Librerías | PsyQ 3.5: es la versión con la que más bytes coinciden (74 136) |

La prueba se puede repetir con `bash tools/compilador/comprobar.sh`. maspsx se usa con dos reglas corregidas, porque en dos casos ponía una instrucción de espera que el ensamblador de Sony no pone; están explicadas en [`tools/maspsx_corregido.py`](tools/maspsx_corregido.py).

## Cómo es el código

Unas 35 000 líneas en 434 archivos: 414 con funciones y 20 que solo tienen tablas. Los nombres están en español y dicen a qué parte pertenece cada cosa: `Prefijo_QuéHace` para las funciones y `g_` delante para las variables globales.

Una función pequeña ([`src/Azar_Entre.c`](src/Azar_Entre.c)):

```c
/* 0x800158B8: numero aleatorio entre min y max, ambos incluidos. */
int Azar_Entre(int min, int max)
{
    return rand() % (max - min + 1) + min;
}
```

Cada función lleva delante su dirección en el ejecutable y una explicación. Los números que significan algo tienen nombre, y los datos se leen por sus campos (`g_kain->teleport == TELEPORT_NO`), sin direcciones sueltas.

**El reparto en archivos** tampoco viene en el ejecutable. Dos funciones comparten archivo solo si hay una prueba de que iban juntas: una copiada dentro de otra, una variable que solo se puede leer así desde su propio archivo, un texto compartido... Hay 39 archivos con varias funciones, y [`docs/MODULOS.md`](docs/MODULOS.md) dice la prueba de cada uno.

**Lo que no se admite**, aunque dé los mismos bytes: ensamblador dentro del C, variables inútiles, condiciones constantes y otros trucos que nadie habría escrito. Lo revisa `tools/normas.py`. La única rareza de ese tipo, una copia que no se usa en `Video_AvisoTira`, está marcada y explicada en [`docs/VIDEO.md`](docs/VIDEO.md).

## Las partes del juego

El prefijo de cada función dice de qué parte es:

| Parte | Prefijos | Qué hay | Progreso |
|---|---|---|---|
| Bucle principal | `Juego`, `Pantalla`, `Mando`, `Azar`, `Memoria` | El arranque, cada vuelta del juego, los dos búferes de dibujo, los botones y los trucos | ![código](docs/insignias/parte_bucle_codigo.svg)<br>![funciones](docs/insignias/parte_bucle_funciones.svg) |
| Archivos y disco | `Pill`, `Lzss`, `Imagen` | `PILL.BIG`, la descompresión y las imágenes TIM | ![código](docs/insignias/parte_archivos_codigo.svg)<br>![funciones](docs/insignias/parte_archivos_funciones.svg) |
| Dibujo | `Sprite`, `Paleta`, `Poligono`, `Escena`, `Luz`, `Camara` | Los sprites, los colores, el orden en que se dibuja y la luz de cada casilla | ![código](docs/insignias/parte_dibujo_codigo.svg)<br>![funciones](docs/insignias/parte_dibujo_funciones.svg) |
| Kain | `Kain` | Moverse, golpear, cambiar de forma, beber sangre y morir | ![código](docs/insignias/parte_kain_codigo.svg)<br>![funciones](docs/insignias/parte_kain_funciones.svg) |
| Personajes | `Objeto` | Cómo se mueven, persiguen, atacan y mueren todos los demás | ![código](docs/insignias/parte_personajes_codigo.svg)<br>![funciones](docs/insignias/parte_personajes_funciones.svg) |
| Hechizos y efectos | `Hechizo`, `Efecto`, `Particula` | Los 21 hechizos y objetos que se usan, los proyectiles, la sangre y la lluvia | ![código](docs/insignias/parte_hechizos_codigo.svg)<br>![funciones](docs/insignias/parte_hechizos_funciones.svg) |
| Mundo | `Mapa`, `Casilla`, `Regla`, `Senal`, `Zona`, `Recogida`, `Reloj`, `Plano` | Las secciones, puertas y resortes, lo que se recoge, el día y la noche, y el mapa del jugador | ![código](docs/insignias/parte_mundo_codigo.svg)<br>![funciones](docs/insignias/parte_mundo_funciones.svg) |
| Batallas y jefes | `Batalla`, `Jefe`, `Nupraptor`, `Malek`, `DeJoule`, `Bane`, `Azimuth`, `Elzevir`, `William`, `Moebius`, `Mortanius`, `Unspoken` | Cada lucha tiene su propio código | ![código](docs/insignias/parte_jefes_codigo.svg)<br>![funciones](docs/insignias/parte_jefes_funciones.svg) |
| Audio y vídeo | `Sonido`, `Audio`, `Voz`, `Video` | Los efectos, las canciones, la cola de voces y los `.STR` | ![código](docs/insignias/parte_audio_codigo.svg)<br>![funciones](docs/insignias/parte_audio_funciones.svg) |
| Menús | `Marcador`, `Inventario`, `Opciones`, `Partida`, `Tarjeta`, `Resultados`, `Creditos` | Lo que se ve alrededor de la partida y la tarjeta de memoria | ![código](docs/insignias/parte_menus_codigo.svg)<br>![funciones](docs/insignias/parte_menus_funciones.svg) |
| Depuración | `Depura` | Medidas de tiempo y textos que dejaron los autores | ![código](docs/insignias/parte_depuracion_codigo.svg)<br>![funciones](docs/insignias/parte_depuracion_funciones.svg) |

La tabla de todos los nombres, con la dirección y la explicación de cada uno, está en [`docs/NOMBRES.md`](docs/NOMBRES.md).

## Lo que se ha descubierto

Leer el código permite saber las reglas exactas. Algunos ejemplos (hay muchos más en [`docs/JUEGO.md`](docs/JUEGO.md); **destripa la historia**):

- **La sangre se acaba sola:** Kain pierde 1 de vida cada 651 vueltas del bucle, solo por el paso del tiempo.
- **La noche ayuda:** de noche hace 1 de daño más. Convertido en lobo y con luna llena, ocho veces más.
- **La luna es de verdad:** el juego cuenta los días, y hay luna llena una noche de cada ocho. Algunas puertas solo se abren entonces.
- **El tiempo es azar:** cada mediodía hay 20 posibilidades de 100 de que empiece una tormenta.
- **Protección de `CONCEPT.TIM`:** el juego suma los datos de esa imagen, y si alguien la ha cambiado, se comporta de otra forma después del prólogo ([`docs/SPRITES.md`](docs/SPRITES.md)).
- **Un fallo escondido:** al leer el índice de `PILL.BIG` se copian 2452 bytes de más. No se nota, porque lo que pisan se prepara después ([`docs/PILL_BIG.md`](docs/PILL_BIG.md)).
- **Un mensaje de los autores:** con demasiadas balizas de murciélago, escribe `BAD ASS MINOR BAT ERROR!` en la consola de depuración.

### Los formatos de sus archivos

| Archivo | Qué es | Explicado en |
|---|---|---|
| `PILL.BIG` | El contenedor con casi todo: 2321 archivos que se buscan por un número calculado a partir de su nombre | [`docs/PILL_BIG.md`](docs/PILL_BIG.md) |
| `.CMP` y `.CTM` | Los 586 mapas y sus 500 texturas, comprimidos con LZSS | [`docs/MAPAS.md`](docs/MAPAS.md) |
| `.SHA`, `.SHD`, `.SDR`, `.SDP`, `.SDT`, `.ALL` | Los sprites y las hojas de dibujos | [`docs/SPRITES.md`](docs/SPRITES.md) |
| `.FAG`, `.VAG`, `.VAE` | Voces, canciones y efectos | [`docs/AUDIO.md`](docs/AUDIO.md) |
| `.STR` | Los vídeos, y cuándo sale cada uno | [`docs/VIDEO.md`](docs/VIDEO.md) |
| Partida guardada | Qué hay en cada byte del bloque de la tarjeta | [`docs/PARTIDA.md`](docs/PARTIDA.md) |

## Otras versiones

Se reconstruye la americana. Las demás se han comparado con ella para confirmar nombres y saber qué cambió:

| Versión | Funciones iguales, de 769 |
|---|---:|
| Prototipos del 12 y del 15 de julio de 1996 | 179 |
| Prototipo del 16 de septiembre de 1996 | 480 |
| **Americana, `SLUS_000.27`** | **769** |
| Japonesa, `SLPS_007.43` | 745 |
| Europea (PAL), `SLES_000.75` | 762 |
| Evercade | 766 |
| Windows, `KAIN.EXE`, 1997 | otro procesador; coinciden las tablas de reglas comparadas |

Los prototipos conservan mensajes de depuración que nombran tres archivos originales (`main.c`, `TILE.C` y `SPELLS.C`). Los SHA-1 y los cambios de cada versión están en [`docs/VERSIONES.md`](docs/VERSIONES.md).

## Carpetas

```text
Blood-Omen-Legacy-of-Kain-SLUS-00027-DECOMP/
├── src/        el código del juego en C
├── include/    estructuras, variables, prototipos y constantes
├── config/     qué hay en cada posición del ejecutable, y la prueba de cada nombre
├── docs/       cómo funciona el juego, sus formatos y cómo se consigue que el código coincida
├── tools/      preparar, compilar, comparar y revisar
├── vendor/     copias de las herramientas públicas que se usan
│
│   Estas se crean en tu ordenador y nunca van a git:
├── disks/      tu ejecutable
├── asm/        el ensamblador que saca splat
├── build/      el resultado
├── toolchain/  los compiladores descomprimidos
└── .venv/      el entorno de Python
```

Por dónde empezar a leer: [`src/Juego_Ejecuta.c`](src/Juego_Ejecuta.c) es el bucle del juego; [`include/variables.h`](include/variables.h), sus estructuras; [`include/constantes.h`](include/constantes.h), los números con nombre.

## Herramientas

Las de todos los días:

| Orden | Para qué |
|---|---|
| `bash tools/setup.sh [ejecutable]` | Prepara el ordenador |
| `bash tools/baseline.sh` | Compila todo y dice si es idéntico |
| `bash tools/check_env.sh` | Revisa las herramientas, las normas, los nombres y que no haya datos del juego en git |
| `python3 tools/cuales.py` | Tras compilar, qué funciones han cambiado y dónde |
| `python3 tools/progreso.py --md` | Actualiza [`docs/PROGRESO.md`](docs/PROGRESO.md) y las insignias |

Para ver los archivos de tu copia (lo que sale es material del juego: déjalo en `build/`):

| Orden | Para qué |
|---|---|
| `python3 tools/pill.py PILL.BIG > build/pill.tsv` | Lista lo que hay dentro |
| `python3 tools/sha.py PILL.BIG CHAR0000.SHA build/char.png` | Pasa un sprite a PNG |
| `python3 tools/fag.py PILL.BIG AV0001.FAG build/voz.wav` | Pasa una voz a WAV |
| `python3 tools/versiones.py OTRO.EXE --mensajes` | Compara otra versión de PlayStation |

Para trabajar en el código:

| Herramienta | Para qué |
|---|---|
| `tools/cc.sh` y `tools/cmpfunc.py` | Compilar un archivo y comparar una función |
| `tools/nombres.py` | Cambiar un nombre en todo el proyecto y guardar su prueba |
| `tools/constantes.py` | Poner nombre a los números |
| `tools/modulo.py` | Buscar qué funciones iban en el mismo archivo |
| `tools/cabecera.py` | Escribir `include/funciones.h` |
| `tools/avisos.py` y `tools/normas.py` | Tipos que no casan y trucos que no se admiten |
| `tools/formas.py` y `tools/cerca/cerca.py` | Probar muchas formas de escribir un trozo hasta que coincida ([guía](tools/cerca/README.md)) |

## Documentación

| Documento | Qué cuenta |
|---|---|
| [`JUEGO.md`](docs/JUEGO.md) | Las reglas: formas, armaduras, hechizos, historia, jefes, personajes y trucos |
| [`NOMBRES.md`](docs/NOMBRES.md) | Todas las funciones y variables, con su dirección y su explicación |
| [`MODULOS.md`](docs/MODULOS.md) | Los archivos de `src/` y la prueba de que sus funciones iban juntas |
| [`PILL_BIG.md`](docs/PILL_BIG.md), [`MAPAS.md`](docs/MAPAS.md), [`SPRITES.md`](docs/SPRITES.md), [`AUDIO.md`](docs/AUDIO.md), [`VIDEO.md`](docs/VIDEO.md), [`PARTIDA.md`](docs/PARTIDA.md) | Los formatos |
| [`VERSIONES.md`](docs/VERSIONES.md) | Los prototipos y las demás ediciones |
| [`LIBRERIAS.md`](docs/LIBRERIAS.md) | Qué librerías de Sony hay y cómo se reconocieron |
| [`PROGRESO.md`](docs/PROGRESO.md) | Las cuentas |
| [`COINCIDIR.md`](docs/COINCIDIR.md) | Cómo conseguir que el código coincida, con ejemplos de este juego |

## Cómo trabajar en él

1. Crea una rama y haz **un cambio pequeño**.
2. Ejecuta `bash tools/baseline.sh`. Si no dice `IDENTICO`, el cambio no vale, aunque el código parezca mejor.
3. Ejecuta `bash tools/check_env.sh`. No puede salir ningún `FALLA`.
4. Apunta en `docs/` lo que hayas aprendido y abre el pull request.

Reglas que no cambian:

- **Nada del juego va a git**, ni entero ni a trozos. `.gitignore` y `check_env.sh` ayudan, pero mira siempre lo que subes.
- **No se inventan nombres.** Sin una prueba, una función se queda como `func_XXXXXXXX`. Los nombres se ponen con `tools/nombres.py`, que guarda la prueba en `config/nombres.txt`.
- **No se copia** código del SDK de Sony ni de proyectos con una licencia que no lo permita.
- **No se arreglan los fallos del original:** se explican en un comentario.

## Preguntas frecuentes

**¿Puedo jugar con esto?**
No por sí solo. Lo que sale es el mismo ejecutable que ya tienes; los mapas, los dibujos y el sonido siguen en tu disco.

**¿Es un port para PC?**
No. El código sigue siendo el de la PS1 y llama a las librerías de Sony, que manejan su hardware. Un port tendría que sustituirlas por código propio que haga lo mismo en la otra máquina. No hace falta pasarlas a C para eso.

**¿Puedo cambiar el código y probarlo?**
Compila, y `baseline.sh` dirá `DIFERENTE`, como es lógico. Pero el proyecto está pensado para salir idéntico: no se ha comprobado que funcione bien si algo cambia de tamaño y mueve lo que va detrás.

**¿Para qué sirve si el resultado es igual que el original?**
El resultado es la prueba; lo valioso es el código que se puede leer.

**¿Los nombres son los originales?**
No, salvo que un documento diga lo contrario. El ejecutable final no los trae.

**¿Sirve otra versión del juego?**
Para compilar, no. Solo la americana con el SHA-1 de arriba.

## Agradecimientos

- A mi amigo **Ryan**: sin él, este proyecto no hubiera sido posible.
- A mi amigo **Pedro** y a **[legacyofkain.es](https://legacyofkain.es)**, por haberme inspirado a adentrarme en este juego.

## Créditos y aviso legal

El proyecto usa estas herramientas públicas. Las de `vendor/` van sin cambios y cada una con su licencia ([`vendor/LEEME.md`](vendor/LEEME.md)):

- [splat](https://github.com/ethteck/splat) y [spimdisasm](https://github.com/Decompollaborate/spimdisasm): separar el ejecutable.
- [old-gcc](https://github.com/decompals/old-gcc) (GPL): los compiladores de la época.
- [maspsx](https://github.com/mkst/maspsx): imitar el ensamblador de Sony.
- [m2c](https://github.com/matt-kempster/m2c), [asm-differ](https://github.com/simonlindholm/asm-differ) y [decomp-permuter](https://github.com/simonlindholm/decomp-permuter): primeras versiones en C y comparaciones.
- [psx_psyq_signatures](https://github.com/lab313ru/psx_psyq_signatures): reconocer las librerías.

La herramienta BloodPill, de Pavel Timofeyev, sirvió de referencia para los mapas; no se ha copiado nada de ella.

Este es un proyecto de aficionados, sin relación con los autores, los editores ni los dueños de los derechos del juego, ni con Sony. Los nombres y las marcas son de sus propietarios. Las ilustraciones de portada pertenecen a sus autores y a los dueños de los derechos del juego (la segunda lleva la firma de Ruddell), y se muestran solo para identificarlo. No se distribuye ningún archivo del juego: consigue tu copia de forma legal.
