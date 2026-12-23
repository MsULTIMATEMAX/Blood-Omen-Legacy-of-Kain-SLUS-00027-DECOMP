#!/usr/bin/env python3
"""Prueba a la vez muchas formas de escribir un trozo de una funcion.

    python3 tools/formas.py src/ARCHIVO.c Funcion [-b] [-p] [-m] [-n MAX] [-v CUANTAS] <<'X'
    trozo tal y como esta ahora en el archivo
    ====
    primer bloque, forma 1
    --
    primer bloque, forma 2

    segundo bloque (los bloques van separados por una linea en blanco)
    X

Prueba todas las combinaciones de formas y dice cuantas coinciden con el juego y las
que mas se parecen. No cambia el archivo.
-b: los bloques en cualquier orden. -p: las lineas de cada bloque en cualquier orden.
-m: cualquier bloque puede faltar. -n: como mucho MAX combinaciones, al azar si hay mas
(4000). -v: cuantas ensena (3).

Es rapido (unas 1500 formas por segundo y nucleo) porque compila solo esa funcion,
repetida con otros nombres en unos pocos archivos. Se prueban solo formas que alguien
habria escrito: una que coincide con trucos no vale (docs/COINCIDIR.md)."""
import glob, itertools, math, os, random, re, shutil, subprocess, sys, tempfile
RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(RAIZ, 'tools'))
import cmpfunc as C, cuales as Q


def opcion(ar, nombre, valor):
    if nombre in ar:
        k = ar.index(nombre)
        valor = int(ar[k + 1])
        del ar[k:k + 2]
    return valor


def combina(texto, op, tope):
    """Las combinaciones de los bloques de texto (como mucho tope)."""
    bloques = []
    for b in re.split(r'\n[ \t]*\n', texto.strip('\n')):
        formas = [x.strip('\n').split('\n') for x in re.split(r'(?m)^[ \t]*--[ \t]*\n', b + '\n')]
        if '-p' in op:
            formas = [list(p) for x in formas for p in
                      (itertools.permutations(x) if len(x) <= 7 else [random.sample(x, len(x)) for _ in range(3000)])]
        if '-m' in op:
            formas.append([])
        bloques.append(['\n'.join(x) for x in formas])
    n = math.prod(len(b) for b in bloques) * (math.factorial(len(bloques)) if '-b' in op else 1)
    r = []
    if n <= tope:
        for c in itertools.product(*bloques):
            for o in itertools.permutations(c) if '-b' in op else [c]:
                r.append('\n'.join(x for x in o if x))
    else:
        for _ in range(tope):
            c = [random.choice(b) for b in bloques]
            if '-b' in op:
                random.shuffle(c)
            r.append('\n'.join(x for x in c if x))
    return list(dict.fromkeys(r)), n


def main():
    ar = sys.argv[1:]
    tope, muestra = opcion(ar, '-n', 4000), opcion(ar, '-v', 3)
    op = {x for x in ar if x[0] == '-'}
    ar = [x for x in ar if x[0] != '-']
    if len(ar) != 2:
        sys.exit(__doc__)
    archivo, fn = ar
    s = open(archivo, encoding='utf-8').read()
    viejo, resto = re.split(r'(?m)^====\n', sys.stdin.read(), maxsplit=1)
    viejo = viejo.strip('\n')
    if s.count(viejo) != 1:
        sys.exit('el trozo de antes de ==== sale %d veces en %s (debe salir 1)' % (s.count(viejo), archivo))
    random.seed(7)
    formas, n = combina(resto, op, tope)
    print(len(formas), 'formas de', n)
    m = re.search(r'(?ms)^(?![ /*#}])[^\n;]*\b%s\([^;{]*?\)\n\{\n.*?^\}\n' % re.escape(fn), s)
    if not m or viejo not in m[0]:
        sys.exit('el trozo no esta dentro de ' + fn)
    d = tempfile.mkdtemp(prefix='formas')
    try:
        os.mkdir(d + '/c')
        os.symlink(RAIZ + '/include', d + '/include')
        g = max(1, min(40, len(formas) // 8 + 1))
        for i in range(0, len(formas), g):
            t = ''.join(re.sub(r'\b%s\(' % re.escape(fn), '%s_v%d(' % (fn, i + k), m[0].replace(viejo, x), count=1)
                        for k, x in enumerate(formas[i:i + g]))
            open('%s/c/%05d.c' % (d, i // g), 'w', encoding='utf-8').write(s[:m.start()] + t)
        subprocess.run('ls c/*.c | xargs -P %d -n 6 bash %s/tools/cc.sh -d o > log 2>&1' % (os.cpu_count() or 1, RAIZ),
                       shell=True, cwd=d)
        os.chdir(RAIZ)
        exe, dirs, notas = open('disks/SLUS_000.27', 'rb').read(), Q.direcciones(), []
        for o in sorted(glob.glob(d + '/o/c/*.o')):
            datos, secs = C.read_elf(o)
            for nombre, sec, ini, tam in Q.funciones(datos, secs):
                k = re.match(re.escape(fn) + r'_v(\d+)$', nombre)
                if not k:
                    continue
                mia = datos[secs[sec]['off'] + ini:secs[sec]['off'] + ini + tam]
                orig = exe[dirs[fn] - C.TEXT_VRAM + C.TEXT_FILE_OFFSET:][:tam]
                masc, enl, dif = C.reloc_masks(datos, secs, sec, ini, tam), Q.enlaza(datos, secs, sec, ini, tam, mia, dirs), 0
                for i in range(0, tam, 4):
                    u, v = (int.from_bytes(t[i:i + 4], 'little') for t in (mia, orig))
                    dif += bool((u ^ v) & ~masc.get(i, 0) or (i in enl and v & enl[i][0] != enl[i][1]))
                notas.append((dif, tam, int(k[1])))
        if not notas:
            sys.exit('no compila ninguna:\n' + '\n'.join(x for x in open(d + '/log').read().split('\n')
                                                       if 'memcpy' not in x and 'warning' not in x)[:1500])
        notas.sort()
        print('iguales:', sum(x[0] == 0 for x in notas), 'de', len(notas))
        for dif, tam, k in notas[:muestra]:
            print('--- %s' % ('IGUAL' if dif == 0 else '%d instrucciones distintas, %d bytes' % (dif, tam)))
            print(formas[k])
    finally:
        shutil.rmtree(d, ignore_errors=True)


if __name__ == '__main__':
    main()
