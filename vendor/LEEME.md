Copias de herramientas públicas, sin cambios en su código (se omitieron sus carpetas de pruebas), cada una con su licencia:
- `compilers.tar.xz`: cc1 de github.com/decompals/old-gcc, versión 0.17 (GCC, GPL; el código fuente está en ese repositorio).
- `tools.tar.xz`: mkst/maspsx, matt-kempster/m2c, simonlindholm/asm-differ y simonlindholm/decomp-permuter.

maspsx se usa a través de `tools/maspsx_corregido.py`, que la carga y le cambia dos reglas: en esos dos casos ponía un `nop` que el ASPSX 2.34 real no pone. La copia de aquí sigue sin cambios. La explicación y las pruebas están dentro de ese archivo, y `tools/check_env.sh` comprueba que las dos correcciones funcionan.
