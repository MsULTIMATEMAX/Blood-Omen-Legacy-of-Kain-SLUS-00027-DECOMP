extern unsigned char D_800A8430[];

int func_8004C1C8(int n)
{
    return ((D_800A8430[n >> 3] >> (n & 7)) & 1) ^ 1;
}
