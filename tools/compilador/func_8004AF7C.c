/* Las dos variables tienen que estar definidas en este archivo: ASPSX solo usa $gp
   (%gp_rel) con variables del propio archivo, y el original las lee con $gp. */
unsigned char *D_800A8040 = 0;
int D_800A81A8;

unsigned char func_8004AF7C(void)
{
    D_800A81A8 = (D_800A81A8 + 1) & 0x3FF;
    return D_800A8040[D_800A81A8];
}
