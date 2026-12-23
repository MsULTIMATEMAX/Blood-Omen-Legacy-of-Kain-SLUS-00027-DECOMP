#!/usr/bin/env python3
"""Los nombres de los numeros: include/constantes.h dice cuanto vale cada uno y
config/constantes.txt, en que sitios del codigo se usan los que empiezan igual. Si el prefijo
lleva detras una |, son bits, y un numero puede llevar varios nombres: A | B. Un sitio puede estar en
varios grupos: vale el primero que tiene nombre para el numero.

    .venv/bin/python tools/constantes.py sitios [PATRON ...]   que numeros (o nombres) van a cada sitio
    .venv/bin/python tools/constantes.py vecinos PATRON ...    con que otros sitios se copia o se compara
    .venv/bin/python tools/constantes.py copias                sitios sin grupo, con numeros que tendrian nombre en
                                                               otro con el que se copian o se comparan
    .venv/bin/python tools/constantes.py aplica [PREFIJO ...]  cambia los numeros de src/ por su nombre
    .venv/bin/python tools/constantes.py prueba [PREFIJO ...]  lo mismo sin tocar nada: ensena como quedaria cada linea
    .venv/bin/python tools/constantes.py revisa                sale con error si queda un numero que ya tiene
                                                               nombre, si un sitio usa un nombre de otro grupo,
                                                               si sobra un sitio o si un comentario o un documento
                                                               dice un nombre que no existe (lo llama check_env.sh)

Un sitio es un lugar que siempre guarda lo mismo, y se escribe asi:
    Kain.forma               un campo
    g_efecto_kain->tipo      el campo de una variable en concreto (manda sobre Efecto.tipo)
    g_hechizo                una variable
    g_rapidas[][]            una tabla: lo que hay dentro
    g_hechizo_cargas@        una tabla: el numero que va entre los primeros corchetes
    Sonido_Toca#0            un parametro (el primero es el 0)
    Mapa_MiraTeleport()      lo que devuelve una funcion
    Kain_DaPaso:tipo         una variable local
Un numero va a un sitio si se le asigna, se le suma como bit, se compara con el o esta en un `case`.
Si en un sitio hay un numero que no es lo que dice su nombre, se apunta en config/constantes.txt con SALVO: el sitio,
como se usa y el numero (Partida_MuestraAviso#0>=10, que pregunta si tiene dos cifras).
Necesita libclang (lo instala tools/setup.sh)."""
import collections, ctypes, functools, glob, multiprocessing, os, re, sys
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CABECERA, SITIOS = R + '/include/constantes.h', R + '/config/constantes.txt'
ARGS = ['-std=gnu89', '-nostdinc', '-I' + R + '/include', '-U__GNUC__', '-D__GNUC__=2', '-DPSX', '-D_LANGUAGE_C', '-w',
        '--target=mipsel-none-elf']
IGUALA = {15: '==', 16: '!=', 11: '<', 12: '>', 13: '<=', 14: '>=', 22: '='}
BITS = {17: '&', 18: '^', 19: '|', 26: '+=', 30: '&=', 31: '^=', 32: '|='}
NUMERO = re.compile(rb"0[xX][0-9A-Fa-f]+[uUlL]*|\d+[uUlL]*|[A-Z]\w+")  # o el nombre que ya lleva


real = functools.lru_cache(None)(os.path.realpath)


def analiza(ruta):
    """([(archivo, posicion, linea, texto, valor, como, sitio, funcion)], [(sitio, sitio)]) de un .c"""
    from clang import cindex as C
    K, lib = C.CursorKind, C.conf.lib
    donde = lib.clang_getSpellingLocation  # donde esta escrito, aunque sea dentro de una macro
    donde.argtypes = [C.SourceLocation, ctypes.POINTER(C.c_object_p)] + [ctypes.POINTER(ctypes.c_uint)] * 3
    donde.restype = None
    for n in ('Binary', 'Unary'):
        getattr(lib, 'clang_getCursor%sOperatorKind' % n).argtypes = [C.Cursor]
        getattr(lib, 'clang_getCursor%sOperatorKind' % n).restype = ctypes.c_int
    binario, unario = lib.clang_getCursorBinaryOperatorKind, lib.clang_getCursorUnaryOperatorKind
    tu = C.Index.create().parse(ruta, args=ARGS)
    textos, numeros, unidos, aqui = {}, [], [], ['']

    def lugar(c):
        f, l, k, o = C.c_object_p(), ctypes.c_uint(), ctypes.c_uint(), ctypes.c_uint()
        donde(c.location, ctypes.byref(f), ctypes.byref(l), ctypes.byref(k), ctypes.byref(o))
        return (real(C.File(f).name), o.value, l.value) if f else None

    def texto(f):
        if f not in textos:
            with open(f, 'rb') as h:
                textos[f] = h.read()
        return textos[f]

    def duena(d):
        d = d.semantic_parent
        while d and (not d.spelling or '(' in d.spelling):  # union o struct sin nombre dentro de otro
            d = d.semantic_parent
        return d.spelling if d else ''

    def pela(c):
        while c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR):
            h = [x for x in c.get_children() if x.kind != K.TYPE_REF]
            if len(h) != 1:
                break
            c = h[0]
        return c

    def sitio(c):
        c = pela(c)
        r = c.referenced
        if c.kind == K.MEMBER_REF_EXPR and r is not None and r.kind == K.FIELD_DECL:
            return duena(r) + '.' + c.spelling
        if c.kind == K.DECL_REF_EXPR and r is not None:
            if r.kind == K.PARM_DECL:
                for i, a in enumerate(r.semantic_parent.get_arguments()):
                    if a.spelling == r.spelling:
                        return '%s#%d' % (r.semantic_parent.spelling, i)
            if r.kind == K.VAR_DECL:
                return r.spelling if r.semantic_parent.kind == K.TRANSLATION_UNIT else '%s:%s' % (aqui[0], r.spelling)
        if c.kind == K.ARRAY_SUBSCRIPT_EXPR:
            b = sitio(next(c.get_children()))
            return b and b + '[]'
        if c.kind == K.CALL_EXPR and r is not None:
            return r.spelling + '()'
        if c.kind == K.UNARY_OPERATOR:
            h = next(c.get_children())
            b = sitio(h)
            return b and (b + '[]' if unario(c) == 6 else b if unario(c) in (1, 2, 3, 4) else None)
        if c.kind in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR) and binario(c) in (17, 22, 26, 27, 30, 31, 32):
            return sitio(next(c.get_children()))
        return None

    def base(c):
        """g_efecto_kain->tipo, si la expresion es un campo de una variable (si no, None)"""
        c = pela(c)
        if c.kind in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR) and binario(c) in (17, 22, 26, 27, 30, 31, 32):
            return base(next(c.get_children()))
        if c.kind != K.MEMBER_REF_EXPR:
            return None
        h = pela(next(c.get_children(), c))
        if h.kind == K.ARRAY_SUBSCRIPT_EXPR:
            h = pela(next(h.get_children()))
        return h.kind == K.DECL_REF_EXPR and h.spelling + '->' + c.spelling or None

    def numero(c):
        c, menos = pela(c), False
        if c.kind == K.UNARY_OPERATOR and unario(c) == 8:
            c, menos = pela(next(c.get_children())), True
        if c.kind != K.INTEGER_LITERAL and not (
                c.kind == K.DECL_REF_EXPR and c.referenced is not None and c.referenced.kind == K.ENUM_CONSTANT_DECL):
            return None
        p = lugar(c)
        m = p and p[0].startswith(R + '/') and NUMERO.match(texto(p[0]), p[1])
        if not m:
            return None
        t = m[0].decode()
        if t[0].isalpha():
            return p + (t, None)
        v = int(t.rstrip('uUlL'), 8 if re.fullmatch(r'0\d+', t.rstrip('uUlL')) else 0)
        return p + (('-' if menos else '') + t, -v if menos else v)

    def apunta(x, como, s, b=None):
        """Los numeros que pueden salir de la expresion x van al sitio s (de la variable b)."""
        n, c = numero(x), pela(x)
        if n:
            if s:
                numeros.append(n + (como, s, aqui[0], b or ''))
        elif c.kind == K.CONDITIONAL_OPERATOR:
            for y in list(c.get_children())[1:]:
                apunta(y, como, s, b)
        elif c.kind == K.BINARY_OPERATOR and binario(c) == 19:  # A | B
            for y in c.get_children():
                apunta(y, como, s, b)
        elif c.kind == K.UNARY_OPERATOR and unario(c) == 9:  # ~A
            apunta(next(c.get_children()), como, s, b)
        else:
            q = sitio(x)
            if q and s:
                unidos.append((s, q))

    def baja(c, elige):  # elige: el sitio del switch en el que esta
        if c.kind == K.FUNCTION_DECL and c.is_definition():
            aqui[0] = c.spelling
        h = list(c.get_children())
        if c.kind in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR) and len(h) == 2:
            o = binario(c)
            if o in IGUALA or o in BITS:
                a, b = sitio(h[0]), sitio(h[1])
                como = IGUALA.get(o) or BITS[o]
                if o in (22, 26, 30, 31, 32):
                    apunta(h[1], como, a, base(h[0]))
                elif numero(h[0]):
                    apunta(h[0], como, b, base(h[1]))
                elif a and o != 19:
                    apunta(h[1], como, a, base(h[0]))
                elif o in (15, 16) and b:
                    apunta(h[0], como, b, base(h[1]))
        elif c.kind == K.CALL_EXPR and c.referenced is not None:
            for i, a in enumerate(c.get_arguments()):
                apunta(a, ',', '%s#%d' % (c.referenced.spelling, i))
        elif c.kind == K.RETURN_STMT and h:
            apunta(h[0], 'return', aqui[0] + '()')
        elif c.kind == K.SWITCH_STMT:
            elige = sitio(h[0]), base(h[0])
        elif c.kind == K.CASE_STMT and elige:
            for x in h[:-1]:  # uno, o los dos extremos de `case A ... B:`
                apunta(x, 'case', *elige)
        elif c.kind == K.VAR_DECL and h:
            n = c.spelling if c.semantic_parent.kind == K.TRANSLATION_UNIT else '%s:%s' % (aqui[0], c.spelling)
            u = pela(h[-1])

            def lista(q, s):
                for y in q.get_children():
                    if pela(y).kind == K.INIT_LIST_EXPR:
                        lista(pela(y), s + '[]')
                    else:
                        apunta(y, '{}', s + '[]')
            if u.kind == K.INIT_LIST_EXPR:
                lista(u, n)
            elif c.type.kind != C.TypeKind.CONSTANTARRAY:
                apunta(h[-1], '=', n)
        elif c.kind == K.ARRAY_SUBSCRIPT_EXPR and len(h) == 2:
            b = sitio(h[0])
            if b:
                apunta(h[1], '[]', b + '@')
        for x in h:
            baja(x, elige)
    propios = []  # lo del propio archivo va detras de todas las cabeceras
    for c in reversed(list(tu.cursor.get_children())):
        p = lugar(c)
        if not p or p[0] != ruta:
            break
        propios.append(c)
    for c in reversed(propios):
        aqui[0] = ''
        baja(c, None)
    return numeros, unidos


def todos():
    try:
        import clang.cindex  # noqa: F401
    except ImportError:
        sys.exit('hace falta libclang: .venv/bin/pip install -r tools/requirements.txt, y despues .venv/bin/python '
                 'tools/constantes.py ...')
    with multiprocessing.Pool(max(1, min(4, os.cpu_count() or 1))) as p:
        r = p.map(analiza, sorted(glob.glob(R + '/src/*.c')), chunksize=5)
    return sorted({x for a, _ in r for x in a}), collections.Counter(x for _, u in r for x in u)


def lee(f):
    with open(f, encoding='utf-8') as h:
        return h.read()


def nombres():
    """{nombre: valor}, de los enum y los #define de include/constantes.h y los botones de include/psyq.h"""
    t, r = re.sub(r'/\*.*?\*/', '', lee(CABECERA) + lee(R + '/include/psyq.h'), flags=re.S), {}
    for m in re.finditer(r'(?m)^#define ([A-Z]\w+) (-?\w+) *$|^enum \{(.*?)\};', t, re.S | re.M):
        if m[1]:
            r[m[1]] = int(m[2], 0)
            continue
        v = -1
        for x in filter(None, (y.strip() for y in m[3].split(','))):
            n, _, e = (y.strip() for y in x.partition('='))
            v = eval(e, {'__builtins__': {}}, r) if e else v + 1
            r[n] = v
    return r


def grupos():
    """{sitio: [(prefijo, {valor: nombre}, si son bits)]}, de config/constantes.txt"""
    n, r = nombres(), collections.defaultdict(list)
    for l in re.sub(r'\\\n', ' ', lee(SITIOS)).split('\n'):
        l = l.split('//')[0].strip()
        if not l:
            continue
        prefijo, _, sitios = (x.strip() for x in l.partition('='))
        if prefijo == 'SALVO':
            r['SALVO'] += sitios.split()
            continue
        bits, prefijo = prefijo.endswith('|'), prefijo.rstrip('| ')
        valores = {}
        for k, v in n.items():
            if k.startswith(prefijo + '_' if prefijo != 'PAD' else 'PAD'):  # PADLup es de PsyQ
                if v in valores:
                    sys.exit('%s y %s valen lo mismo' % (valores[v], k))
                valores[v] = k
        if not valores:
            sys.exit('config/constantes.txt: %s_ no esta en include/constantes.h' % prefijo)
        for s in sitios.split():
            if any(x[0] == prefijo for x in r[s]):
                sys.exit('config/constantes.txt: %s sale dos veces en %s' % (s, prefijo))
            r[s].append((prefijo, valores, bits))
    return dict(r)


def nombra(v, valores, bits):
    """El nombre de v; si el grupo es de bits, los que hagan falta: A | B. None si no lo tiene."""
    if v in valores or not bits:
        return valores.get(v)
    n = []
    for k in sorted(valores, key=lambda k: (-bin(k).count('1'), -k)):
        if k and v & k == k:
            n.append(k)
            v &= ~k
    return ' | '.join(valores[k] for k in sorted(n)) if n and v == 0 else None


def quedan(solo=()):
    """({archivo: {posicion: (texto, nombre, linea, sitio)}}, sitios sin usar, nombres de otro grupo)"""
    g, r, usados, ajenos, conocidos = grupos(), collections.defaultdict(dict), set(), set(), nombres()
    salvo = g.pop('SALVO', [])
    for f, o, l, t, v, como, s, fn, b in todos()[0]:
        s = b if b in g else fn + ':' + b if fn + ':' + b in g else s
        usados.add(s)
        if '%s%s%s' % (s, como, v) in salvo:
            usados.add('%s%s%s' % (s, como, v))
            continue
        if v is None and s in g and t in conocidos and not any(t in x[1].values() for x in g[s]):
            ajenos.add((os.path.relpath(f, R), l, t, s))
        for prefijo, valores, bits in g.get(s, []) if v is not None else []:
            if solo and prefijo not in solo or v == 0 and como in ('<', '>', '<=', '>=') or (
                    como in BITS.values() and not bits):
                continue  # x >= 0 pregunta si hay alguno; x & 1, si es impar
            n = nombra(v, valores, bits)
            if n and r[f].setdefault(o, (t, n, l, s))[1] != n:
                sys.exit('%s:%d: %s es %s y %s' % (os.path.relpath(f, R), l, t, r[f][o][1], n))
            if n:
                break
    return r, [s for s in list(g) + salvo if s not in usados], ajenos


def copias():
    """[(sitio, {numero: veces}, {'PREFIJO:sitio'})] de los sitios sin grupo que tienen numeros con nombre en
    otro sitio del que se copian o con el que se comparan, directamente o con uno en medio"""
    g, junto, cuenta, r = grupos(), collections.defaultdict(set), collections.defaultdict(collections.Counter), []
    numeros, unidos = todos()
    for a, b in unidos:
        junto[a].add(b)
        junto[b].add(a)
    for _, _, _, _, v, como, s, fn, b in numeros:
        for k in {s, b, fn + ':' + b if b else ''} - {''} if v is not None and como not in ('&', '[]') else ():
            cuenta[k][v] += 1
    for s in sorted(set(cuenta) - set(g)):
        otros = {q for q in junto[s] if q in g} or {z for q in junto[s] for z in junto[q] if z in g}
        de = {'%s:%s' % (x[0], q) for q in otros for x in g[q] if any(v in x[1] for v in cuenta[s])}
        if de:
            r.append((s, cuenta[s], de))
    return r


def inventados():
    """[(archivo, linea, nombre)] de los PREFIJO_ALGO de los comentarios y los documentos que no existen"""
    g, r = grupos(), []
    prefijos = '|'.join(sorted({x[0] for k, v in g.items() if k != 'SALVO' for x in v}))
    codigo = glob.glob(R + '/src/*.c') + glob.glob(R + '/include/*.h')
    hay = set(nombres()) | {x for f in codigo for x in re.findall(r'(?m)^\s*#\s*define\s+(\w+)', lee(f))}
    otros = [x for x in glob.glob(R + '/docs/*.md')]
    otros += [R + x for x in ('/README.md', '/config/nombres.txt', '/config/constantes.txt')]
    for f in sorted(codigo + otros):
        t = lee(f)
        r += [(os.path.relpath(f, R), t[:m.start()].count('\n') + 1, m[0])
              for m in re.finditer(r'\b(?:%s)_[A-Z0-9_]+\b' % prefijos, t) if m[0] not in hay]
    return r


def main():
    orden, ar = sys.argv[1] if len(sys.argv) > 1 else '', sys.argv[2:]
    if orden == 'sitios':
        cuenta = collections.defaultdict(collections.Counter)
        for x in todos()[0]:
            for s in filter(None, (x[6], x[8])):
                cuenta[s][x[3] if x[4] is None else x[4]] += 1
        for s in sorted(cuenta) if ar else sorted(cuenta, key=lambda s: -sum(cuenta[s].values()))[:200]:
            if not ar or any(re.fullmatch(p, s) for p in ar):
                print('%s: %s' % (s, ' '.join('%s(%d)' % x for x in sorted(
                    cuenta[s].items(), key=lambda x: (isinstance(x[0], str), x[0])))))
    elif orden == 'vecinos':
        junto = collections.defaultdict(collections.Counter)
        for (a, b), n in todos()[1].items():
            junto[a][b] += n
            junto[b][a] += n
        for s in sorted(junto):
            if any(re.fullmatch(p, s) for p in ar):
                print('%s: %s' % (s, ' '.join('%s(%d)' % x for x in junto[s].most_common())))
    elif orden == 'copias':
        for s, n, de in copias():
            print('%s: %s <- %s' % (s, ' '.join('%d(%d)' % x for x in sorted(n.items())), ' '.join(sorted(de))))
    elif orden in ('aplica', 'prueba'):
        r = quedan(ar)[0]
        n = 0
        for f, c in sorted(r.items()):
            with open(f, 'rb') as h:
                b = antes = h.read()
            for o in sorted(c, reverse=True):
                t, nombre = c[o][0], c[o][1].encode()
                if t[0] == '-':  # un numero negativo con nombre propio: se quita tambien el menos
                    i = o - 1
                    while b[i:i + 1] in b' (':
                        i -= 1
                    if b[i:i + 1] != b'-':
                        sys.exit('%s:%d: no encuentro el menos' % (f, c[o][2]))
                    b, o, t = b[:i] + b[i + 1:], o - 1, t[1:]
                antes_de, detras = b[:o].rstrip()[-1:], b[o + len(t):].lstrip()[:1]
                if b' | ' in nombre and not (antes_de in b'(,={|' and detras in b'),;}|'):
                    nombre = b'(' + nombre + b')'
                b = b[:o] + nombre + b[o + len(t):]
                n += 1
            if orden == 'aplica':
                with open(f, 'wb') as h:
                    h.write(b)
            else:
                for i, (x, y) in enumerate(zip(antes.decode().split('\n'), b.decode().split('\n'))):
                    if x != y:
                        print('%s:%d: %s  ->  %s' % (os.path.relpath(f, R), i + 1, x.strip(), y.strip()))
        print('%d numeros cambiados por su nombre en %d archivos' % (n, len(r)))
    elif orden == 'revisa':
        r, sobran, ajenos = quedan()
        nadie = inventados()
        for x in nadie:
            print('%s:%d: %s no existe' % x)
        for f, c in sorted(r.items()):
            for o, (t, n, l, s) in sorted(c.items()):
                print('%s:%d: %s es %s (%s)' % (os.path.relpath(f, R), l, t, n, s))
        for x in sorted(ajenos):
            print('%s:%d: %s no es de los nombres de %s' % x)
        if sobran:
            print('config/constantes.txt: ningun numero va a %s' % ' '.join(sobran))
        malos = sum(map(len, r.values()))
        print('numeros con nombre que siguen sin el: %d; nombres de otro grupo: %d; sitios de mas: %d; nombres que '
              'no existen: %d' % (malos, len(ajenos), len(sobran), len(nadie)))
        sys.exit(1 if malos or ajenos or sobran or nadie else 0)
    else:
        sys.exit(__doc__)


if __name__ == '__main__':
    main()
