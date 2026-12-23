# cerca.py: ayuda con las funciones casi iguales

Sirve para las funciones de `docs/PENDIENTES.md`: las que ya hacen lo mismo que
el original, pero no dan los mismos bytes.

Compila con las mismas herramientas que `tools/cc.sh`, coloca la funcion en su
direccion real y la compara con el ejecutable. Prueba varias a la vez, sin
reconstruir el juego.

Necesita haber ejecutado `tools/setup.sh` y `tools/baseline.sh` al menos una
vez. Todo lo que escribe va a `build/cerca`, fuera de git.

**Un IGUAL de aqui es una pista. Lo unico que cuenta es que
`tools/baseline.sh` diga `IDENTICO`.**

El archivo se llama como su funcion o lleva su direccion, y puede tener algo detras para
distinguir las pruebas (`Kain_Muere.c`, `Kain_Muere_b.c`, `80045FA0_k.c`).

## prueba: compilar y comparar

    python3 tools/cerca/cerca.py prueba src/Escena_ArmaLista.c
    python3 tools/cerca/cerca.py prueba -d build/cerca/Escena_ArmaLista.c

Dice `IGUAL` o cuantas instrucciones cambian. Con `-d` ensena las diferencias.

## modulo: un archivo con varias funciones

    python3 tools/cerca/cerca.py modulo src/Sonido.c
    python3 tools/cerca/cerca.py modulo -d src/Sonido.c

`prueba` solo mira la primera funcion. `modulo` compara todas, una a una, y dice
cuales cambian. Si una mide distinto, no cuenta como distintas las que vienen
detras. Sirve sobre todo al tocar una funcion `inline`: hay que mirar la suelta
y cada una de sus copias.

## combina: probar todas las alternativas

Marca en el C los trozos dudosos con `@0@`, `@1@`...

    @1@ px;
    ...
    @0@

y escribe las alternativas en un archivo de Python:

    ops = [
        ["r = c & 31; g = c >> 5;", "g = c >> 5; r = c & 31;"],   # @0@
        ["int", "short"],                                         # @1@
    ]
    def vale(p):            # opcional: descarta combinaciones sin sentido
        return True

Despues:

    python3 tools/cerca/cerca.py combina build/cerca/Kain_Muere_b.c build/cerca/op.py

Ensena las mejores (el numero es cuantas instrucciones cambian; 1000000 es que
no compila) y guarda la primera en `build/cerca/80045FA0_combina.c`. Unas 1000
combinaciones tardan unos 10 segundos.

Con cada una dice el marco de pila y los bytes de codigo, para compararlos con los
del original. Van ordenadas por lo que cambia `sin la pila`: si el marco no mide lo
mismo, cambian a la vez todos los accesos a `$sp` y taparian lo demas. Las
alternativas se cambian despues del preprocesador: no pueden llevar `#define`.

Con `-m` (`combina -m base.c op.py`) cuenta todas las funciones del archivo y
ensena un resultado por linea, cada uno con las combinaciones que lo dan. Es lo
que hace falta con una funcion `inline`: la suelta y sus copias tienen que salir
de la misma fuente, y arreglar solo una de las dos engana. Basta un archivo con
la funcion y una de las que la copian.

## ordenes: probar el orden de las sentencias

    python3 tools/cerca/cerca.py ordenes build/cerca/8003C5CC_k.c 1500

El archivo lleva una linea `@<@` y otra `@>@`; entre ellas, una sentencia por linea:

    @<@
                r = saca(c, rs);
                g = saca(c, gs);
                d = (r - g) * 8;
                r *= 8;
    @>@

Prueba los ordenes que no cambian el significado (mira que lee y que escribe cada
linea). Si hay mas de los pedidos (1500 si no se dice nada), los elige al azar; un
numero mas al final cambia la semilla. Primero ensena los que tienen las mismas
operaciones que el original, aunque los registros no coincidan todavia: suelen
estar mas cerca que otros con menos instrucciones distintas. Los numeros de cada
resultado son las lineas, contadas desde 0. Unos 1000 ordenes tardan 10 segundos.
El mejor queda en `build/cerca/8003C5CC_ordenes.c`.

## busca: dejar que pruebe sola

    python3 tools/cerca/cerca.py busca build/cerca/Recogida_DibujaEnergiaMax.c 60

Cambia al azar el orden de las instrucciones, los tipos de las variables y el
orden de las sumas durante los segundos indicados. Va bien para diferencias de
orden; para las de registros suele ser mejor `combina`.

## inline: funciones conocidas dentro de otras

    python3 tools/cerca/cerca.py inline

Busca funciones pequenas del juego copiadas dentro de las que faltan. El
original las llevaba `inline`.

## argumentos: llamadas sospechosas

    python3 tools/cerca/cerca.py argumentos build/cerca/Recogida_DibujaEnergiaMax.c

Avisa si una llamada lleva distinto numero de argumentos que su definicion.

## registros: por que una variable cae en otro registro

    python3 tools/cerca/cerca.py registros build/cerca/Nupraptor_Corro.c

gcc 2.6.3 reparte los registros por prioridad: `usos * log2(usos) / vida`, de
mayor a menor (el logaritmo, sin decimales). `vida` son las instrucciones entre
la primera y la ultima vez que se usa. En empate gana la variable que aparece
antes. Las de un solo bloque se reparten primero.

Ensena esos numeros para los registros `s` (con `-a`, para todos). Si dos salen
cruzados, dice cuantos usos o cuanta vida faltan, y eso acota mucho las formas
del codigo original que hay que probar.

Si una variable nace en la instruccion donde muere otra, comparten registro y
cuentan juntas: se suman sus usos y la vida va de la primera a la ultima.

Al final, con `pila`, las variables que se quedan sin registro, en el orden en que
gcc les da sitio en la pila (el de su primera aparicion). Comparado con los huecos
del original dice cual falta o cual sobra. Las que solo tienen un valor constante
no gastan pila: gcc lo vuelve a cargar en cada uso, y en el original se ven como un
`ori $t0, $zero, 8` suelto. Asi salio `Plano_TapaDesconocidas`.

## orden: con que instrucciones se cuenta la vida

    python3 tools/cerca/cerca.py orden build/cerca/Sonido_SubeSiguiente_b.c

Las instrucciones de la ultima funcion, numeradas y en el orden en que estan
cuando gcc reparte los registros (antes de la ultima ordenacion, asi que no es
el del resultado). Sirve para saber cuanto le falta a una vida y que instruccion
la alargaria. Asi salio `Sonido_SubeSiguiente`.

## bucles: que sale fuera de un bucle

    python3 tools/cerca/cerca.py bucles build/cerca/Objeto_GolpeaDelante_b.c

Para cada bucle, las direcciones y constantes que gcc saca fuera (`SALE`) o deja
dentro (`se queda`). Las saca si `vida * ahorro` es grande frente al tamano del
bucle, asi que una direccion guardada antes en un puntero (mas vida) sale, y la
misma escrita dentro de la expresion se queda.

Las lineas `cuenta` son las direcciones del tipo `160 * i + tabla` (sus `reg` son
los de gcc, no los de la consola): `CONTADOR` si gcc las guarda en un registro y
les suma el paso en cada vuelta (`addiu $s7, $s7, -0xA0`), o `recalcula en cada
vuelta`, con lo que vale y lo que haria falta. Para que la tabla entre en la
cuenta, su direccion tiene que salir antes del bucle: usarla en tres sitios lo
consigue. Asi salio `Mapa_DibujaAltas`.

`ya salio de otro bucle` avisa de una regla rara: cuando gcc saca de un bucle algo
que antes habia sacado de otro de dentro, cuenta el bucle como el doble de grande
para todo lo que viene detras. Una constante que no sale de donde deberia puede
estar diciendo que antes de ella hay algo asi. Cada cosa que sale quita ademas 3 a
lo que gcc esta dispuesto a sacar.

## pases: lo que escribe gcc

    python3 tools/cerca/cerca.py pases build/cerca/Plano_TapaDesconocidas.c loop cse2 greg

Guarda en `build/cerca` lo que hay tras cada pase. En orden: `rtl jump cse loop
cse2 flow combine sched lreg greg sched2 jump2 dbr`. Buscar la misma constante en uno
y en el siguiente dice cual la cambia. Solo guarda la ultima funcion del archivo.

Con `-c` (`pases -c archivo.c combine`) escribe una linea por instruccion: su clase
(`J` salto, `C` llamada, `L` etiqueta, `B` fin de un camino, `n` nota de bucle o de
bloque), su numero y lo que hace. Ocupa unas seis veces menos y se puede comparar con
`diff` entre dos versiones del C.

## Trampas

No valen los trucos que ningun programador escribiria (un `do {} while (0)`
suelto, una variable sin usar para mover la pila). Si algo solo sale igual asi,
es una pista de como era el original: apuntalo en `docs/PENDIENTES.md`.
