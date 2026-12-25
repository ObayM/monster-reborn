#include "../decomp.h"

/* frees the owned string/data pointers of a locale-info style struct unless it is the static default */
GAME_FN(0x5c8e8d, CDECLCALL, void, Locale_FreeMonetaryStrings, (uint32_t *p)) {
    if (p != NULL && p[3] != ADDR(Locale_DefaultMonetaryStr)) {
        CALL(Crt_Free, p[3]);
        CALL(Crt_Free, p[4]);
        CALL(Crt_Free, p[5]);
        CALL(Crt_Free, p[6]);
        CALL(Crt_Free, p[7]);
        CALL(Crt_Free, p[8]);
        CALL(Crt_Free, p[9]);
    }
}
