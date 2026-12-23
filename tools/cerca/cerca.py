#!/usr/bin/env python3
"""Ayuda con las funciones casi iguales (docs/PENDIENTES.md). Uso en tools/cerca/README.md.

  cerca.py prueba   archivo.c ...            compila y compara con el ejecutable
  cerca.py modulo   [-d] archivo.c           lo mismo con todas las funciones de un archivo
  cerca.py combina  [-m] base.c opciones.py  prueba todas las combinaciones de alternativas
  cerca.py ordenes  base.c [cuantos]         prueba las lineas marcadas en todos los ordenes validos
  cerca.py busca    archivo.c [segundos]     cambia el orden y los tipos y se queda con lo mejor
  cerca.py inline                            funciones conocidas copiadas dentro de pendientes
  cerca.py argumentos archivo.c ...          llamadas con distinto numero de argumentos
  cerca.py registros [-a] archivo.c          usos, vida y registro de cada variable; las de la pila
  cerca.py orden    archivo.c                instrucciones al repartir los registros
  cerca.py bucles   archivo.c                que saca gcc de cada bucle y que convierte en contador
  cerca.py pases    [-c] archivo.c pase ...  guarda lo que escribe gcc en cada pase (rtl, loop, greg...)

Todo se escribe en build/cerca (fuera de git). Un IGUAL de aqui solo es una pista:
lo unico que cuenta es tools/baseline.sh."""
import contextlib, difflib, glob, io, itertools, math, multiprocessing
import os, random, re, struct, subprocess, sys, tempfile, time

R = os.path.realpath(os.path.join(os.path.dirname(__file__), '..', '..'))
SALIDA = os.path.join(R, 'build', 'cerca')
EXE = os.path.join(R, 'disks', 'SLUS_000.27')
BASE = 0x8000F800            # vram - posicion en el archivo
GP = 0x800A7BD8
CC1 = [os.path.join(R, 'toolchain/gcc-2.6.3-psx/cc1'), '-quiet', '-w', '-O2', '-G8',
       '-mips1', '-mcpu=3000', '-mgas', '-msoft-float']
TMP = '/dev/shm' if os.path.isdir('/dev/shm') else None
HILOS = max(1, min(4, os.cpu_count() or 1))
_maspsx = None
_simbolos = None
_funciones = None


def ejecutable():
    with open(EXE, 'rb') as f:
        return f.read()


def nombrados():
    """Texto de los dos archivos de nombres: el del SDK y el del juego."""
    t = ''
    for f in ('symbol_addrs.txt', 'nombres.txt'):
        with open(os.path.join(R, 'config', f), encoding='utf-8') as h:
            t += h.read()
    return t


def funciones():
    """Direccion -> nombre de las funciones que ya no se llaman func_XXXXXXXX."""
    global _funciones
    if _funciones is None:
        _funciones = {int(x, 16): n for n, x in re.findall(r'(?m)^(\w+)\s*=\s*0x([0-9A-Fa-f]+); // type:func\b', nombrados())}
    return _funciones


def nombre(d):
    """Nombre de la funcion que empieza en d."""
    return funciones().get(d, 'func_%08X' % d)


def lugar(n):
    """Direccion de un nombre: la que lleva dentro o la de los archivos de nombres. None si no se sabe."""
    m = re.fullmatch(r'(?:func|D)_([0-9A-F]{8})', n)
    return int(m[1], 16) if m else simbolos().get(n)


def simbolos():
    """Direcciones de los nombres que no llevan la direccion dentro (SDK y nombres puestos)."""
    global _simbolos
    if _simbolos is None:
        elfs = glob.glob(os.path.join(R, 'build', '*.elf'))
        if not elfs:
            sys.exit('Falta build/main.elf: ejecuta antes bash tools/baseline.sh')
        _simbolos = {}
        for elf in elfs:
            for l in subprocess.run(['mipsel-linux-gnu-nm', elf], capture_output=True, text=True).stdout.split('\n'):
                p = l.split()
                if len(p) == 3:
                    _simbolos[p[2]] = int(p[0], 16) & 0xFFFFFFFF
        # estos mandan: si la ultima reconstruccion salio DIFERENTE, los del .elf estan corridos
        _simbolos.update((n, int(d, 16)) for n, d in re.findall(r'(?m)^(\w+)\s*=\s*(0x[0-9A-Fa-f]+)', nombrados()))
    return _simbolos


def maspsx(texto):
    """maspsx cargado una vez en el proceso: arrancarlo en cada prueba es lo mas lento."""
    global _maspsx
    if _maspsx is None:
        sys.path.insert(0, os.path.join(R, 'tools'))
        import maspsx_corregido                      # el mismo que usa tools/cc.sh
        _maspsx = maspsx_corregido
    sal, ent, arg = io.StringIO(), sys.stdin, sys.argv
    sys.argv = ['maspsx', '--aspsx-version=2.34', '--expand-div', '--use-comm-section', '-G8']
    sys.stdin = io.StringIO(texto)
    try:
        with contextlib.redirect_stdout(sal):
            _maspsx.main()
    finally:
        sys.stdin, sys.argv = ent, arg
    return sal.getvalue()


def preprocesa(ruta):
    r = subprocess.run(['cpp', '-P', '-undef', '-nostdinc', '-I' + R + '/include', '-D__GNUC__=2', '-DPSX',
                        '-D_LANGUAGE_C', '-DINCLUDE_ASM_USE_MACRO_INC=1', ruta], capture_output=True, text=True)
    if r.returncode:
        sys.exit(r.stderr)
    return r.stdout


def compila(texto, dir_, lista=None):
    """C ya preprocesado -> (instrucciones, error). Enlaza en la direccion real.
    En lista deja las parejas (direccion en lo compilado, direccion original)."""
    with tempfile.TemporaryDirectory(dir=TMP, prefix='cerca') as d:
        with open(d + '/a.i', 'w') as f:
            f.write(texto)
        r = subprocess.run(CC1 + [d + '/a.i', '-o', d + '/a.s'], capture_output=True, text=True)
        if r.returncode:
            return None, re.sub(r'\S*a\.i:', '', r.stderr)
        try:
            with open(d + '/a.s') as f:
                s = maspsx(f.read())
        except Exception as e:
            return None, 'maspsx: %r' % e
        with open(d + '/b.s', 'w') as f:
            # las comunes, como externas: asi van a su direccion real
            f.write(re.sub(r'(?m)^\s*\.comm\s+(\w+)\b.*$', lambda m: m[0] if lugar(m[1]) is None else '.extern ' + m[1], s))
        r = subprocess.run(['mipsel-linux-gnu-as', '-EL', '-march=r3000', '-mtune=r3000', '-no-pad-sections', '-O1',
                            '-G0', '-I' + R + '/include', '-o', d + '/a.o', d + '/b.s'], capture_output=True, text=True)
        if r.returncode:
            return None, r.stderr
        subprocess.run(['mipsel-linux-gnu-objcopy', '--set-section-alignment', '.text=4', d + '/a.o'], check=True)
        nm = subprocess.run(['mipsel-linux-gnu-nm', d + '/a.o'], capture_output=True, text=True).stdout
        ld = ['_gp = 0x%X;' % GP]
        for n in re.findall(r'(?m)\s[UC] (\S+)$', nm):
            if lugar(n) is not None:
                ld.append('%s = 0x%X;' % (n, lugar(n)))
        with open(d + '/s.ld', 'w') as f:
            f.write('\n'.join(ld) + '\nSECTIONS { .text 0x%X : { *(.text) } .rodata 0x80700000 : { *(.rodata .rdata) }'
                    ' .data 0x80720000 : { *(.data .sdata) } .bss 0x80740000 : { *(.bss .sbss COMMON .scommon) } }' % dir_)
        subprocess.run(['mipsel-linux-gnu-ld', '-EL', '--no-check-sections', '--noinhibit-exec', '-e', '0',
                        '-T', d + '/s.ld', '-o', d + '/a.elf', d + '/a.o'], capture_output=True)
        subprocess.run(['mipsel-linux-gnu-objcopy', '-O', 'binary', '-j', '.text', d + '/a.elf', d + '/a.bin'],
                       capture_output=True)
        if not os.path.exists(d + '/a.bin'):
            return None, 'no enlaza'
        if lista is not None:
            nm = subprocess.run(['mipsel-linux-gnu-nm', '-n', d + '/a.elf'], capture_output=True, text=True).stdout
            lista.extend(sorted((int(a, 16) & 0xFFFFFFFF, lugar(n)) for a, n in re.findall(r'(?m)^([0-9a-f]+) [Tt] (\w+)$', nm)
                                if re.fullmatch(r'func_[0-9A-F]{8}', n) or n in funciones().values()))
        with open(d + '/a.bin', 'rb') as f:
            b = f.read()
        return list(struct.unpack('<%dI' % (len(b) // 4), b[:len(b) & ~3])), None


def limites():
    """Principio de cada funcion conocida: destinos de jal, src/ y el ensamblador de splat."""
    b, s = ejecutable(), set()
    # solo el codigo (acaba en 0x79B10, config/main.yaml): en los datos hay
    # numeros que parecen un jal y cortarian una funcion por la mitad
    for i in range(0x800, 0x79B10, 4):
        w = struct.unpack_from('<I', b, i)[0]
        if w >> 26 == 3:
            s.add(0x80000000 | (w & 0x3FFFFFF) << 2)
    for f in glob.glob(R + '/asm/*.s') + glob.glob(R + '/asm/nonmatchings/*/*.s') + glob.glob(R + '/src/*.c'):
        with open(f, errors='replace') as h:
            s.update(int(x, 16) for x in re.findall(r'\bfunc_([0-9A-F]{8})\b', h.read()))
    return sorted(s | set(funciones()))


def original(dir_, lim=None):
    lim = lim or limites()
    fin = next(x for x in lim if x > dir_)
    b = ejecutable()[dir_ - BASE:fin - BASE]
    w = list(struct.unpack('<%dI' % (len(b) // 4), b))
    # relleno de fin de archivo: ceros detras del `nop` del ultimo salto
    while len(w) > 2 and w[-1] == 0 and w[-2] == 0:
        w.pop()
    return w


def direccion(ruta):
    """La de la primera funcion del archivo: su nombre la lleva dentro (80012345.c) o es el de la funcion
    o el de un archivo de src/. Vale con algo detras (Kain_Muere_b.c), para las pruebas."""
    n = os.path.splitext(os.path.basename(ruta))[0]
    m = re.search(r'[0-9A-Fa-f]{8}', n)
    if m:
        return int(m[0], 16)
    with open(R + '/config/main.yaml', encoding='utf-8') as h:
        sitio = {f: int(x, 16) + BASE for x, f in re.findall(r'(?m)^ *- \[0x([0-9A-F]+), c, (\w+)\]', h.read())}
    sitio.update((f, d) for d, f in funciones().items())
    while n and n not in sitio:
        n = n.rpartition('_')[0]
    if not n:
        sys.exit('El nombre de %s debe ser el de su funcion o llevar su direccion (Kain_Muere.c, Kain_Muere_b.c, '
                 '80012345.c...)' % ruta)
    return sitio[n]


def distintas(a, b):
    """(puntos, posiciones). Los puntos valen tambien si sobra o falta una instruccion."""
    mal = [i * 4 for i, (x, y) in enumerate(zip(a, b)) if x != y]
    if a == b:
        return 0, []
    salto = lambda w: w & 0xFFFF0000 if w >> 26 in (1, 4, 5, 6, 7) else w
    sm = difflib.SequenceMatcher(None, [salto(w) for w in a], [salto(w) for w in b], autojunk=False)
    p = max(len(a), len(b)) - sum(x.size for x in sm.get_matching_blocks()) + 3 * abs(len(a) - len(b)) + 1
    return (min(p, len(mal)) if len(a) == len(b) else p), mal


def sin_pila(w):
    """Las instrucciones sin sus desplazamientos de $sp: si el marco cambia de tamano, cambian
    todos a la vez y tapan lo demas."""
    return [x & 0xFFFF0000 if x >> 21 & 31 == 29 and x >> 26 in (8, 9, 32, 33, 35, 36, 37, 40, 41, 43) else x for x in w]


def marco(w):
    """Bytes de pila que reserva la funcion (addiu $sp, $sp, -n)."""
    return next((0x10000 - (x & 0xFFFF) for x in w if x >> 16 == 0x27BD and x & 0x8000), 0)


def quita_tablas(o, w):
    """Las tablas y cadenas propias aqui se enlazan en 0x80700000 (.rodata) y en
    0x80720000 (.sdata, tambien por $gp): si solo cambia esa direccion, pone la del
    original. baseline.sh comprueba la de verdad."""
    sdata = 0x80720000 - GP & 0xFFFF
    if len(o) != len(w):
        return w
    w, reg = w[:], {}
    for i, x in enumerate(w):
        if x >> 26 == 15 and x & 0xFFFF in (0x8070, 0x8072) and o[i] >> 16 == x >> 16:
            reg[x >> 16 & 31] = i
            w[i] = o[i]
        elif x >> 21 & 31 in reg and x >> 26 >= 8 and i - reg[x >> 21 & 31] < 8 and o[i] >> 16 == x >> 16:
            w[i] = o[i]
            del reg[x >> 21 & 31]
        elif x >> 21 & 31 == 28 and x >> 26 >= 8 and sdata <= x & 0xFFFF < sdata + 0x100 and o[i] >> 16 == x >> 16:
            w[i] = o[i]
    return w


# ---------------------------------------------------------------- procesos
_obj = None


def _ini(obj, dir_):
    global _obj
    _obj = obj, dir_
    simbolos()


def _nota(t):
    """(distintas sin mirar la pila, distintas, marco, bytes)"""
    w, _ = compila(t, _obj[1])
    if w is None:
        return 10 ** 6, 10 ** 6, 0, 0
    w = quita_tablas(_obj[0], w)
    return distintas(sin_pila(_obj[0]), sin_pila(w))[0], distintas(_obj[0], w)[0], marco(w), len(w) * 4


def _notas(t):
    ps, _ = parejas(t, _obj[1], _obj[0])
    return [(10 ** 6, 0)] if ps is None else [(distintas(o, n)[0], f) for f, o, n in ps]


def grupo(obj, dir_):
    simbolos()
    return multiprocessing.get_context('fork').Pool(HILOS, _ini, (obj, dir_))


# ---------------------------------------------------------------- ordenes
def desensambla(w, dir_):
    with tempfile.TemporaryDirectory(dir=TMP) as d:
        with open(d + '/x', 'wb') as f:
            f.write(struct.pack('<%dI' % len(w), *w))
        t = subprocess.run(['mipsel-linux-gnu-objdump', '-D', '-z', '-b', 'binary', '-m', 'mips:3000', '-EL', '-M',
                            'no-aliases', '--no-show-raw-insn', '--adjust-vma=0x%X' % dir_, d + '/x'],
                           capture_output=True, text=True).stdout
    return [l.split('\t', 1)[1] for l in t.split('\n') if re.match(r'\s*[0-9a-f]+:\t', l)]


def prueba(rutas, detalle):
    lim, malo = limites(), 0
    for r in rutas:
        d = direccion(r)
        o = original(d, lim)
        w, e = compila(preprocesa(r), d)
        if w is None:
            print(r, 'NO COMPILA\n' + e)
            malo = 1
            continue
        crudo, w = w, quita_tablas(o, w)
        n, mal = distintas(o, w)
        print(r, 'IGUAL' + (' (sin mirar la direccion de sus tablas)' if crudo != w else '') if n == 0 else '%d distintas, %d/%d bytes %s' % (
            len(mal), len(w) * 4, len(o) * 4, ' '.join('+%X' % x for x in mal[:10])))
        malo |= n != 0
        if detalle and n:
            print('\n'.join(difflib.unified_diff(desensambla(o, d), desensambla(w, d), 'original', 'nuestro',
                                                 n=3, lineterm='')))
    return malo


def parejas(texto, d, lim):
    """Todas las funciones de un archivo: ([(direccion, original, nuestra)...], error). Los
    saltos a funciones del mismo archivo se miran por su nombre: una que cambie de tamano
    no hace distintas a las que vienen detras."""
    fs = []
    w, e = compila(texto, d, fs)
    if w is None:
        return None, e
    fin = d + len(w) * 4

    def real(t):
        k = [f for f in fs if f[0] <= t < fin]
        return t - k[-1][0] + k[-1][1] if k else t

    def salto(x):
        t = 0x80000000 | (x & 0x3FFFFFF) << 2
        return x & 0xFC000000 | (real(t) & 0xFFFFFFF) >> 2 if x >> 26 in (2, 3) else x
    r = []
    for (a, orig), sig in zip(fs, [f[0] for f in fs[1:]] + [fin]):
        o = original(orig, lim)
        n = [salto(x) for x in w[(a - d) // 4:(sig - d) // 4]]
        while len(n) > len(o) and n[-1] == 0:
            n.pop()
        r.append((orig, o, quita_tablas(o, n)))
    return r, None


def modulo(ruta, detalle):
    """Compara una a una todas las funciones de un archivo con varias."""
    ps, e = parejas(preprocesa(ruta), direccion(ruta), limites())
    if ps is None:
        print(ruta, 'NO COMPILA\n' + e)
        return 1
    malas = 0
    for orig, o, n in ps:
        if distintas(o, n)[0]:
            malas += 1
            print('%s (%08X) %d distintas, %d/%d bytes' % (nombre(orig), orig, len(distintas(o, n)[1]), len(n) * 4, len(o) * 4))
            if detalle:
                print('\n'.join(difflib.unified_diff(desensambla(o, orig), desensambla(n, orig), 'original',
                                                     'nuestro', n=3, lineterm='')))
    print('%s: %d funciones, %d distintas' % (ruta, len(ps), malas))
    return malas != 0


def guarda(nombre, t):
    os.makedirs(SALIDA, exist_ok=True)
    f = os.path.join(SALIDA, nombre)
    with open(f, 'w') as h:
        h.write(t)
    return os.path.relpath(f, R)


def combina(ruta, opciones, todas=False):
    """base.c lleva marcas @0@, @1@...; opciones.py define ops = [[alternativas de 0], ...]
    y, si se quiere, vale(combinacion) para saltarse algunas. Con todas, cuenta todas las
    funciones del archivo: una inline suelta y sus copias tienen que salir de la misma fuente."""
    g = {}
    with open(opciones) as f:
        exec(f.read(), g)
    d, t = direccion(ruta), preprocesa(ruta)
    ps = [p for p in itertools.product(*[range(len(o)) for o in g['ops']]) if g.get('vale', lambda p: True)(p)]

    def hecho(p):
        s = t
        for k, i in enumerate(p):
            s = s.replace('@%d@' % k, g['ops'][k][i])
        return s
    with grupo(limites() if todas else original(d), d) as pool:
        notas = pool.map(_notas if todas else _nota, [hecho(p) for p in ps], chunksize=4)
    if todas:
        vistas = {}
        for n, p in sorted(zip(notas, ps), key=lambda x: (sum(k for k, _ in x[0]), x[1])):
            vistas.setdefault(tuple(n), []).append(p)
        r = [(sum(k for k, _ in n), v[0]) for n, v in vistas.items()]
        print(len(ps), 'combinaciones,', len(r), 'resultados distintos')
        for n, v in list(vistas.items())[:10]:
            print('  '.join('%08X %s' % (f, k or 'IGUAL') for k, f in n), '', *v[:3])
    else:
        r = sorted(zip(notas, ps))
        o = original(d)
        print(len(r), 'combinaciones. El original: marco %d, %d bytes' % (marco(o), len(o) * 4))
        for (sin, n, m, b), p in r[:8]:
            print('IGUAL' if n == 0 else '%d (sin la pila %d), marco %d, %d bytes' % (n, sin, m, b), p)
    print('Mejor en', guarda('%08X_combina.c' % d, hecho(r[0][1])))


NO_MOVER = re.compile(r'\s*(return|break|goto|case|default|continue|(unsigned |signed )?(int|long|short|char)\b[^=]*;)')
TIPOS = ['int', 'long', 'short', 'unsigned char', 'unsigned short', 'unsigned int', 'signed char']


def efectos(l):
    """(escribe, lee, llama) de una linea de C, por nombres."""
    ids = lambda s: set(re.findall(r'[A-Za-z_]\w*', s))
    q = re.match(r'^\s*(?:\*\([^)]*\)\s*)?([\w>.\[\]()*&+\- ]+?)\s*([-+*&|^]|<<|>>)?=(?!=)\s*(.*);$', l)
    if not q:
        w = set(re.findall(r'(\w+)(?:\+\+|--)', l)) | set(re.findall(r'(?:\+\+|--)(\w+)', l))
        return w, ids(l), '(' in l
    izq = q[1].strip()
    simple = re.fullmatch(r'\w+', izq)
    lee = ids(q[3]) | (ids(izq) if not simple or q[2] else set())
    return ({izq} if simple else {'MEM:' + izq}), lee, bool(re.search(r'\b[a-zA-Z_]\w*\(', q[3]))


def independientes(x, y):
    """Si se pueden cambiar de orden sin cambiar el significado."""
    wx, rx, cx = efectos(x)
    wy, ry, cy = efectos(y)
    if wx & ry or wy & rx or wx & wy:
        return False
    if cx or cy:
        return not any(w.startswith(('D_', 'g_', 'MEM')) for w in wx | wy) and not (cx and cy)
    return not any(k[4:] in otra for w, otra in ((wx, y), (wy, x)) for k in w if k.startswith('MEM:'))


def cambios(b):
    """Cambios pequenos que no alteran lo que hace el codigo. Los tipos se deben repasar a mano."""
    L = b.split('\n')
    n = len(L)
    sangria = lambda l: len(l) - len(l.lstrip())
    mueve = [bool(re.match(r'^\s+[^{}]*;$', l)) and not NO_MOVER.match(l) and
             (i == 0 or not re.match(r'\s*(if|else|for|while)\b[^{]*$', L[i - 1])) for i, l in enumerate(L)]
    for i in range(n):
        if not mueve[i]:
            continue
        for s in (-1, 1):
            j = i + s
            while 0 <= j < n and mueve[j] and sangria(L[j]) == sangria(L[i]) and independientes(L[i], L[j]):
                M = L[:]
                M.insert(j, M.pop(i))
                yield '\n'.join(M)
                j += s
    for i in range(n):
        q = re.match(r'^    (%s) (\w+);$' % '|'.join(sorted(TIPOS, key=len, reverse=True)), L[i])
        if q:
            for y in TIPOS:
                if y != q[1]:
                    yield '\n'.join(L[:i] + ['    %s %s;' % (y, q[2])] + L[i + 1:])
    for q in re.finditer(r'(?<![\w)\]*/+\-] )(?<![\w>.])([\w>.\[\]-]+|\([^()]*\)) (\+|\*|&|\||==|!=) '
                         r'([\w>.\[\]-]+|\([^()]*\))(?=[;)])', b):
        yield b[:q.start()] + '%s %s %s' % (q[3], q[2], q[1]) + b[q.end():]


def sin_registros(w):
    """La operacion y su constante, sin los registros ni los destinos de los saltos."""
    o = w >> 26
    if o == 0:
        return o, w & 63, w >> 6 & 31 if w & 63 < 4 else 0, w == 0
    return (o,) if o in (1, 2, 4, 5, 6, 7) else (o, w & 0xFFFF)


def _nota_orden(t):
    """(operaciones distintas sin mirar registros, instrucciones distintas) de un C ya preprocesado."""
    o, d = _obj
    w, _ = compila(t, d)
    if w is None:
        return 9999, 9999
    w = quita_tablas(o, w)
    a, b = [sin_registros(x) for x in o], [sin_registros(x) for x in w]
    m = difflib.SequenceMatcher(None, a, b, autojunk=False)
    return max(len(a), len(b)) - sum(x.size for x in m.get_matching_blocks()), distintas(o, w)[0]


def ordenes(ruta, cuantos, semilla=1):
    """base.c lleva una linea @<@ y otra @>@; entre ellas, una sentencia por linea. Prueba los
    ordenes que respetan lo que cada linea lee y escribe (si son mas de cuantos, al azar).
    Primero salen los que tienen las mismas operaciones, aunque cambien los registros."""
    d, t = direccion(ruta), preprocesa(ruta)
    q = re.search(r'(?ms)^[^\n]*@<@[^\n]*\n(.*?)^[^\n]*@>@[^\n]*\n', t)
    if not q:
        sys.exit('Faltan las lineas @<@ y @>@ en ' + ruta)
    L = [l for l in q[1].split('\n') if l.strip()]
    antes = [[i for i in range(j) if not independientes(L[i], L[j])] for j in range(len(L))]

    def todos(p):
        if len(p) == len(L):
            yield tuple(p)
        for j in range(len(L)):
            if j not in p and all(i in p for i in antes[j]):
                yield from todos(p + [j])

    def uno(azar):
        p = []
        while len(p) < len(L):
            p.append(azar.choice([j for j in range(len(L)) if j not in p and all(i in p for i in antes[j])]))
        return tuple(p)
    ps = list(itertools.islice(todos([]), cuantos + 1))
    if len(ps) > cuantos:
        azar = random.Random(semilla)
        ps = list(dict.fromkeys([tuple(range(len(L)))] + [uno(azar) for _ in range(3 * cuantos)]))[:cuantos]
        print('Hay mas de %d ordenes: pruebo %d al azar' % (cuantos, len(ps)))

    def hecho(p):
        return t[:q.start()] + '\n'.join(L[i] for i in p) + '\n' + t[q.end():]
    with grupo(original(d), d) as pool:
        r = sorted(zip(pool.map(_nota_orden, [hecho(p) for p in ps], chunksize=4), ps))
    print(len(r), 'ordenes de', len(L), 'lineas')
    for (ops, n), p in r[:8]:
        print('IGUAL' if n == 0 else 'no compila' if n == 9999 else
              '%d operaciones y %d instrucciones distintas' % (ops, n), ' '.join(map(str, p)))
    print('Mejor en', guarda('%08X_ordenes.c' % d, hecho(r[0][1])))


def busca(ruta, segundos, semilla):
    """Recocido simulado: acepta a veces un paso peor para salir de un callejon."""
    d, t = direccion(ruta), preprocesa(ruta)
    ms = [m for m in re.finditer(r'(?m)^[^\n;]*\b%s\([^;{]*\)\s*\{' % nombre(d), t)]
    if not ms:
        sys.exit('No encuentro %s en %s' % (nombre(d), ruta))
    fin = t.index('\n}', ms[-1].start()) + 2
    pre, cur, post = t[:ms[-1].start()], t[ms[-1].start():fin], t[fin:]
    azar, visto, t0 = random.Random(semilla), {}, time.time()
    with grupo(original(d), d) as pool:
        def notas(cs):
            falta = [c for c in dict.fromkeys(cs) if c not in visto]
            visto.update(zip(falta, [n[1] for n in pool.map(_nota, [pre + c + post for c in falta])]))
            return [visto[c] for c in cs]
        ini = nota = mejor = notas([cur])[0]
        bien, quieto = cur, 0
        while mejor and time.time() - t0 < segundos:
            cs = list(cambios(cur))
            if not cs:
                break
            azar.shuffle(cs)
            temp = max(0.15, 2.0 * (1 - (time.time() - t0) / segundos))
            movido = False
            for k in range(0, min(len(cs), 200), HILOS):
                tanda = cs[k:k + HILOS]
                x, c = min(zip(notas(tanda), tanda), key=lambda p: p[0])
                if x <= nota or azar.random() < math.exp((nota - x) / temp):
                    cur, nota, movido = c, x, True
                    if x < mejor:
                        bien, mejor, quieto = c, x, 0
                    break
                if time.time() - t0 >= segundos:
                    break
            quieto += 1
            if not movido or quieto > 100:
                cur, nota, quieto = bien, mejor, 0
    print('%08X: %d -> %s en %d pruebas. %s' % (d, ini, mejor or 'IGUAL', len(visto),
          guarda('%08X_busca.c' % d, pre + bien + post)))


def pendientes():
    with open(R + '/docs/PENDIENTES.md') as f:
        return [lugar(x) for x in re.findall(r'(?m)^## `?(\w+_\w+)', f.read()) if lugar(x) is not None]


def inline():
    lim = limites()
    pend = pendientes()

    def norma(w):
        o = w >> 26
        if w == 0 or (o and w >> 21 & 31 == 29) or w == 0x03E00008:
            return None
        if o == 0:
            return 'r', w & 63, w >> 6 & 31 if w & 63 < 4 else 0
        return ('jal', w) if o == 3 else ('b', o) if o in (1, 2, 4, 5, 6, 7) else (o, w & 0xFFFF)
    cod = {x: [n for n in map(norma, original(x, lim)) if n] for x in lim if 0x80012000 < x < 0x80075000 or x in pend}
    for p in pend:
        P = cod[p]
        for q, Q in cod.items():
            if q == p or not 7 <= len(Q) <= min(60, len(P)) or ('jal', 3 << 26 | (q & 0xFFFFFFF) >> 2) in P:
                continue
            if sum(isinstance(x[0], int) and x[0] >= 0x20 for x in Q) < 3:
                continue
            k = sum(b.size for b in difflib.SequenceMatcher(None, P, Q, autojunk=False).get_matching_blocks() if b.size > 2)
            if k >= 0.75 * len(Q):
                print('%s parece llevar dentro %s (%d de %d instrucciones)' % (nombre(p), nombre(q), k, len(Q)))


def parte(s):
    o, n, c = [], 0, ''
    for ch in s:
        n += (ch in '([{') - (ch in ')]}')
        if ch == ',' and n == 0:
            o.append(c.strip())
            c = ''
        else:
            c += ch
    return o + [c.strip()] if c.strip() else o


def argumentos(rutas):
    defs = {}
    for f in glob.glob(R + '/src/*.c'):
        with open(f) as h:
            for m in re.finditer(r'(?m)^[A-Za-z][^\n;={(]*\b([A-Za-z]\w*_\w+)\(([^;{)]*)\)\s*\{', h.read()):
                a = parte(m[2])
                defs[m[1]] = [] if a == ['void'] else a
    for r in rutas:
        with open(r) as h:
            t = re.sub(r'/\*.*?\*/', '', h.read(), flags=re.S)
        for m in re.finditer(r'\b([A-Za-z]\w*_\w+)\(', t):
            n, j = 0, m.end() - 1
            while j < len(t):
                n += (t[j] == '(') - (t[j] == ')')
                if n == 0:
                    break
                j += 1
            a, sig = parte(t[m.end():j]), t[j + 1:j + 40].lstrip()[:1]
            linea = t[t.rfind('\n', 0, m.start()) + 1:m.start()]
            if sig == '{' or re.match(r'[A-Za-z_]', linea) or m[1] not in defs:
                continue
            if len(a) != len(defs[m[1]]):
                print('%s: %s(%s), definida con (%s)' % (r, m[1], ', '.join(a), ', '.join(defs[m[1]])))


NOMBRES = ('zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra').split()


def volcado(ruta, opciones, pases):
    """Lo que escribe cc1 con -d de la ultima funcion del archivo, por pase."""
    with tempfile.TemporaryDirectory(dir=TMP, prefix='cerca') as d:
        with open(d + '/a.i', 'w') as f:
            f.write(preprocesa(ruta))
        r = subprocess.run(CC1 + opciones + [d + '/a.i', '-o', d + '/a.s'], capture_output=True, text=True, cwd=d)
        if r.returncode:
            sys.exit(re.sub(r'\S*a\.i:', '', r.stderr))
        o = []
        for p in pases:
            with open(d + '/a.i.' + p) as f:
                s = f.read()
            o.append(s[s.rfind(';; Function'):])
    return o


def simbolo(s, n):
    """Que se guarda en el pseudo-registro n: una direccion o una constante, si se sabe."""
    m = re.search(r'\(set \(reg(?:/\w+)*:\w+ %s\)\s*\((?:symbol_ref(?:/\w+)*:SI \("([^"]+)"\)|const_int (-?\d+))' % n, s)
    return (m[1] or m[2]) if m else ''


def registros(ruta, todos):
    """gcc reparte los registros por prioridad: usos * log2(usos) / vida, de mayor a menor."""
    lreg, greg = volcado(ruta, ['-dl', '-dg'], ['lreg', 'greg'])
    i = greg.find('Register dispositions')
    sitio = {int(a): int(b) for a, b in re.findall(r'(\d+) in (\d+)', greg[i:greg.find('\n\n', i)] if i >= 0 else '')}
    filas = []
    for m in re.finditer(r'Register (\d+) used (\d+) times across (-?\d+) insns([^\n]*)', lreg):
        n, usos, vida = int(m[1]), int(m[2]), int(m[3])
        if vida > 0 and n in sitio:
            filas.append((int(math.log2(usos)) * usos / vida, n, usos, vida, 'in block' in m[4]))
    for p, n, usos, vida, local in sorted(filas, key=lambda x: (-x[0], x[1])):
        r = NOMBRES[sitio[n]] if sitio[n] < 32 else '?'
        if todos or r[0] == 's' or r == 'fp':
            print('%-4s prioridad %.3f  usos %2d  vida %3d  %s  %s' %
                  (r, p, usos, vida, 'un bloque' if local else 'global   ', simbolo(lreg, n)))
    i = greg.find('regs to allocate:')
    pide = [int(x) for x in re.findall(r'\d+', re.sub(r'\(\d+\)', '', greg[i:greg.find('\n\n', i)].split(';;')[0]))] if i >= 0 else []
    datos = {int(m[1]): (int(m[2]), int(m[3])) for m in re.finditer(r'Register (\d+) used (\d+) times across (-?\d+)', lreg)}
    for n in sorted(x for x in pide if x not in sitio and x in datos):
        una = len(re.findall(r'\(set \(reg(?:/\w+)*:\w+ %d\)' % n, lreg)) == 1
        que = simbolo(lreg, n) if una else ''
        print('pila usos %2d  vida %3d  %s' % (*datos[n], 'no: vuelve a cargar %s cada vez' % que if que else 'reg %d de gcc' % n))


def orden(ruta):
    """Las instrucciones tal como estan al repartir los registros: con ellas se cuenta la vida."""
    s, = volcado(ruta, ['-dl'], ['lreg'])
    n = 0
    for p in re.split(r'\n(?=\()', s):
        if p.startswith(('(insn', '(call_insn', '(jump_insn')):
            n += 1
            p = re.sub(r'^\(\w+(?:/\w+)*(?::\w+)? \d+ \d+ \d+ ', '', re.sub(r'\s+', ' ', p))
            print('%3d  %s' % (n, re.sub(r'\) -?\d+ (\{|\(insn_list|\(nil).*', ')', p)[:150]))


def bucles(ruta):
    """Lo que loop.c saca de cada bucle y las cuentas k*i + base que convierte en un contador."""
    s, = volcado(ruta, ['-dL'], ['loop'])
    final = {}
    for l in s.split('\n'):
        m = (re.match(r'giv of insn (\d+) not worth while, (-?\d+) vs (\d+)', l) or
             re.match(r'giv at (\d+) (reduced to|combined with giv at (\d+))', l))
        if m:
            final[m[1]] = ('recalcula en cada vuelta (vale %s, hace falta %s)' % (m[2], m[3]) if l.startswith('giv of') else
                           'CONTADOR' if m[2] == 'reduced to' else final.get(m[1], 'como la cuenta %s' % m[3]))
    for l in s.split('\n'):
        if l.startswith('Loop from'):
            print(l.strip())
        m = re.match(r'Insn \d+: regno (\d+) \(life (\d+)\),.*savings (\d+)(.*)', l)
        if m:
            print('  vida %3s  ahorro %s  %-13s %s%s' % (
                m[2], m[3], 'SALE' if 'moved to' in m[4] else 'como la otra' if 'matches' in l else 'se queda', simbolo(s, m[1]),
                '  (ya salio de otro bucle: desde aqui el tamano cuenta el doble)' if 'halved' in l else ''))
        m = re.match(r'Insn (\d+): giv .*src reg (\d+) benefit (-?\d+) used \d+ lifetime (\d+).* mult (-?\d+) add (.*)', l)
        if m:
            mas = re.search(r'symbol_ref[^"]*"([^"]+)"', m[6]) or re.search(r'\(reg\S* (\d+)\)', m[6])
            mas = m[6] if not mas else mas[1] if '"' in m[6] else 'reg %s %s' % (mas[1], simbolo(s, mas[1]))
            print('  cuenta %4s: %s * reg %s + %-14s ahorro %s vida %s  %s' % (
                m[1], m[5], m[2], mas.strip(), m[3], m[4], final.get(m[1], '')))


PASES = {'rtl': '-dr', 'jump': '-dj', 'cse': '-ds', 'loop': '-dL', 'cse2': '-dt', 'flow': '-df', 'combine': '-dc',
         'sched': '-dS', 'lreg': '-dl', 'greg': '-dg', 'sched2': '-dR', 'jump2': '-dJ', 'dbr': '-dd'}


CLASES = {'insn': ' ', 'jump_insn': 'J', 'call_insn': 'C', 'code_label': 'L', 'note': 'n', 'barrier': 'B'}


def corto(t):
    """Un volcado de gcc con una linea por instruccion: clase, numero y lo que hace."""
    salida, i = [], 0
    for m in re.finditer(r'(?m)^(?:;; Function .*|\()', t):
        if m.start() < i:
            continue
        if m.group() != '(':
            salida.append(m.group())
            continue
        hondo, i = 0, m.start()
        while True:  # hasta el parentesis que cierra, sin contar los de las cadenas
            if t[i] == '"':
                i = t.index('"', i + 1)
            hondo += (t[i] == '(') - (t[i] == ')')
            i += 1
            if hondo == 0:
                break
        p = re.match(r'\((\w+)\S* (\d+) \d+ \d+ ?(.*)\)$', ' '.join(t[m.start():i].split()))
        if not p or p.group(1) == 'note' and not re.search('LOOP|BLOCK', p.group(3)):
            continue
        x = re.sub(r'\((expr|insn)_list.*|\{[^}]*\}|\(nil\)', '', p.group(3)).strip()
        x = re.sub(r'(?<=\)) -?\d+$', '', x).replace('const_int ', '')
        salida.append('%s %4s %s' % (CLASES.get(p.group(1), '?'), p.group(2), re.sub(r'(mem|reg)/[\w/]+:', r'\1:', x)))
    return '\n'.join(salida) + '\n'


def pases(ruta, ps, breve=False):
    """Guarda en build/cerca lo que cc1 escribe tras cada pase pedido."""
    malos = [p for p in ps if p not in PASES]
    if malos:
        sys.exit('No conozco %s. Pases, en orden: %s' % (' '.join(malos), ' '.join(PASES)))
    for p, t in zip(ps, volcado(ruta, [PASES[p] for p in ps], ps)):
        print(guarda(os.path.basename(ruta) + '.' + p, corto(t) if breve else t))


def main():
    a = sys.argv[1:]
    if len(a) >= 2 and a[0] == 'prueba':
        det = '-d' in a
        return prueba([x for x in a[1:] if x != '-d'], det)
    if len([x for x in a if x != '-d']) == 2 and a[0] == 'modulo':
        return modulo([x for x in a[1:] if x != '-d'][0], '-d' in a)
    if len([x for x in a if x != '-m']) == 3 and a[0] == 'combina':
        return combina(*[x for x in a[1:] if x != '-m'], '-m' in a)
    if 2 <= len(a) <= 4 and a[0] == 'ordenes':
        return ordenes(a[1], int(a[2]) if len(a) > 2 else 1500, int(a[3]) if len(a) > 3 else 1)
    if 2 <= len(a) <= 4 and a[0] == 'busca':
        return busca(a[1], float(a[2]) if len(a) > 2 else 60, int(a[3]) if len(a) > 3 else 1)
    if a == ['inline']:
        return inline()
    if len(a) >= 2 and a[0] == 'argumentos':
        return argumentos(a[1:])
    if a[:1] == ['registros'] and len([x for x in a[1:] if x != '-a']) == 1:
        return registros([x for x in a[1:] if x != '-a'][0], '-a' in a)
    if len(a) == 2 and a[0] == 'orden':
        return orden(a[1])
    if len(a) == 2 and a[0] == 'bucles':
        return bucles(a[1])
    if len([x for x in a if x != '-c']) >= 3 and a[0] == 'pases':
        x = [x for x in a[1:] if x != '-c']
        return pases(x[0], x[1:], '-c' in a)
    print(__doc__)
    return 1


if __name__ == '__main__':
    sys.exit(main())
