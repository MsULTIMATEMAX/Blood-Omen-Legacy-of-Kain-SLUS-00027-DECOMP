/* 0x800321CC: copia n bytes de s a d: primero de 4 en 4 (los dos alineados) y
 * luego los que sobran. Nadie la llama. */
void Memoria_CopiaPalabras(unsigned char *d, unsigned char *s, int n)
{
    int i;
    int palabras;

    palabras = n >> 2;
    for (i = 0; i < palabras; i++) {
        *(long *)d = *(long *)s;
        s += 4;
        d += 4;
    }
    n &= 3;
    if (n != 0) {
        while (n--) {
            *d++ = *s++;
        }
    }
}
