int func_80015888(unsigned char *s)
{
    int sum = 0;

    while (*s != 0) {
        sum += *s++;
    }
    return sum;
}
