/* 0x80032234: rellena n bytes desde p con el byte c: byte a byte hasta alinear
 * a 4, luego de 4 en 4 y el resto byte a byte (como Memoria_Borra). */
void Memoria_Rellena(void *p, unsigned char c, int n)
{
    unsigned char *q;
    unsigned long w;
    int k;
    int words;
    int i;

    k = (long)p & 3;
    w = c | (c << 8) | (c << 16) | (c << 24);
    if (k != 0) {
        k = 4 - k;
        n -= k;
        q = p;
        while (k--) {
            *q++ = c;
        }
        p = q;
    }
    words = n >> 2;
    for (i = 0; i < words; i++) {
        *(unsigned long *)p = w;
        p += 4;
    }
    n &= 3;
    if (n != 0) {
        q = p;
        while (n--) {
            *q++ = c;
        }
    }
}
