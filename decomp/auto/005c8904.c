#include "../decomp.h"

/* frees every pointer field of a struct (43 slots), if the struct pointer is non-null */
GAME_FN(0x5c8904, CDECLCALL, void, Struct_FreeFields_5c8904, (uint32_t *p)) {
    if (p == NULL) return;
    CALL(CrtFree_5c50aa, p[1]);
    CALL(CrtFree_5c50aa, p[2]);
    CALL(CrtFree_5c50aa, p[3]);
    CALL(CrtFree_5c50aa, p[4]);
    CALL(CrtFree_5c50aa, p[5]);
    CALL(CrtFree_5c50aa, p[6]);
    CALL(CrtFree_5c50aa, p[0]);
    CALL(CrtFree_5c50aa, p[8]);
    CALL(CrtFree_5c50aa, p[9]);
    CALL(CrtFree_5c50aa, p[10]);
    CALL(CrtFree_5c50aa, p[11]);
    CALL(CrtFree_5c50aa, p[12]);
    CALL(CrtFree_5c50aa, p[13]);
    CALL(CrtFree_5c50aa, p[7]);
    CALL(CrtFree_5c50aa, p[14]);
    CALL(CrtFree_5c50aa, p[15]);
    CALL(CrtFree_5c50aa, p[16]);
    CALL(CrtFree_5c50aa, p[17]);
    CALL(CrtFree_5c50aa, p[18]);
    CALL(CrtFree_5c50aa, p[19]);
    CALL(CrtFree_5c50aa, p[20]);
    CALL(CrtFree_5c50aa, p[21]);
    CALL(CrtFree_5c50aa, p[22]);
    CALL(CrtFree_5c50aa, p[23]);
    CALL(CrtFree_5c50aa, p[24]);
    CALL(CrtFree_5c50aa, p[25]);
    CALL(CrtFree_5c50aa, p[26]);
    CALL(CrtFree_5c50aa, p[27]);
    CALL(CrtFree_5c50aa, p[28]);
    CALL(CrtFree_5c50aa, p[29]);
    CALL(CrtFree_5c50aa, p[30]);
    CALL(CrtFree_5c50aa, p[31]);
    CALL(CrtFree_5c50aa, p[32]);
    CALL(CrtFree_5c50aa, p[33]);
    CALL(CrtFree_5c50aa, p[34]);
    CALL(CrtFree_5c50aa, p[35]);
    CALL(CrtFree_5c50aa, p[36]);
    CALL(CrtFree_5c50aa, p[37]);
    CALL(CrtFree_5c50aa, p[38]);
    CALL(CrtFree_5c50aa, p[39]);
    CALL(CrtFree_5c50aa, p[40]);
    CALL(CrtFree_5c50aa, p[41]);
    CALL(CrtFree_5c50aa, p[42]);
}
