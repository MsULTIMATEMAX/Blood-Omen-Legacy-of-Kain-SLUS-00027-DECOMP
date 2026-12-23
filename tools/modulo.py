#!/usr/bin/env python3
"""Los archivos de src/ con varias funciones: que prueba las ata y como juntar mas (docs/MODULOS.md).

  modulo.py revisa   ninguna funcion comparte archivo sin prueba, ningun par de archivos era uno
                     solo, las variables llevan su valor inicial, y la tabla de docs/MODULOS.md y
                     las cabeceras de los archivos estan al dia (lo llama tools/check_env.sh)
  modulo.py tabla    pone al dia la tabla (el tramo, las funciones y la prueba de cada archivo) y
                     las cabeceras. Lo que es cada archivo se escribe a mano en la tabla
  modulo.py junta PRIMERA FIN NOMBRE "que es"
                     junta en src/NOMBRE.c las funciones que van desde PRIMERA hasta FIN, que ya
                     no entra (sus nombres o sus direcciones). NOMBRE es Prefijo_Tema, con el
                     prefijo de la mayoria de las funciones. Ejemplo:
                     modulo.py junta Lzss_LeeByte Audio_Empieza Lzss "el descompresor LZSS"

Las pruebas se buscan en los .o, que compila aqui mismo. Cada una ata a dos funciones y a las que
hay entre ellas, porque el enlazador deja seguido lo de cada archivo:
- una funcion inline copiada dentro de otra (la otra la usa y no la llama);
- una variable que las dos leen con $gp;
- una constante que leen las dos;
- los datos de la segunda guardados antes que los de la primera;
- el hueco de 4 bytes delante de una tabla de saltos que no es lo primero de su archivo.
"""
import collections, glob, os, re, shutil, struct, subprocess, sys, tempfile, textwrap, unicodedata

import cmpfunc
from cuales import funciones as del_objeto
from nombres import BASE, DEFINICION, MAPA, MODULOS, archivos, dentro, escribe, lee

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FILA = re.compile(r'(?m)^\| `src/(\w+)\.c` \| \S+ \| \d+ \| (.*?) \| .* \|\n')
BSS = 0x800A8198  # hasta aqui, variables con valor inicial (config/main.yaml)
CABECERA = re.compile(r'\A/\* 0x[0-9A-F]{8}-0x[0-9A-F]{8}: .*?\*/\n', re.S)


# ---------------------------------------------------------------- pruebas
def compila(fuentes, carpeta, desde=R):
    """Deja en la carpeta el .o de cada fuente (su ruta desde `desde`), compilados en paralelo."""
    n = max(1, min(4, os.cpu_count() or 1))
    p = [subprocess.Popen(['bash', R + '/tools/cc.sh', '-d', carpeta] + fuentes[k::n], cwd=desde, stderr=subprocess.PIPE,
                          text=True) for k in range(min(n, len(fuentes)))]
    avisos = [x.communicate()[1] for x in p]
    if any(x.returncode for x in p):
        sys.exit('hay archivos que no compilan:\n' + ''.join(avisos))


class Objeto:
    """Lo que usa cada funcion de un .o: a quien llama, que variables lee con $gp y que datos del
    propio archivo, por su sitio (seccion, posicion)."""

    def __init__(self, ruta):
        d, secs = cmpfunc.read_elf(ruta)
        self.d, self.secs, tab = d, secs, next(s for s in secs if s['type'] == 2)
        fs = {f[0]: f[1:] for f in del_objeto(d, secs)}
        self.llama, self.gp, self.datos = ({f: set() for f in fs} for _ in range(3))
        self.saltos = set()  # sitios de las tablas de saltos
        for s in secs:
            for i in range(s['size'] // 8 if s['type'] == 9 else 0):
                off, info = struct.unpack_from('<II', d, s['off'] + i * 8)
                nombre, valor, _, que, _, sec = struct.unpack_from('<IIIBBH', d, tab['off'] + (info >> 8) * 16)
                nombre, tipo = cmpfunc.cstr(d, secs[tab['link']]['off'] + nombre), info & 255
                if tipo == 2:
                    self.saltos.add((s['info'], off))
                for f, (donde, ini, tam) in fs.items():
                    if donde != s['info'] or not ini <= off < ini + tam:
                        continue
                    if tipo == 4:
                        self.llama[f].add(nombre)
                    elif tipo == 7 and nombre:
                        self.gp[f].add(nombre)
                    if tipo in (6, 7) and 0 < sec < len(secs) and sec != donde and (tipo == 7 or not nombre):
                        self.datos[f].add((sec, valor + struct.unpack_from('<h', d, secs[donde]['off'] + off)[0]))

    def texto(self, c):
        """El de una constante, si es una cadena."""
        ini = self.secs[c[0]]['off'] + c[1]
        s = self.d[ini:self.d.index(b'\0', ini)]
        return s.decode('latin-1') if len(s) > 2 and re.fullmatch(rb'[ -~]+', s) else ''


def ataduras(nombre, fs, carpeta):
    """[(primera, ultima, prueba)] de un archivo; las funciones, por su numero de orden."""
    o, r, comun = Objeto('%s/src/%s.o' % (carpeta, nombre)), [], collections.defaultdict(list)
    empieza = {s: int(x, 16) + BASE for x, s in re.findall(r'(?m)^ *- \[0x([0-9A-F]+), (\.\w+), %s\]' % nombre, lee(MAPA))}

    def sitio(c):
        """Direccion de un dato en el juego."""
        return empieza[o.secs[c[0]]['name']] + c[1]
    t = subprocess.run(['cpp', '-P', '-undef', '-nostdinc', '-Iinclude', '-D__GNUC__=2', '-DPSX', '-D_LANGUAGE_C',
                        'src/%s.c' % nombre], cwd=R, capture_output=True, text=True, check=True).stdout
    cuerpo = {m[1]: (m[0], t[m.end():t.index('\n}', m.end())]) for m in re.finditer(DEFINICION, t)}
    for i, f in enumerate(fs):
        if re.search(r'\binline\b', cuerpo[f][0]):
            en = [j for j, g in enumerate(fs) if j > i and f not in o.llama[g] and re.search(r'\b%s\(' % f, cuerpo[g][1])]
            if en:
                r.append((i, en[-1], '`%s` copiada en `%s`' % (f, fs[en[-1]])))
        for v in sorted(o.gp[f]):
            comun['`%s` con `$gp`' % v].append(i)
        for c in sorted(o.datos[f] - o.saltos):
            comun['la misma cadena, `%s`,' % o.texto(c) if o.texto(c) else 'el mismo dato (0x%08X)' % sitio(c)].append(i)
    r += [(i[0], i[-1], '%s en `%s` y `%s`' % (v, fs[i[0]], fs[i[-1]])) for v, i in comun.items() if len(i) > 1]
    # datos en otro orden que el codigo
    quien = collections.defaultdict(list)
    for i, f in enumerate(fs):
        for c in o.datos[f]:
            quien[c].append(i)
    alto = None
    for c in sorted(quien):
        if alto and alto[0] == c[0] and max(quien[alto]) > min(quien[c]):
            r.append((min(quien[c]), max(quien[alto]), 'los datos de `%s` (0x%08X) van antes que los de `%s` (0x%08X)' % (
                fs[max(quien[alto])], sitio(alto), fs[min(quien[c])], sitio(c))))
        if not alto or alto[0] != c[0] or max(quien[c]) > max(quien[alto]):
            alto = c
    # una tabla de saltos con un hueco delante: sin las funciones anteriores estaria 4 bytes antes
    for c in sorted(o.saltos & set(quien)):
        i, antes = min(quien[c]), [x for x in quien if x[0] == c[0] and x[1] < c[1]]
        if antes and max(quien[max(antes)]) < i and cadena(r, i + 1)[1] < i:
            t = lee('%s/src/%s.c' % (R, nombre))
            ini = re.search(r'(?m)^/\* 0x[0-9A-F]{8}: (?:(?!\*/).)*\*/\n[^\n]*\b%s\(' % fs[i], t, re.S).start()
            escribe('%s/src/a.c' % carpeta, t[:ini])
            compila(['src/a.c'], carpeta, carpeta)
            s = next(s for s in cmpfunc.read_elf(carpeta + '/src/a.o')[1] if s['name'] == o.secs[c[0]]['name'])
            if (s['size'] + 3 & -4) + 4 == c[1]:
                j = min(quien[max(antes)])
                r.append((j, i, 'la tabla de saltos de `%s` (0x%08X) deja un hueco para ir alineada con los datos de `%s`' % (
                    fs[i], sitio(c), fs[j])))
    return r


def cadena(atan, n):
    """Las pruebas justas para atar de la primera funcion a la ultima, y hasta cual llegan."""
    r, fin = [], 0
    while fin < n - 1:
        a = max((a for a in atan if a[0] <= fin), key=lambda a: a[1], default=(0, 0, ''))
        if a[1] <= fin:
            break
        r.append(a[2])
        fin = a[1]
    return r, fin


def por_juntar():
    """Archivos distintos que segun config/main.yaml y las variables eran uno solo."""
    mal, orden = [], {n: i for i, (_, _, n) in enumerate(archivos())}
    t = re.findall(r'(?m)^ *- \[0x([0-9A-F]+), (\.?\w+), (\w+)\]', lee(MAPA))
    for que in ('.rodata', '.sdata'):
        antes = None
        for k, (x, s, n) in enumerate(t):
            if s != que or n not in orden:  # los de solo datos no tienen codigo con que comparar
                continue
            if antes and orden[antes] >= orden[n]:
                mal.append('%s y %s: sus datos (%s) van en otro orden que su codigo' % (n, antes, que))
            elif k and t[k - 1][1] == que[1:] and int(x, 16) - int(t[k - 1][0], 16) == 4 and que == '.rodata':
                mal.append('%s y %s: el hueco de 4 bytes en 0x%s es de una tabla de saltos alineada' % (antes, n, t[k - 1][0]))
            antes = n
    en = collections.defaultdict(list)
    for f, v, _ in definidas():
        en[v].append(f)
    mal += ['%s: los dos definen %s para leerla con $gp' % (' y '.join(f), v) for v, f in en.items() if len(f) > 1]
    return [m + '; eran un solo archivo (python3 tools/modulo.py junta)' for m in mal]


def definidas():
    """[(archivo, variable, si lleva valor inicial)] de las que define src/ (en include/ solo se declaran)."""
    r = []
    for f in sorted(glob.glob(R + '/src/*.c')):
        s = re.sub(r'/\*.*?\*/', ' ', lee(f), flags=re.S)
        for v, valor in re.findall(r'(?m)^(?!extern|static|typedef|#)[A-Za-z_][^;\n(){}=]*\b(\w+)(?:\[[^\]\n]*\])* *(=[^;]*)?;', s):
            r.append((os.path.basename(f)[:-2], v, bool(valor)))
    return r


def valores():
    """Las variables de la zona de datos llevan su valor inicial en C. Si falta, lo pone el ensamblador
    y la imagen sale igual, asi que tools/baseline.sh no lo nota."""
    mal = []
    for f, v, valor in definidas():
        if valor != (direccion(v) < BSS):
            mal.append('src/%s.c: %s %s' % (f, v, 'esta en la bss: no lleva valor inicial' if valor else
                                            'esta en la zona de datos: falta su valor inicial'))
    return mal


# ---------------------------------------------------------------- tabla y cabeceras
def sin_adornos(s):
    """Lo que es un archivo, para un comentario: sin acentos ni comillas, y los documentos por su ruta."""
    s = re.sub(r'\[(\w+\.md)\]\(\1\)', r'docs/\1', s).replace('`', '')
    return ''.join(c for c in unicodedata.normalize('NFD', s) if not unicodedata.combining(c))


def al_dia(nuevos=()):
    """({archivo: como tiene que ser}, fallos) de docs/MODULOS.md y de las cabeceras."""
    doc, tiene, mal, filas = lee(MODULOS), dentro(), [], ''
    que = dict(FILA.findall(doc), **dict(nuevos))
    varios = [(a, z, n) for a, z, n in archivos() if len(tiene.get(n, ())) > 1]
    r, tmp = {}, tempfile.mkdtemp()
    try:
        compila(['src/%s.c' % n for _, _, n in varios], tmp)
        for a, z, n in varios:
            fs = [f for _, f in tiene[n]]
            prueba, fin = cadena(ataduras(n, fs, tmp), len(fs))
            if fin < len(fs) - 1:
                mal.append('src/%s.c: ninguna prueba ata %s con las anteriores; va en otro archivo' % (n, fs[fin + 1]))
            if n not in que:
                mal.append('docs/MODULOS.md: falta decir que es src/%s.c' % n)
                continue
            filas += '| `src/%s.c` | 0x%08X-0x%08X | %d | %s | %s |\n' % (n, a, z, len(fs), que[n], '; '.join(prueba))
            s = textwrap.wrap('0x%08X-0x%08X: %s.@*/' % (a, z, sin_adornos(que[n])), 97, break_on_hyphens=False)
            s = '\n * '.join(s).replace('@*/', ' */')
            r['%s/src/%s.c' % (R, n)] = '/* ' + s + '\n' + CABECERA.sub('', lee('%s/src/%s.c' % (R, n)))
    finally:
        shutil.rmtree(tmp)
    m = re.search(r'(?m)^(\| Archivo \|.*\n\|[-:|]+\|\n)(?:\|.*\n)*', doc)
    r[MODULOS] = doc[:m.start()] + m[1] + filas + doc[m.end():]
    return r, mal


def tabla(nuevos=()):
    r, mal = al_dia(nuevos)
    for f, t in r.items():
        if t != lee(f):
            escribe(f, t)
            print('cambia ' + os.path.relpath(f, R))
    return mal


def revisa():
    r, mal = al_dia()
    mal += por_juntar() + valores()
    mal += ['%s no esta al dia: python3 tools/modulo.py tabla' % os.path.relpath(f, R) for f, t in r.items() if t != lee(f)]
    if not mal:
        print('modulos: %d archivos con varias funciones, todas atadas por alguna prueba; ninguno por juntar' % (len(r) - 1))
    return mal


# ---------------------------------------------------------------- juntar
def direccion(x):
    """La de una funcion o variable, por su nombre (config/) o ya escrita en hexadecimal."""
    for f in ('nombres.txt', 'symbol_addrs.txt'):
        m = re.search(r'(?m)^%s = 0x([0-9A-Fa-f]{8});' % re.escape(x), open('%s/config/%s' % (R, f), encoding='utf-8').read())
        if m:
            return int(m[1], 16)
    m = re.fullmatch(r'(?:0x|func_|D_)?([0-9A-Fa-f]{8})', x)
    return int(m[1], 16) if m else sys.exit(x + ': no es una funcion, una variable ni una direccion')


def sin_repetir(cabeceras):
    """Quita de cada cabecera las declaraciones de una linea que ya estan en otra, y las variables
    que en otra tienen su valor inicial."""
    variable = re.compile(r'[A-Za-z_][\w ]*?[ *]+(\w+)(?:\[[^\]]*\])*(?: = .*)?;')
    con_valor = {m[1] for t in cabeceras for l in t.split('\n') for m in [variable.match(l)] if m and ' = ' in m[0]}
    vistas, salida = set(), []
    for t in cabeceras:
        lineas = []
        for l in t.split('\n'):
            clave = re.sub(r'\s+', ' ', re.sub(r'/\*.*?\*/', '', l)).strip()
            v = variable.fullmatch(clave)
            if v and ' = ' not in clave and v[1] in con_valor:
                continue
            if v or re.match(r'extern .*;$|[A-Za-z_][\w ]*[ *]\w+ ?\(.*\);$', clave):
                if clave in vistas:
                    continue
                vistas.add(clave)
            lineas.append(l)
        t = re.sub(r'\n{3,}', '\n\n', '\n'.join(lineas)).strip()
        if t:
            salida.append(t)
    return salida


def junta_datos(lineas, nombre, absorbidos):
    """Los datos de los absorbidos pasan a nombre; seguidos, queda un solo segmento. Entre dos puede
    haber uno vacio, o de 4 bytes: el hueco que deja una tabla de saltos alineada."""
    dato = re.compile(r'^(\s*- \[0x[0-9A-F]+, )(\.\w+)(, )(\w+)(\].*)$')
    otro = re.compile(r'^\s*- \[0x([0-9A-F]+), (rodata|data), \1\]')
    pos = re.compile(r'^\s*- \[0x([0-9A-F]+),')

    def hueco(k):
        a, b = otro.match(salida[k]), pos.match((salida + [l])[k + 1])
        return a and b and int(b[1], 16) - int(a[1], 16) in (0, 4)
    salida = []
    for l in lineas:
        m = dato.match(l)
        if m and m.group(4) in absorbidos:
            l = m.group(1) + m.group(2) + m.group(3) + nombre + m.group(5)
            m = dato.match(l)
        if m and m.group(4) == nombre:
            k = len(salida) - 1
            while k >= 0 and hueco(k):
                k -= 1
            a = dato.match(salida[k]) if k >= 0 else None
            if a and a.group(4) == nombre and a.group(2) == m.group(2):
                nota = m.group(5).partition('# ')[2]
                if nota:
                    salida[k] += (', ' if '# ' in salida[k] else ' # ') + nota
                del salida[k + 1:]
                continue
        salida.append(l)
    return salida


def junta(primera, fin, nombre, desc):
    """Las funciones de asm/ en el tramo pasan a INCLUDE_ASM en su sitio. Los archivos de src/ se meten
    dentro, con lo que hay antes de su primera funcion arriba y sin repetir. En config/main.yaml sus
    segmentos pasan a ser uno solo, y los de sus datos, uno por cada tramo seguido."""
    ini, fin = direccion(primera), direccion(fin)
    limites = [int(x, 16) + BASE for x in re.findall(r'(?m)^\s*- \[0x([0-9A-F]+), (?:c|asm), ',
                                                     open(R + '/config/main.yaml').read())]
    if fin not in limites and max(a for a in limites if a < fin) >= ini:
        sys.exit('FIN (%08X) no es el principio de ningun archivo; el siguiente es %08X' % (
            fin, min(a for a in limites if a > fin)))
    asm = ''
    for p in sorted(glob.glob(R + '/asm/**/*.s', recursive=True)):
        asm += open(p).read()
    # splat escribe el nombre que tenga cada funcion; la direccion sale de su primera instruccion
    nombres = {int(a, 16): n for n, a in re.findall(r'^glabel (\w+)\n\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ', asm, re.M)}
    funcs = set(a for a in nombres if ini <= a < fin)
    cuerpos, cabecera, absorbidos, incluye = {}, [], [], set()
    if os.path.exists('%s/src/%s.c' % (R, nombre)) and not any(ini <= a < fin for a, _, b in archivos() if b == nombre):
        sys.exit('src/%s.c ya existe y no esta en el tramo' % nombre)
    for a, _, b in archivos():
        if not ini <= a < fin:
            continue
        s = open('%s/src/%s.c' % (R, b)).read()
        incluye.update(re.findall(r'#include "([^"]+)"', s))
        s = re.sub(r'#include[^\n]*\n', '', CABECERA.sub('', s)).strip() + '\n'
        # separa las declaraciones de arriba de las funciones (cada funcion
        # empieza en su comentario /* 0xXXXXXXXX)
        partes = [m.start() for m in re.finditer(r'(?m)^/\* 0x([0-9A-F]{8}): ', s) if ini <= int(m[1], 16) < fin] + [len(s)]
        if s[:partes[0]].strip():
            cabecera.append(s[:partes[0]].strip())
        for i, j in zip(partes, partes[1:]):
            a = int(s[i + 5:i + 13], 16)
            cuerpos[a] = s[i:j].strip() + '\n'
            funcs.add(a)
        if b != nombre:  # el propio archivo destino tambien se lee (si ya existe)
            absorbidos.append(b)
    faltan = funcs - set(cuerpos)
    if 'funciones.h' in incluye:  # ya incluye las otras dos
        incluye -= {'variables.h', 'psyq.h'}
    orden = ['include_asm.h'] * bool(faltan) + [h for h in ('psyq.h', 'variables.h', 'funciones.h') if h in incluye]
    out = '/* 0x%08X-0x%08X: . */\n' % (ini, fin)  # la completa tabla()
    out += ''.join('#include "%s"\n' % h for h in orden)
    for c in sin_repetir(cabecera):
        out += '\n' + c + '\n'
    for a in sorted(funcs):
        out += '\n' + (cuerpos[a] if a in cuerpos else
                       'INCLUDE_ASM("asm/nonmatchings/%s", %s);\n' % (nombre, nombres[a]))
    open(R + '/src/%s.c' % nombre, 'w').write(out)

    y = open(R + '/config/main.yaml').read().split('\n')
    pi, pf = ini - BASE, fin - BASE
    seg = re.compile(r'^(\s*)- \[0x([0-9A-F]+), (c|asm), ')
    nuevo, estado = [], 0  # 0: antes del tramo, 1: dentro, 2: despues
    for linea in y:
        m = seg.match(linea)
        pos = int(m.group(2), 16) if m else None
        if m and estado == 0 and pos >= pi:
            nuevo.append('%s- [0x%X, c, %s]' % (m.group(1), pi, nombre))
            estado = 1
        if m and estado == 1:
            if pos < pf:
                continue
            if pos != pf:
                nuevo.append('%s- [0x%X, asm, %X]' % (m.group(1), pf, pf))
            estado = 2
        nuevo.append(linea)
    if estado != 2:
        sys.exit('no se encontro el sitio del tramo en config/main.yaml')
    nuevo = junta_datos(nuevo, nombre, set(absorbidos))
    open(R + '/config/main.yaml', 'w').write('\n'.join(nuevo))
    for b in absorbidos:
        os.remove('%s/src/%s.c' % (R, b))
    print('src/%s.c: %d funciones (%d en C); sobran, y se han borrado: %s' % (
        nombre, len(funcs), len(cuerpos), ' '.join('src/%s.c' % b for b in absorbidos) or '-'))
    print('Falta: python3 tools/cabecera.py, python3 tools/nombres.py tabla y tools/baseline.sh')
    return tabla([(nombre, desc)])


if __name__ == '__main__':
    a = sys.argv[1:]
    if a == ['revisa']:
        fallos = revisa()
    elif a == ['tabla']:
        fallos = tabla()
    elif len(a) == 5 and a[0] == 'junta':
        fallos = junta(*a[1:])
    else:
        sys.exit(__doc__)
    if fallos:
        sys.exit('\n'.join(fallos))
