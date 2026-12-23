/* 0x8003244C: copia n bytes de s a d: de 4 en 4 si los dos estan alineados igual
 * a 4, de 2 en 2 si lo estan a 2, y si no byte a byte. Los sueltos de antes y de
 * despues van byte a byte. Nadie la llama. */
void Memoria_Copia(unsigned char *d, unsigned char *s, int n)
{
    long *dl;
    long *sl;
    short *dh;
    short *sh;
    unsigned char *q;
    unsigned char *r;
    int i;
    int k;
    int palabras;

    if (((long)d & 1) == ((long)s & 1)) {
        if (((long)d & 3) == ((long)s & 3)) {
            dl = (long *)d;
            sl = (long *)s;
            k = (long)d & 3;
            if (k != 0) {
                k = 4 - k;
                n -= k;
                q = (unsigned char *)dl;
                r = (unsigned char *)sl;
                while (k--) {
                    *q++ = *r++;
                }
                dl = (long *)q;
                sl = (long *)r;
            }
            palabras = n >> 2;
            for (i = 0; i < palabras; i++) {
                *dl++ = *sl++;
            }
            n &= 3;
            if (n != 0) {
                q = (unsigned char *)dl;
                r = (unsigned char *)sl;
                while (n--) {
                    *q++ = *r++;
                }
            }
        } else {
            dh = (short *)d;
            sh = (short *)s;
            k = (long)d & 1;
            if (k != 0) {
                k = 2 - k;
                n -= k;
                q = (unsigned char *)dh;
                r = (unsigned char *)sh;
                while (k--) {
                    *q++ = *r++;
                }
                dh = (short *)q;
                sh = (short *)r;
            }
            palabras = n >> 1;
            for (i = 0; i < palabras; i++) {
                *dh++ = *sh++;
            }
            n &= 1;
            if (n != 0) {
                q = (unsigned char *)dh;
                r = (unsigned char *)sh;
                while (n--) {
                    *q++ = *r++;
                }
            }
        }
    } else {
        q = d;
        r = s;
        for (i = 0; i < n; i++) {
            *q++ = *r++;
        }
    }
}
