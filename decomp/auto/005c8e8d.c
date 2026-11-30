#include "../decomp.h"

/* frees the owned string/data pointers of a locale-info style struct unless it is the static default */
GAME_FN(0x5c8e8d, CDECLCALL, void, Struct_FreeFields_5c8e8d, (uint32_t *p)) {
    if (p != NULL && p[3] != 0xa53c74) {
        CALL_CDECL(0x5c50aa, p[3]);
        CALL_CDECL(0x5c50aa, p[4]);
        CALL_CDECL(0x5c50aa, p[5]);
        CALL_CDECL(0x5c50aa, p[6]);
        CALL_CDECL(0x5c50aa, p[7]);
        CALL_CDECL(0x5c50aa, p[8]);
        CALL_CDECL(0x5c50aa, p[9]);
    }
}
