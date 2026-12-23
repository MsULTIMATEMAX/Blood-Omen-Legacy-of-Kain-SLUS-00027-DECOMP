# Audio .FAG y canciones SONGxx.VAG (fase 5)

Comprobado con el PILL.BIG real. Para escuchar uno: `python3 tools/fag.py ruta/a/PILL.BIG AV0001.FAG build/av0001.wav`
(el WAV es audio del juego: no va a git).

## Formato

Un `.FAG` es **un solo sonido en ADPCM de la SPU sin cabecera**: el mismo formato de datos que lleva un `.VAG` detrás de sus 48 bytes de cabecera. Las canciones `SONG00.VAG`-`SONG10.VAG` usan el mismo formato aunque se llamen `.VAG` (no empiezan por `VAGp`).

- Bloques de 16 bytes: byte 0 = filtro (nibble alto) y desplazamiento (nibble bajo); byte 1 = banderas; 14 bytes con 28 muestras de 4 bits.
- El primer bloque es de silencio (`00 02 00 00 ...`, o con banderas 0).
- El último bloque con sonido lleva la bandera `1` (fin). Le sigue un bloque mudo con la bandera `5`, y el resto son ceros hasta un múltiplo de 2048 bytes.
- 67 archivos tienen además un inicio de bucle (banderas `4`/`6`).

Evidencia en los datos: ningún bloque de los 423 archivos (412 `.FAG` y 11 canciones) usa un filtro mayor que 4. Al decodificar `AV0001.FAG` sale una señal sin ninguna muestra saturada (nivel medio 4980, pico 31163).

| Archivos | Cantidad | Nombre | Frecuencia |
|---|---|---|---|
| `AVnnnn.FAG` | 365 | número de 4 cifras | 11025 Hz |
| `DESnn.FAG` | 47 | número de 2 cifras | 11025 Hz |
| `SONGnn.VAG` | 11 | número de 2 cifras | 22050 Hz |

Frecuencias confirmadas también de oído: `AV0001.FAG`, `DES00.FAG` y `SONG00.VAG` decodificados con `tools/fag.py` suenan a velocidad normal.

## Rutinas

| Función | Papel | Evidencia |
|---|---|---|
| `Audio_Empieza(n, tipo)` | Pone en marcha un audio (`src/Audio.c`) | Escribe las cifras de `n` dentro de `SONG00.VAG` (`AUDIO_MUSICA`), `AV0000.FAG` (`AUDIO_VOZ`) o `DES00.FAG` (`AUDIO_FICHA`), y lo busca en PILL.BIG con `Pill_BuscaArchivo` (prefijo `GAME/`). Apaga la voz 21 de la SPU (`SpuSetKey(0, 0x200000)`), prepara `SpuSetIRQ` y pone a cero el estado del streaming. La llaman 10 funciones. |
| `Audio_PreparaVoz(?, pitch, volumen)` | Prepara la voz 21 de la SPU | Rellena una estructura `SpuVoiceAttr` y llama a `SpuSetVoiceAttr`: voz `0x200000` (21), máscara `0xFF93`, volumen izquierdo y derecho, **pitch en +0x14**, dirección `g_spu_audio` en +0x1C, modos 1/1/3 y sl 15. |
| | Frecuencia | `Audio_Empieza` le pasa pitch `0x800` para las canciones y `0x400` para `AV`/`DES`. En la SPU, 0x1000 = 44100 Hz, así que 0x800 = 22050 Hz y 0x400 = 11025 Hz. |
| `Audio_CalculaVolumenes` | Calcula los volúmenes (en C) | Voces: `g_volumen_voz = g_ajustes[VOLUMEN_VOCES] × 0xA3`; canciones: `g_volumen_musica = g_ajustes[VOLUMEN_MUSICA] × 0xA3`. Aplica el de la música con `Audio_PoneVolumen(música, música)`. `g_ajustes` son los dos volúmenes que se eligen en las opciones (`Opciones_AbreVolumen`). |
| `Audio_Atiende` | Decide qué suena ahora (en C, `src/Juego_Varios.c`) | Una vez por vuelta: sigue cargando lo que suena (`Audio_Rellena`), le baja el volumen si se está apagando (`g_apaga_volumen`), pasa a la siguiente voz de la cola `g_voces` (de `VOZ_FICHA` en adelante, `DES`; las demás, `AV`) tras una espera al azar, o repite la canción `g_cancion`. |
| `Audio_Rellena` | Sigue con el audio en streaming (en C) | Rellena por turnos las dos mitades (0x6800 bytes, 13 sectores) del búfer de la SPU: pide la lectura de `PILL.BIG`, marca el principio y el final del bucle en los bloques ADPCM, los sube y pone la interrupción en la mitad recién subida. `g_audio_paso` (0 a 6) es el paso. Cuando la voz 21 calla, pasa a la siguiente de la cola. |
| `Opciones_AbreVolumen` | Menú del volumen (en C) | Ajusta los dos valores de `g_ajustes`, de 0 a 100. Al soltar el botón suena una muestra: `SONIDO_CHOIR2` o `GAME/MUSTEST.VAG`. |
| `Voz_PoneDes(n)` | Pone la voz `DESnn.FAG` número `n` (en C) | Si suena algo (`g_audio_activo`), lo detiene con `Audio_Detiene` y llama a `Audio_Empieza(n, AUDIO_FICHA)`. |
| `Audio_Detiene` y `Audio_Calla` | Detienen el audio en streaming (en C) | Apagan la voz 21 (`SpuSetKey(SPU_OFF, 1 << 21)`) y la interrupción de la SPU, y ponen a cero el estado. |
| `Audio_AvisoSpu` | Probablemente la interrupción de la SPU durante el streaming (en C) | Desactiva y vuelve a activar `SpuSetIRQ`; si `g_audio_queda > 0` marca `g_audio_pide`, y si no, apaga la voz 21. |

## Efectos de sonido

Son dos archivos. `src/Sonido.c` (0x8004FED8-0x800593B4, 62 funciones) lleva los efectos y las voces de la SPU: sus funciones leen `g_voz_spu` (la voz actual) y `g_efectos_leido` con `$gp`. `src/Audio.c` (0x8005AC3C-0x8005B924, 9 funciones) lleva el audio en streaming.

| Función | Papel |
|---|---|
| `Sonido_CambiaVoz(?, pitch, izq, der, voz)` | Cambia volumen y pitch de una voz (en C). |
| `Sonido_ApagaVoz(voz)` | Apaga una voz (en C). |
| `Sonido_SuenaVoz` | ¿Está sonando la voz actual? (en C). |
| `Sonido_ApagaTodo` | Apaga las voces 0 a 16 que estén sonando (en C). |
| `Sonido_Toca(n, pitch, izq, der)` | Reproduce el efecto `n` en la siguiente voz (0 a 16, en rotación), con la dirección en la SPU `g_efectos_spu[n]`. Si suena una voz hablada (`g_audio_tipo`), a un cuarto del volumen (en C). |

## Qué son `AV` y `DES`

Los dos son voces, y pasan por la misma cola (`Voz_Encola`): por debajo de 0x200 (`VOZ_FICHA`) el número es el de un `AV`, y de
ahí en adelante, el de un `DES` (`Audio_Atiende`).

- `AV`: lo que se dice durante la partida. Los piden las casillas especiales, las recogidas, las muertes...
- `DES`: la descripción de cada cosa que consigue Kain. Suena la primera vez que la coge (`Inventario_Da`) y al abrir su ficha
  en el inventario (`Inventario_AbreFicha`).

## Cómo se tocan los efectos de sonido (en C)

- `Sonido_CargaTodos` lee `ALL.VAG` (44 efectos seguidos) y `Sonido_CargaPocos`, `SMALL.VAG` (11 de ellos). Los dos copian cada efecto a la SPU con `Sonido_SubeSiguiente(nombre, n)`, que no usa el nombre: por él se sabe qué suena en cada `n`, y de él salen los `SONIDO_` de `include/constantes.h`. El efecto 44 (`SONIDO_TRUENO`) se carga aparte: `Sonido_CargaTrueno` elige al azar de `THN1.VAG` a `THN4.VAG` y `Sonido_CargaCafe` pone `COFFEE.VAG`.
- `Sonido_TocaEnVoz(n, pitch, left, right, voz)` toca el efecto `n` (dirección `g_efectos_spu[n]` en la SPU) en una voz.
- `Sonido_Toca(n, pitch, left, right)` pasa a la voz siguiente (`g_voz_spu`, de 0 a 16) y llama a la anterior, a un cuarto del volumen si está hablando una voz (`g_audio_tipo`).
- Las dos son funciones `inline` en `src/Sonido.c`: el original las metió dentro de cada función que las usa, y también las guarda sueltas.
- Muchas funciones del módulo son solo `Sonido_Toca(efecto, pitch, g_volumen_voz, g_volumen_voz)`, y otras calculan antes el volumen según la distancia con `Sonido_CalculaVolumen`.
- `Sonido_CalculaVolumen(&left, &right, x, y)` (volumen según la distancia) también es `inline`: las funciones que van detrás en el archivo la llevan dentro; las de antes la llaman con `jal`. La suelta y todas las copias coinciden.
