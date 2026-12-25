#include "../decomp.h"

/* frees every pointer field of a struct (43 slots), if the struct pointer is non-null */
GAME_FN(0x5c8904, CDECLCALL, void, Locale_FreeTimeStrings, (uint32_t *p)) {
    if (p == NULL) return;
    CALL(Crt_Free, p[1]);
    CALL(Crt_Free, p[2]);
    CALL(Crt_Free, p[3]);
    CALL(Crt_Free, p[4]);
    CALL(Crt_Free, p[5]);
    CALL(Crt_Free, p[6]);
    CALL(Crt_Free, p[0]);
    CALL(Crt_Free, p[8]);
    CALL(Crt_Free, p[9]);
    CALL(Crt_Free, p[10]);
    CALL(Crt_Free, p[11]);
    CALL(Crt_Free, p[12]);
    CALL(Crt_Free, p[13]);
    CALL(Crt_Free, p[7]);
    CALL(Crt_Free, p[14]);
    CALL(Crt_Free, p[15]);
    CALL(Crt_Free, p[16]);
    CALL(Crt_Free, p[17]);
    CALL(Crt_Free, p[18]);
    CALL(Crt_Free, p[19]);
    CALL(Crt_Free, p[20]);
    CALL(Crt_Free, p[21]);
    CALL(Crt_Free, p[22]);
    CALL(Crt_Free, p[23]);
    CALL(Crt_Free, p[24]);
    CALL(Crt_Free, p[25]);
    CALL(Crt_Free, p[26]);
    CALL(Crt_Free, p[27]);
    CALL(Crt_Free, p[28]);
    CALL(Crt_Free, p[29]);
    CALL(Crt_Free, p[30]);
    CALL(Crt_Free, p[31]);
    CALL(Crt_Free, p[32]);
    CALL(Crt_Free, p[33]);
    CALL(Crt_Free, p[34]);
    CALL(Crt_Free, p[35]);
    CALL(Crt_Free, p[36]);
    CALL(Crt_Free, p[37]);
    CALL(Crt_Free, p[38]);
    CALL(Crt_Free, p[39]);
    CALL(Crt_Free, p[40]);
    CALL(Crt_Free, p[41]);
    CALL(Crt_Free, p[42]);
}
