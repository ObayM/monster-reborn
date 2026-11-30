#include "../decomp.h"

/* frees every pointer field of a struct (43 slots), if the struct pointer is non-null */
GAME_FN(0x5c8904, CDECLCALL, void, Struct_FreeFields_5c8904, (uint32_t *p)) {
    if (p == NULL) return;
    CALL_CDECL(0x5c50aa, p[1]);
    CALL_CDECL(0x5c50aa, p[2]);
    CALL_CDECL(0x5c50aa, p[3]);
    CALL_CDECL(0x5c50aa, p[4]);
    CALL_CDECL(0x5c50aa, p[5]);
    CALL_CDECL(0x5c50aa, p[6]);
    CALL_CDECL(0x5c50aa, p[0]);
    CALL_CDECL(0x5c50aa, p[8]);
    CALL_CDECL(0x5c50aa, p[9]);
    CALL_CDECL(0x5c50aa, p[10]);
    CALL_CDECL(0x5c50aa, p[11]);
    CALL_CDECL(0x5c50aa, p[12]);
    CALL_CDECL(0x5c50aa, p[13]);
    CALL_CDECL(0x5c50aa, p[7]);
    CALL_CDECL(0x5c50aa, p[14]);
    CALL_CDECL(0x5c50aa, p[15]);
    CALL_CDECL(0x5c50aa, p[16]);
    CALL_CDECL(0x5c50aa, p[17]);
    CALL_CDECL(0x5c50aa, p[18]);
    CALL_CDECL(0x5c50aa, p[19]);
    CALL_CDECL(0x5c50aa, p[20]);
    CALL_CDECL(0x5c50aa, p[21]);
    CALL_CDECL(0x5c50aa, p[22]);
    CALL_CDECL(0x5c50aa, p[23]);
    CALL_CDECL(0x5c50aa, p[24]);
    CALL_CDECL(0x5c50aa, p[25]);
    CALL_CDECL(0x5c50aa, p[26]);
    CALL_CDECL(0x5c50aa, p[27]);
    CALL_CDECL(0x5c50aa, p[28]);
    CALL_CDECL(0x5c50aa, p[29]);
    CALL_CDECL(0x5c50aa, p[30]);
    CALL_CDECL(0x5c50aa, p[31]);
    CALL_CDECL(0x5c50aa, p[32]);
    CALL_CDECL(0x5c50aa, p[33]);
    CALL_CDECL(0x5c50aa, p[34]);
    CALL_CDECL(0x5c50aa, p[35]);
    CALL_CDECL(0x5c50aa, p[36]);
    CALL_CDECL(0x5c50aa, p[37]);
    CALL_CDECL(0x5c50aa, p[38]);
    CALL_CDECL(0x5c50aa, p[39]);
    CALL_CDECL(0x5c50aa, p[40]);
    CALL_CDECL(0x5c50aa, p[41]);
    CALL_CDECL(0x5c50aa, p[42]);
}
