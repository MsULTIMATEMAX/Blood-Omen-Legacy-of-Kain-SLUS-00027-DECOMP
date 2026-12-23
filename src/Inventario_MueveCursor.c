/* 0x8001DB7C: mueve un cursor en una lista de la que se ven 3 lineas.
 * cursor: linea dentro de la ventana (0 a 2); primera: primera linea visible;
 * total: numero de lineas (o ultima posicion si son menos de 3); dir 1: arriba. */
void Inventario_MueveCursor(int *cursor, int *primera, int total, int dir)
{
    int antes;

    if (dir == 1) {
        if (--*cursor < 0) {
            *cursor = 0;
            if (total >= 3) {
                if (--*primera < 0) {
                    *primera = 0;
                }
            }
        }
    } else {
        ++*cursor;
        if (total >= 3) {
            if (*cursor == 3) {
                *cursor = 2;
                antes = *primera;
                *primera = antes + 1;
                if (total < antes + 3) {
                    *primera = antes;
                }
            }
        } else if (total < *cursor) {
            *cursor = total;
        }
    }
}
