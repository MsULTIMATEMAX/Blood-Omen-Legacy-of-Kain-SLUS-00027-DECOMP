#!/usr/bin/env python3
"""Medidor de progreso de la descompilacion.

Uso: python3 tools/progreso.py [--md]
  Ejecutar despues de tools/baseline.sh (necesita asm/, build/src/*.o y
  build/main.elf). Sin opciones imprime un resumen; con --md reescribe
  docs/PROGRESO.md y las insignias del README (docs/insignias/*.svg): la del
  resultado, las del juego, las de las librerias y las de cada parte (PARTES).

Cuenta cada funcion del ejecutable una vez:
  - en C: definida en src/ (sin las incluidas con INCLUDE_ASM);
  - incluida como ensamblador: dentro de un archivo de src/ con INCLUDE_ASM;
  - sin tocar: sigue en un tramo de ensamblador de config/main.yaml.
Los bytes son los del original (instrucciones de cada funcion).
Juego: 0x80012F0C-0x80077258. Librerias de la PsyQ: 0x80077258-0x80089310
(docs/LIBRERIAS.md).
"""
import glob
import hashlib
import os
import re
import subprocess
import sys

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
JUEGO = (0x80012F0C, 0x80077258)
LIBRERIAS = (0x80077258, 0x80089310)
INSIGNIAS = os.path.join(R, 'docs/insignias')
# Las partes del juego (la tabla del README): archivo de su insignia -> prefijos de sus funciones
PARTES = {
    'bucle': 'Juego Pantalla Mando Azar Memoria main',
    'archivos': 'Pill Lzss Imagen',
    'dibujo': 'Sprite Paleta Poligono Escena Luz Camara',
    'kain': 'Kain',
    'personajes': 'Objeto',
    'hechizos': 'Hechizo Efecto Particula',
    'mundo': 'Mapa Casilla Regla Senal Zona Recogida Reloj Plano',
    'jefes': 'Batalla Jefe Nupraptor Malek DeJoule Bane Azimuth Elzevir William Moebius Mortanius Unspoken',
    'audio': 'Sonido Audio Voz Video',
    'menus': 'Marcador Inventario Opciones Partida Tarjeta Resultados Creditos',
    'depuracion': 'Depura',
}


def direcciones():
    """Nombre -> direccion de cada simbolo del ejecutable enlazado."""
    out = subprocess.run(['mipsel-linux-gnu-nm', os.path.join(R, 'build/main.elf')],
                         capture_output=True, text=True, check=True).stdout
    d = {}
    for linea in out.splitlines():
        p = linea.split()
        if len(p) == 3:
            d[p[2]] = int(p[0], 16)
    return d


def funciones_asm():
    """(nombre, bytes, incluida) de las funciones que siguen en ensamblador."""
    res = []
    for p in glob.glob(os.path.join(R, 'asm/**/*.s'), recursive=True):
        if '/data/' in p:
            continue
        incluida = '/nonmatchings/' in p
        t = open(p).read()
        for m in re.finditer(r'^glabel (\S+)\n(.*?)^endlabel \1', t, re.S | re.M):
            n = len(re.findall(r'^\s+/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/', m.group(2), re.M))
            res.append((m.group(1), n * 4, incluida))
    return res


def funciones_c():
    """(nombre, bytes, archivo) de las funciones escritas en C."""
    res = []
    for o in glob.glob(os.path.join(R, 'build/src/*.o')):
        t = subprocess.run(['mipsel-linux-gnu-objdump', '-t', o],
                           capture_output=True, text=True, check=True).stdout
        incluidas = set(re.findall(r' (\S+)\.NON_MATCHING$', t, re.M))
        for z, n in re.findall(r'^\S+ g +F \.text\s+([0-9a-f]+) (\S+)$', t, re.M):
            if n not in incluidas:
                res.append((n, int(z, 16), os.path.basename(o)[:-2]))
    return res


def contar():
    dirs = direcciones()
    zonas = {'juego': JUEGO, 'librerias': LIBRERIAS}
    tabla = {z: {'c': [0, 0], 'incluida': [0, 0], 'asm': [0, 0]} for z in zonas}
    de_prefijo = {x: k for k, v in PARTES.items() for x in v.split()}
    partes = {k: {'c': [0, 0], 'total': [0, 0]} for k in PARTES}

    def apunta_parte(nombre, archivo, b, en_c):
        """Suma la funcion a su parte: la de su prefijo o, si no tiene nombre, la de su archivo."""
        k = de_prefijo.get(nombre.split('_')[0]) or de_prefijo.get(archivo.split('_')[0])
        if k is None:
            sys.exit('tools/progreso.py: falta en PARTES el prefijo de ' + nombre)
        for que in ('c', 'total') if en_c else ('total',):
            partes[k][que][0] += 1
            partes[k][que][1] += b

    def zona(nombre):
        a = dirs.get(nombre)
        if a is None:
            m = re.search(r'([0-9A-F]{8})$', nombre)
            a = int(m.group(1), 16) if m else None
        for z, (ini, fin) in zonas.items():
            if a is not None and ini <= a < fin:
                return z
        return None

    vistas = set()
    for n, b, archivo in funciones_c():
        z = zona(n)
        if z and n not in vistas:
            vistas.add(n)
            tabla[z]['c'][0] += 1
            tabla[z]['c'][1] += b
            if z == 'juego':
                apunta_parte(n, archivo, b, True)
    for n, b, incl in funciones_asm():
        z = zona(n)
        if z and n not in vistas:
            vistas.add(n)
            k = 'incluida' if incl else 'asm'
            tabla[z][k][0] += 1
            tabla[z][k][1] += b
            if z == 'juego' and not n.startswith('func_'):
                apunta_parte(n, '', b, False)
    return tabla, partes


def insignia(nombre, valor, color):
    """Dibuja docs/insignias: nombre sobre gris y valor sobre color, en SVG y sin nada de fuera."""
    a, b = (round(len(x) * 6.6) + 14 for x in (nombre, valor))
    letra = ('<text x="%s" y="14" textLength="%d">%s</text>')
    return ('<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="20" role="img" aria-label="%s: %s">\n'
            '<title>%s: %s</title>\n'
            '<clipPath id="c"><rect width="%d" height="20" rx="4"/></clipPath>\n'
            '<g clip-path="url(#c)"><rect width="%d" height="20" fill="#4a4a4a"/>'
            '<rect x="%d" width="%d" height="20" fill="%s"/></g>\n'
            '<g fill="#fff" text-anchor="middle" font-family="Verdana,DejaVu Sans,sans-serif" font-size="11">\n'
            '%s\n%s\n</g>\n</svg>\n') % (
                a + b, nombre, valor, nombre, valor, a + b, a, a, b, color,
                letra % (a / 2, a - 14, nombre), letra % (a + b / 2, b - 14, valor))


def escribe_insignias(tabla, partes):
    """Las insignias del README. La del resultado compara de verdad los dos ejecutables."""
    os.makedirs(INSIGNIAS, exist_ok=True)

    def guarda(archivo, *que):
        with open(os.path.join(INSIGNIAS, archivo + '.svg'), 'w', encoding='utf-8') as f:
            f.write(insignia(*que))

    def color(x):
        for desde, c in ((1, '#2e8b1f'), (.75, '#6b8e00'), (.5, '#a67c00'), (.25, '#c2570c')):
            if x >= desde:
                return c
        return '#c0392b'

    def par(archivo, hecho, total, fijo=None):
        for k, (que, nombre) in enumerate((('funciones', 'funciones'), ('codigo', 'código'))):
            x = hecho[k] / total[k] if total[k] else 0
            v = '%d/%d' % (hecho[0], total[0]) if k == 0 else '%.2f %%' % (int(x * 10000) / 100)
            guarda('%s_%s' % (archivo, que), nombre, v, fijo or color(x))

    def sha1(ruta):
        with open(os.path.join(R, ruta), 'rb') as f:
            return hashlib.sha1(f.read()).digest()

    igual = sha1('build/main.exe') == sha1('disks/SLUS_000.27')
    guarda('resultado', 'ejecutable', 'IDENTICO' if igual else 'DIFERENTE', color(igual))
    for z in tabla:
        total = [sum(v[i] for v in tabla[z].values()) for i in (0, 1)]
        # las librerias son de Sony y se quedan en ensamblador: en gris, no como algo pendiente
        gris = '#6e6e6e' if z == 'librerias' and not tabla[z]['c'][0] else None
        par(z, tabla[z]['c'], total, gris)
    for k, v in partes.items():
        par('parte_' + k, v['c'], v['total'])


def barra(frac, ancho=30):
    llenos = int(round(frac * ancho))
    return '[' + '#' * llenos + '.' * (ancho - llenos) + ']'


def resumen(tabla):
    lineas = []
    for z in ('juego', 'librerias'):
        t = tabla[z]
        nf = sum(v[0] for v in t.values())
        nb = sum(v[1] for v in t.values())
        cf, cb = t['c']
        lineas.append('%-10s %s %5.1f%% de los bytes en C (%d de %d bytes)' % (
            z.capitalize() + ':', barra(cb / nb if nb else 0), 100.0 * cb / nb if nb else 0, cb, nb))
        lineas.append('%-10s %d de %d funciones en C (%.1f%%); %d incluidas como ensamblador; %d sin tocar' % (
            '', cf, nf, 100.0 * cf / nf if nf else 0, t['incluida'][0], t['asm'][0]))
    return '\n'.join(lineas)


def markdown(tabla):
    s = ['# Progreso de la descompilación', '',
         'Generado con `python3 tools/progreso.py --md` (después de `bash tools/baseline.sh`).',
         'Una función cuenta como hecha solo si está en C y el ejecutable sigue saliendo idéntico.', '']
    for z, titulo in (('juego', 'Juego (0x80012F0C-0x80077258)'),
                      ('librerias', 'Librerías de la PsyQ 3.5 (0x80077258-0x80089310)')):
        t = tabla[z]
        nf = sum(v[0] for v in t.values())
        nb = sum(v[1] for v in t.values())
        s += ['## ' + titulo, '',
              '`%s` **%.1f %%** de los bytes en C' % (barra(t['c'][1] / nb if nb else 0), 100.0 * t['c'][1] / nb if nb else 0), '',
              '| Estado | Funciones | Bytes |', '|---|---:|---:|']
        for k, nombre in (('c', 'En C'), ('incluida', 'Incluidas como ensamblador (INCLUDE_ASM)'),
                          ('asm', 'Sin tocar (tramos de ensamblador)')):
            s.append('| %s | %d (%.1f %%) | %d (%.1f %%) |' % (
                nombre, t[k][0], 100.0 * t[k][0] / nf if nf else 0, t[k][1], 100.0 * t[k][1] / nb if nb else 0))
        s.append('| **Total** | %d | %d |' % (nf, nb))
        s.append('')
    if tabla['librerias']['c'][0] == 0:
        s += ['Las librerías se dejan para el final: su código es de Sony y ya existe en C '
              'en otros proyectos (`docs/LIBRERIAS.md`).', '']
    return '\n'.join(s)


def main():
    if not os.path.exists(os.path.join(R, 'build/main.elf')):
        sys.exit('falta build/main.elf: ejecuta antes bash tools/baseline.sh')
    tabla, partes = contar()
    print(resumen(tabla))
    if '--md' in sys.argv:
        open(os.path.join(R, 'docs/PROGRESO.md'), 'w').write(markdown(tabla))
        escribe_insignias(tabla, partes)
        print('docs/PROGRESO.md y docs/insignias actualizados')


if __name__ == '__main__':
    main()
