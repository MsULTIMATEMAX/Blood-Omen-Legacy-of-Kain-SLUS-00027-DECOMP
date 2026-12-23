#!/usr/bin/env python3
"""Nombres del juego: los cambia en todo el proyecto y hace su tabla (docs/NOMBRES.md).

  nombres.py aplica lista.txt   cambia los nombres de la lista en src, include, docs y tools
  nombres.py archivos           llama a cada archivo de src/ con una sola funcion como a ella
  nombres.py tabla              escribe docs/NOMBRES.md a partir de config/nombres.txt
  nombres.py comenta            pone la explicacion de cada variable donde se declara (include, src)
  nombres.py revisa             comprueba que todo cuadra (lo llama tools/check_env.sh)
  nombres.py quedan [cuantos]   lo mas usado que sigue sin nombre

La lista lleva una linea por nombre, `ANTIGUO NUEVO | que es y como se sabe`:
  func_80059830 Pill_Abre | abre PILL.BIG y lee su indice
  D_800A7BF4 g_kain | puntero a Kain, el jugador
  Pill_Abre Pill_AbreIndice | ...   para corregir un nombre ya puesto
  Objeto800A7BF4 Kain               tipo: lo explica su declaracion
  Kain.unk0 vida                    campo: igual, y solo en esa estructura
  Kain_Mapa.c Kain_Movimiento.c     archivo con varias funciones: lo explica docs/MODULOS.md
Los tipos se cambian antes que los campos. Los nombres de funciones y variables van a
config/nombres.txt (lo lee splat), con su explicacion, que es la que vale: `tabla` y `comenta`
la copian a los demas sitios. Los campos necesitan libclang
(.venv/bin/pip install libclang==18.1.1 y .venv/bin/python), que sabe de que estructura es
cada `unk0`. El archivo de una funcion sola cambia de nombre con ella."""
import bisect, collections, glob, multiprocessing, os, re, sys, textwrap, unicodedata

R = os.path.realpath(os.path.join(os.path.dirname(__file__), '..'))
NOMBRES = os.path.join(R, 'config', 'nombres.txt')
SIMBOLOS = os.path.join(R, 'config', 'symbol_addrs.txt')
TABLA = os.path.join(R, 'docs', 'NOMBRES.md')
MODULOS = os.path.join(R, 'docs', 'MODULOS.md')
MAPA = os.path.join(R, 'config', 'main.yaml')
VARIABLES = os.path.join(R, 'include', 'variables.h')
BASE = 0x8000F800  # direccion - posicion en el ejecutable
FORMA = {'func': r'[A-Z][A-Za-z0-9]*_[A-Z][A-Za-z0-9]*', 'var': r'g_[a-z][a-z0-9_]*', 'tipo': r'[A-Z][A-Za-z0-9]*',
         'campo': r'[a-z][a-z0-9_]*', 'archivo': r'[A-Z][A-Za-z0-9]*(?:_[A-Z][A-Za-z0-9]*)?'}
LINEA = re.compile(r'(?m)^(\w+) = 0x([0-9A-F]{8}); //((?: \w+:\S+)*)  (.+)$')
COMENTARIO = re.compile(rb'/\*.*?\*/', re.S)
# definicion de una funcion, tambien las antiguas (los tipos de los parametros, detras del parentesis)
DEFINICION = r'(?m)^[A-Za-z_][^\n;={}()]*\b(\w+)\((?:[^;{}()]|\([^;{}()]*\))*\)\s*(?:[A-Za-z_][^;{}()]*;\s*)*\{'


def lee(ruta):
    with open(ruta, encoding='utf-8') as f:
        return f.read()


def escribe(ruta, t):
    with open(ruta, 'w', encoding='utf-8') as f:
        f.write(t)


def codigo():
    return sorted(glob.glob(R + '/src/*.c') + glob.glob(R + '/include/*.h'))


def textos():
    """Todo lo que menciona nombres, menos las pruebas sueltas del compilador."""
    r = codigo() + glob.glob(R + '/docs/*.md') + glob.glob(R + '/tools/*.*') + glob.glob(R + '/tools/cerca/*.*')
    r += [R + '/README.md', R + '/config/constantes.txt', MAPA, SIMBOLOS, NOMBRES]
    fuera = [TABLA, os.path.realpath(__file__)]
    return sorted(x for x in r if os.path.isfile(x) and x not in fuera)


def puestos():
    """[(direccion, nombre, atributos, explicacion)] de config/nombres.txt."""
    return sorted((int(d, 16), n, a.split(), e) for n, d, a, e in LINEA.findall(lee(NOMBRES)))


def prefijos():
    """Prefijo -> que agrupa, de la cabecera de config/nombres.txt."""
    return dict(re.findall(r'(?m)^//   (\w+)_ +(.+)$', lee(NOMBRES)))


def funciones():
    """Nombre -> (direccion, archivo) de las funciones de src/ segun su comentario `/* 0x80012345: ...`."""
    r = {}
    for f in glob.glob(R + '/src/*.c'):
        for m in re.finditer(DEFINICION, lee(f)):
            antes = m.string[:m.start()].rstrip()
            c = re.match(r'/\*\s*\(?0x([0-9A-Fa-f]{8})', antes[antes.rfind('/*'):]) if antes.endswith('*/') else None
            if '_' in m[1] or m[1] == 'main':
                r.setdefault(m[1], (int(c[1], 16) if c else 0, os.path.basename(f)))
    return r


# ---------------------------------------------------------------- archivos
def archivos():
    """[(principio, final, nombre sin .c)] de src/, en el orden del ejecutable (config/main.yaml)."""
    t = re.findall(r'(?m)^ *- \[0x([0-9A-F]+), (c|asm|data)\b(?:, (\w+))?', lee(MAPA))
    t = [(int(x, 16) + BASE, k, n) for x, k, n in t]
    return [(a, t[i + 1][0], n) for i, (a, k, n) in enumerate(t) if k == 'c']


def dentro(donde=None):
    """Nombre de cada archivo, sin .c -> [(direccion, funcion)] que tiene."""
    r = collections.defaultdict(list)
    for n, (d, f) in (donde or funciones()).items():
        r[f[:-2]].append((d, n))
    return {f: sorted(v) for f, v in r.items()}


def mueve(cambios):
    """Cambia el nombre de archivos de src/ ({viejo: nuevo}, sin .c) y todas sus menciones."""
    if not cambios:
        return
    patron = re.compile(r'\b(%s)(?=\.c\b)' % '|'.join(cambios))
    for f in textos():
        t = lee(f)
        s = patron.sub(lambda m: cambios[m[1]], t)
        if f == MAPA:
            s = re.sub(r'(?m)^( *- \[0x[0-9A-F]+, [.\w]+, )(\w+)(?=\])', lambda m: m[1] + cambios.get(m[2], m[2]), s)
        if s != t:
            escribe(f, reparte(s) if f.endswith(('.c', '.h')) else s)
    for v, n in cambios.items():
        os.rename('%s/src/%s.c' % (R, v), '%s/src/%s.c' % (R, n))
    print('%d archivos con nombre nuevo; falta python3 tools/cabecera.py' % len(cambios))


def pone_archivos():
    """El archivo de una funcion sola se llama como ella."""
    mueve({f: v[0][1] for f, v in dentro().items() if len(v) == 1 and v[0][1] != f})
    tabla()


def revisa_archivos(donde, pre):
    """Fallos en los nombres de los archivos y en config/main.yaml (lo demas, tools/modulo.py revisa)."""
    mal, tiene, tramos = [], dentro(donde), {n: a for a, _, n in archivos()}
    solo_datos = set(re.findall(r'(?m)^ *- \[0x[0-9A-F]+, \.s?data, (\w+)\]', lee(MAPA)))  # tablas, sin funciones
    hay = {os.path.basename(f)[:-2] for f in glob.glob(R + '/src/*.c')}
    mal += ['src/%s.c: no esta en config/main.yaml y no se compila' % n for n in sorted(hay - set(tramos) - solo_datos)]
    mal += ['config/main.yaml: no existe src/%s.c' % n for n in sorted(set(tramos) - hay)]
    mal += ['%s: hay otro archivo que solo cambia en las mayusculas' % n for n, k in
            collections.Counter(n.lower() for n in hay).items() if k > 1]
    for n in sorted(hay & set(tramos)):
        fs, a = tiene.get(n, []), tramos[n]
        if fs and fs[0][0] != a:
            mal.append('src/%s.c: empieza en 0x%08X y config/main.yaml dice 0x%08X' % (n, fs[0][0], a))
        if len(fs) == 1 and fs[0][1] != n:
            mal.append('src/%s.c: solo tiene %s y se llama como ella: python3 tools/nombres.py archivos' % (n, fs[0][1]))
        if len(fs) < 2:
            continue
        usa = collections.Counter(x.split('_')[0] for _, x in fs)
        if not re.fullmatch(FORMA['archivo'], n) or n in donde or usa[n.split('_')[0]] != max(usa[p] for p in usa if p in pre):
            mal.append('src/%s.c: con varias funciones se llama Prefijo_Tema, con el prefijo de la mayoria' % n)
    for f in textos():
        for n in sorted(set(re.findall(r'\bsrc/(\w+)\.c\b', lee(f))) - hay):
            if not re.fullmatch(r'[A-Z]+|[a-z]', n):  # src/ARCHIVO.c y src/a.c son ejemplos
                mal.append('%s: no existe src/%s.c' % (os.path.relpath(f, R), n))
    return mal


# ---------------------------------------------------------------- campos
def _miembros(ruta):
    """[(archivo, posicion, estructura, campo, funcion)] que usa o declara un .c, segun clang."""
    import ctypes
    from clang import cindex as C
    lugar = C.conf.lib.clang_getSpellingLocation  # donde esta escrito, aunque sea dentro de una macro
    lugar.argtypes = [C.SourceLocation, ctypes.POINTER(C.c_object_p), ctypes.POINTER(ctypes.c_uint),
                      ctypes.POINTER(ctypes.c_uint), ctypes.POINTER(ctypes.c_uint)]
    lugar.restype = None

    def sitio(c):
        f, l, k, o = C.c_object_p(), ctypes.c_uint(), ctypes.c_uint(), ctypes.c_uint()
        lugar(c.location, ctypes.byref(f), ctypes.byref(l), ctypes.byref(k), ctypes.byref(o))
        return (os.path.realpath(C.File(f).name), o.value) if f else None

    def duena(d):
        d = d.semantic_parent
        while d and (not d.spelling or '(' in d.spelling):  # union o struct sin nombre dentro de otro
            d = d.semantic_parent
        return d.spelling if d else ''

    tu = C.Index.create().parse(ruta, args=['-std=gnu89', '-nostdinc', '-I' + R + '/include', '-U__GNUC__', '-D__GNUC__=2',
                                            '-DPSX', '-D_LANGUAGE_C', '-w', '--target=mipsel-none-elf'])
    r = set()

    def baja(c, dentro):
        for h in c.get_children():
            d = h.spelling if h.kind == C.CursorKind.FUNCTION_DECL and h.is_definition() else dentro
            campo = h.referenced if h.kind == C.CursorKind.MEMBER_REF_EXPR else h if h.kind == C.CursorKind.FIELD_DECL else None
            if campo is not None and campo.spelling:
                s = sitio(h)
                if s and s[0].startswith(R):
                    r.add((s[0], s[1], duena(campo), campo.spelling, d))
            baja(h, d)
    baja(tu.cursor, '')
    return sorted(r)


def miembros():
    try:
        import clang.cindex  # noqa: F401
    except ImportError:
        sys.exit('Para cambiar campos hace falta libclang: .venv/bin/pip install libclang==18.1.1, y despues '
                 '.venv/bin/python tools/nombres.py ...')
    with multiprocessing.Pool(max(1, min(4, os.cpu_count() or 1))) as p:
        return sorted({x for r in p.imap_unordered(_miembros, sorted(glob.glob(R + '/src/*.c')), chunksize=8) for x in r})


def sin_eco(comentario, nombres):
    """`segun su tipo (unk52)` pasa a ser `segun su tipo (tipo)`: quita la repeticion."""
    n = '|'.join(sorted(set(nombres), key=len, reverse=True)).encode()
    return re.sub(rb'\b(' + n + rb') (?:\1\b|\(\1\))', rb'\1', comentario)


def reparte(t, tope=104, ancho=100):
    """Vuelve a repartir a 100 columnas los parrafos de los comentarios que se pasan de 104."""
    def comentario(m):
        lineas = m[0][2:-2].split('\n')
        if any(l.strip() and not re.match(r' \*( |$)', l) for l in lineas[1:]):
            return m[0]
        lineas = [lineas[0].strip()] + [l[2:].rstrip()[1:] for l in lineas[1:]]
        parrafos = []
        for l in lineas:
            if not parrafos or not l or not parrafos[-1][-1] or re.match(r' *- ', l) or re.match(r' {4}', l):
                parrafos.append([])
            parrafos[-1].append(l)
        r = []
        for k in parrafos:
            if max(map(len, k)) + 3 <= tope or re.match(r' {4}', k[0]) or any(re.search(r'\S {3}', l) for l in k):
                r += k
                continue
            sangria = re.match(r' *(?:- )?', k[0])[0]
            r += textwrap.wrap(' '.join(l.strip() for l in k), ancho - 3, initial_indent=sangria[:-2] if sangria.endswith('- ') else sangria,
                               subsequent_indent=' ' * len(sangria), break_long_words=False, break_on_hyphens=False)
        s = '/* ' + '\n * '.join(r).replace('\n * \n', '\n *\n') + ' */'
        return s if len(s.split('\n')[-1]) <= tope else s[:-3] + '\n */'
    return re.sub(r'(?m)^/\* .*?\*/(?=[ \t]*$)', comentario, t, flags=re.S)


def en_macros(textos, f, macro, campo):
    """Donde sale un campo dentro de una macro, o de las que usa: [(archivo, posicion)]."""
    r, mira, vistas = [], [macro], set()
    while mira:
        x = mira.pop()
        vistas.add(x)
        for g in [f] + [g for g in textos if g.endswith('.h')]:
            for m in re.finditer(rb'(?m)^[ \t]*#[ \t]*define[ \t]+' + x + rb'\b((?:[^\n\\]|\\\n|\\.)*)', textos[g]):
                r += [(g, m.start(1) + y.start(1)) for y in re.finditer(rb'(?:\.|->)\s*(' + campo + rb')\b', m[1])]
                mira += [y for y in set(re.findall(rb'\b[A-Za-z_]\w*\b', m[1])) - vistas if y != campo]
    return r


def cambia_campos(lista):
    """lista: {(estructura, campo): nuevo}. En el codigo no hay duda; en los comentarios se cambia si
    la funcion (o la declaracion) solo usa ese campo en una estructura, y si no se avisa."""
    todos = miembros()
    campos = {(s, c) for _, _, s, c, _ in todos}
    for (s, c), n in lista.items():
        if (s, c) not in campos:
            sys.exit('%s.%s: no existe' % (s, c))
        if (s, n) in campos:
            sys.exit('%s.%s: ya hay un campo con ese nombre' % (s, n))
    cambios, usan = collections.defaultdict(dict), collections.defaultdict(set)
    binarios = {}
    for f in codigo():
        with open(f, 'rb') as h:
            binarios[f] = h.read()
    for f, o, s, c, d in todos:
        usan[f, d].add((s, c))
        n, b = lista.get((s, c)), c.encode()
        sitios = [(f, o)]
        if not re.match(b + rb'\b', binarios[f][o:o + 80]):  # sale de una macro: clang dice donde se usa
            macro = re.match(rb'\w+', binarios[f][o:o + 80])
            sitios = en_macros(binarios, f, macro[0], b) if macro else []
            if n and not sitios:
                sys.exit('%s: en %d no encuentro %s.%s' % (f, o, s, c))
        for g, q in sitios:
            if cambios[g].setdefault(q, (c, n)) != (c, n):
                sys.exit('%s: una macro usa %s de dos estructuras' % (g, c))
    dudas = []
    tipo_de = {v: s for s, v in re.findall(r'(?m)^extern (\w+) \*?(\w+)', lee(R + '/include/variables.h'))}
    for f, b in binarios.items():
        hecho = {o: (c, n) for o, (c, n) in cambios.get(f, {}).items() if n}
        # a que funcion o declaracion pertenece cada comentario: a la que lo contiene o a la siguiente
        limites = [(m.start(), m[1].decode()) for m in re.finditer(DEFINICION.encode(), b)]
        cierres = [(m.end(), m[1].decode()) for m in re.finditer(rb'(?m)^\}\s*(\w*);', b)]
        nombres = {c for _, c in lista}
        for m in COMENTARIO.finditer(b):
            for x in re.finditer(rb'\b(\w+)\b', m[0]):
                c = x[1].decode()
                if c not in nombres:
                    continue
                o = m.start() + x.start()
                base = re.search(rb'(\w+)(?:\[[^\]]*\])?(?:->|\.)$', b[max(m.start(), o - 60):o])
                base = base and base[1].decode()
                if base and (tipo_de.get(base, base), c) in campos:  # g_kain->vida, Kain.vida
                    s = {tipo_de.get(base, base)}
                elif f.endswith('.h'):
                    i = bisect.bisect(cierres, (o,))
                    s = {cierres[i][1]} if i < len(cierres) else set()
                    s = {k for k in s if (k, c) in campos}
                else:
                    i = bisect.bisect(limites, (m.end(), ''))
                    dentro = i and b.rfind(b'\n}', limites[i - 1][0], o) < 0
                    d = limites[i - 1 if dentro else i][1] if dentro or i < len(limites) else ''
                    s = {k for k, q in usan.get((f, d), ()) if q == c}
                if len(s) == 1:
                    n = lista.get((next(iter(s)), c))
                    if n:
                        hecho[o] = (c, n)
                else:
                    i, j = b.rfind(b'\n', 0, o) + 1, b.find(b'\n', o)
                    dudas.append('%s:%d: %s: %s' % (os.path.relpath(f, R), b.count(b'\n', 0, o) + 1, c, b[i:j].decode().strip()[:150]))
        if hecho:
            t, i = [], 0
            for o in sorted(hecho):
                c, n = hecho[o]
                t += [b[i:o], n.encode()]
                i = o + len(c)
            escribe(f, reparte(COMENTARIO.sub(lambda m: sin_eco(m[0], lista.values()), b''.join(t) + b[i:]).decode()))
    print('campos: %d nombres; %d menciones en comentarios sin cambiar, por no saber de que estructura son' % (len(lista), len(dudas)))
    print('\n'.join(dudas))


# ---------------------------------------------------------------- nombres
def aplica(ruta):
    """Comprueba toda la lista antes de tocar nada."""
    sueltos, campos, lineas, modulos, mal = {}, {}, {}, {}, []
    solo = ''.join(COMENTARIO.sub(b' ', lee(f).encode()).decode() for f in codigo())
    palabras, vistos = set(re.findall(r'\w+', solo)), {n: (d, a) for d, n, a, _ in puestos()}
    pre = prefijos()
    for l in lee(ruta).split('\n'):
        l = l.strip()
        if not l or l.startswith('#'):
            continue
        par, _, que = (x.strip() for x in l.partition('|'))
        if len(par.split()) != 2:
            mal.append('no entiendo: ' + l)
            continue
        viejo, nuevo = par.split()
        if viejo.endswith('.c'):
            v, n = viejo[:-2], re.sub(r'\.c$', '', nuevo)
            if not os.path.exists(R + '/src/' + viejo) or os.path.exists(R + '/src/%s.c' % n):
                mal.append('%s: ese archivo no existe, o ya hay otro que se llama %s.c' % (viejo, n))
            if not re.fullmatch(FORMA['archivo'], n) or n.split('_')[0] not in pre or n in vistos:
                mal.append('%s: un archivo con varias funciones se llama Prefijo_Tema' % nuevo)
            modulos[v] = n
            continue
        m = re.fullmatch(r'(func|D)_([0-9A-F]{8})', viejo)
        d, atr = vistos.get(viejo) or ((int(m[2], 16), ['type:func'] if m[1] == 'func' else []) if m else (None, []))
        clase = 'campo' if '.' in viejo else 'tipo' if d is None else 'func' if 'type:func' in atr else 'var'
        if not re.fullmatch(FORMA[clase], nuevo):
            mal.append('%s: no tiene la forma de los nombres de esta clase (%s)' % (nuevo, FORMA[clase]))
        if clase == 'campo':
            campos[tuple(viejo.split('.'))] = nuevo
            continue
        if viejo not in palabras and clase != 'var':
            mal.append(viejo + ': no esta en el codigo')
        if nuevo in palabras or nuevo in vistos or nuevo in sueltos.values():
            mal.append(nuevo + ': ya se usa')
        sueltos[viejo] = nuevo
        if d is not None:
            if clase == 'func' and nuevo.split('_')[0] not in pre:
                mal.append('%s: su prefijo no esta en la cabecera de config/nombres.txt' % nuevo)
            if not que or re.search(r'[;:]', que):
                mal.append('%s: falta la explicacion, o lleva ; o : (splat no los admite)' % nuevo)
            lineas[d] = (nuevo, atr, que)
    if mal:
        sys.exit('\n'.join(mal))
    # una variable que ya estaba declarada con su tamano pasa de un archivo al otro
    t = lee(SIMBOLOS)
    for m in re.finditer(r'(?m)^(D_([0-9A-F]{8})) = 0x[0-9A-F]+; //((?: \w+:\S+)*).*\n', t):
        d = int(m[2], 16)
        if d in lineas:
            lineas[d] = (lineas[d][0], m[3].split(), lineas[d][2])
            t = t.replace(m[0], '')
    escribe(SIMBOLOS, t)
    if sueltos:
        patron = re.compile(r'\b(%s)(?![0-9A-Za-z])' % '|'.join(sorted(sueltos, key=len, reverse=True)))
        n = 0
        for f in textos():
            t = lee(f)
            s, k = patron.subn(lambda m: sueltos[m[1]], t)
            if k:
                escribe(f, reparte(s) if f.endswith(('.c', '.h')) else s)
                n += k
        t = lee(NOMBRES)
        cabeza = t[:LINEA.search(t).start()] if LINEA.search(t) else t.rstrip('\n') + '\n\n'
        todos = {d: (x, a, e) for d, x, a, e in puestos()}
        todos.update(lineas)
        escribe(NOMBRES, cabeza + ''.join('%s = 0x%08X; //%s  %s\n' % (x, d, ''.join(' ' + k for k in a), e)
                                         for d, (x, a, e) in sorted(todos.items())))
        print('%d nombres, %d cambios' % (len(sueltos), n))
    if campos:
        cambia_campos({(sueltos.get(s, s), c): n for (s, c), n in campos.items()})
    for v, n in sueltos.items():  # el archivo de una funcion sola; sus menciones ya estan cambiadas
        if os.path.exists(R + '/src/%s.c' % v):
            os.rename(R + '/src/%s.c' % v, R + '/src/%s.c' % n)
    mueve(modulos)
    tabla()
    comenta()


def cuenta():
    """(funciones con nombre, todas), (variables con nombre, todas), campos sin nombre"""
    t = ''.join(COMENTARIO.sub(b' ', lee(f).encode()).decode() for f in codigo())
    con = {n for _, n, _, _ in puestos()} & set(re.findall(r'\w+', t))
    fc, vc = [n for n in con if not n.startswith('g_')], [n for n in con if n.startswith('g_')]
    fs, vs = (set(re.findall(r'\b%s_([0-9A-F]{8})(?![0-9A-Za-z])' % k, t)) for k in ('func', 'D'))
    return (len(fc), len(fc) + len(fs)), (len(vc), len(vc) + len(vs)), len(set(re.findall(r'\bunk[0-9A-F]+\b', t)))


def hoja():
    """El texto de docs/NOMBRES.md."""
    (fc, ft), (vc, vt), _ = cuenta()
    donde, pre = funciones(), prefijos()
    s = ['# Nombres del juego', '',
         'Generado con `python3 tools/nombres.py tabla` a partir de `config/nombres.txt`: no se edita a mano.', '',
         '**Todos estos nombres los hemos puesto en este proyecto.** Los originales no se conocen: el ejecutable no trae '
         'símbolos. Un nombre se pone solo cuando hay pruebas de lo que hace, y las pruebas están en el comentario de cada '
         'función (`src/`) o variable (`include/variables.h`). Lo que no se sabe sigue como `func_XXXXXXXX`, `D_XXXXXXXX` o '
         '`unkXX`. Los nombres de la PsyQ y de la BIOS son los de Sony (`config/symbol_addrs.txt`).', '',
         '| | Con nombre | En total |', '|---|---:|---:|',
         '| Funciones | %d (%d %%) | %d |' % (fc, 100 * fc // ft, ft), '| Variables | %d (%d %%) | %d |' % (vc, 100 * vc // vt, vt), '',
         'Cada función está en el archivo de `src/` que se llama como ella, salvo que la última columna diga otro: son los '
         'que tienen varias funciones (`docs/MODULOS.md`).', '',
         '## Prefijos', '', '| Prefijo | Qué agrupa |', '|---|---|']
    s += ['| `%s_` | %s |' % (p, q) for p, q in pre.items()] + ['| `g_` | Variables globales |', '']
    filas = puestos()
    for p, q in pre.items():
        f = [(d, n, e) for d, n, _, e in filas if n.split('_')[0] == p]
        if f:
            s += ['## `%s_`: %s' % (p, q), '', '| Dirección | Función | Qué hace | Archivo |', '|---|---|---|---|']
            for d, n, e in f:
                sitio = donde.get(n, (0, '?'))[1]
                s.append('| 0x%08X | `%s` | %s | %s |' % (d, n, e.replace('|', '\\|'), '' if sitio == n + '.c' else '`%s`' % sitio))
            s.append('')
    s += ['## Variables', '', '| Dirección | Variable | Qué es |', '|---|---|---|']
    s += ['| 0x%08X | `%s` | %s |' % (d, n, e.replace('|', '\\|')) for d, n, _, e in filas if n.startswith('g_')]
    return '\n'.join(s) + '\n'


def tabla():
    escribe(TABLA, hoja())


def comentadas(ancho=120):
    """{archivo: texto} con la explicacion de config/nombres.txt detras de cada variable, sin acentos: las
    `extern` de include/variables.h y las definidas en src/."""
    que = {n: ''.join(c for c in unicodedata.normalize('NFD', e) if not unicodedata.combining(c)) for _, n, _, e in puestos()}

    def linea(m):
        if m[2] not in que:
            return m[0]
        s = '%s /* %s */' % (m[1], que[m[2]])
        if len(s) <= ancho:
            return s
        n = len(m[1]) + 1
        return m[1] + ' /* ' + ('\n' + ' ' * n + ' * ').join(textwrap.wrap(que[m[2]], max(ancho - n - 6, 40), break_long_words=False)) + ' */'
    detras = r'[ \t]*(?:/\*(?:[^*]|\*(?!/))*\*/)?[ \t]*$'
    r = {VARIABLES: re.sub(r'(?m)^(extern [^;\n]*?\b(\w+)(?:\[[^\]\n]*\])*;)' + detras, linea, lee(VARIABLES))}
    for f in glob.glob(R + '/src/*.c'):
        r[f] = re.sub(r'(?m)^((?!extern|typedef|return)[a-z][^;\n(){}=]*?\b(g_\w+)(?:\[[^\]\n]*\])*(?: = [^;\n"]*)?;)' + detras, linea, lee(f))
    return r


def comenta():
    for f, t in comentadas().items():
        if t != lee(f):
            escribe(f, t)


def revisa():
    """Lista de fallos: nombres a medias, repetidos, sin explicar o que no son de su direccion."""
    mal, filas, donde, pre = [], puestos(), funciones(), prefijos()
    t = lee(NOMBRES)
    for l in t.split('\n'):
        if l and not l.startswith('//') and not LINEA.fullmatch(l):
            mal.append('config/nombres.txt: no entiendo: ' + l)
    for que, x in (('direccion', ['0x%08X' % d for d, _, _, _ in filas]), ('nombre', [n for _, n, _, _ in filas])):
        mal += ['%s repetido en config/nombres.txt: %s' % (que, k) for k, v in collections.Counter(x).items() if v > 1]
    for d, n, a, _ in filas:
        f = 'type:func' in a
        if not re.fullmatch(FORMA['func' if f else 'var'], n) or f and n.split('_')[0] not in pre:
            mal.append('%s: no sigue la forma de los nombres o su prefijo no esta explicado' % n)
        if f and donde.get(n, (0,))[0] != d:
            mal.append('%s: el comentario de la funcion en src/ no dice 0x%08X' % (n, d))
    usos = collections.Counter(re.findall(r'\w+', ' '.join(COMENTARIO.sub(b' ', lee(f).encode()).decode() for f in glob.glob(R + '/src/*.c'))))
    for d, n, a, e in filas:
        if 'type:func' in a and (usos[n] < 2) != ('nadie la llama' in e.lower() or 'no la llama nadie' in e.lower()):
            mal.append('%s: %s' % (n, 'su explicacion dice que nadie la llama, y no es verdad' if usos[n] > 1 else 'nadie la llama y su explicacion no lo dice'))
    mal += revisa_archivos(donde, pre)
    viejos = {'%08X' % d for d, _, _, _ in filas}
    for f in textos():
        for m in re.finditer(r'\b(?:func|D)_([0-9A-F]{8})(?![0-9A-Za-z])', lee(f)):
            if m[1] in viejos:
                mal.append('%s: queda el nombre antiguo %s' % (os.path.relpath(f, R), m[0]))
    if not mal and (not os.path.exists(TABLA) or lee(TABLA) != hoja()):
        mal.append('docs/NOMBRES.md no esta al dia: python3 tools/nombres.py tabla')
    if not mal:
        for f, t in sorted(comentadas().items()):
            if t != lee(f):
                mal.append('%s no lleva las explicaciones de config/nombres.txt: python3 tools/nombres.py comenta' % os.path.relpath(f, R))
    if not mal:
        (fc, ft), (vc, vt), u = cuenta()
        print('nombres: %d de %d funciones y %d de %d variables; quedan %d campos unkXX; %d archivos, %d con varias funciones' % (
            fc, ft, vc, vt, u, len(archivos()), sum(len(v) > 1 for v in dentro(donde).values())))
    return mal


def quedan(n):
    t = [(os.path.basename(f), COMENTARIO.sub(b' ', lee(f).encode()).decode()) for f in glob.glob(R + '/src/*.c')]
    for que, p in (('funciones', r'\bfunc_[0-9A-F]{8}(?![0-9A-Za-z])'), ('variables', r'\bD_[0-9A-F]{8}\b'), ('campos', r'\bunk[0-9A-F]+\b')):
        usos, donde = collections.Counter(), collections.defaultdict(set)
        for f, s in t:
            for x in re.findall(p, s):
                usos[x] += 1
                donde[x].add(f)
        print('%s sin nombre: %d (nombre, usos/archivos)' % (que, len(usos)))
        print('  ' + ' '.join('%s %d/%d' % (x, k, len(donde[x])) for x, k in usos.most_common(n)))


if __name__ == '__main__':
    a = sys.argv[1:]
    if len(a) == 2 and a[0] == 'aplica':
        aplica(a[1])
    elif a == ['archivos']:
        pone_archivos()
    elif a == ['tabla']:
        tabla()
    elif a == ['comenta']:
        comenta()
    elif a == ['revisa']:
        fallos = revisa()
        if fallos:
            sys.exit('\n'.join(fallos))
    elif a and a[0] == 'quedan':
        quedan(int(a[1]) if len(a) > 1 else 30)
    else:
        sys.exit(__doc__)
