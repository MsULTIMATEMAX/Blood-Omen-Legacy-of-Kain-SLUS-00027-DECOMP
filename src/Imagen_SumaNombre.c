/* 0x80015888: suma los bytes de una cadena terminada en 0. */
int Imagen_SumaNombre(unsigned char *s)
{
    int sum = 0;

    while (*s != 0) {
        sum += *s++;
    }
    return sum;
}
