/* 0x80068FF0: anade un byte a un CRC-16 (polinomio 0xA001, bits en orden inverso)
 * y devuelve el CRC nuevo. */
unsigned int Partida_AvanzaCrc(unsigned int crc, int byte)
{
    int i;

    for (i = 7; i >= 0; i--) {
        if ((crc ^ byte) & 1) {
            crc = (crc >> 1) ^ 0xA001;
        } else {
            crc = crc >> 1;
        }
        byte >>= 1;
    }
    return crc;
}
