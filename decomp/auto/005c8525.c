#include "../decomp.h"

/* the C runtime's __init_monetary: how the current locale writes money; returns 1 when there's no memory */
GAME_FN(0x5c8525, CDECLCALL, uint32_t, InitMonetary_5c8525, (void)) {
#define OLD GAME_VAR(uint32_t, 0xa539f8)
    uint32_t info = 0;
    if (GAME_VAR(uint32_t, 0xa539e8) != 0) {
        info = CALL(calloc_5c50f2, 1, 0xac);
        if (info == 0) return 1;
        if (CALL(sub_5c85b6, info) != 0) {
            CALL(Struct_FreeFields_5c8904, info);
            CALL(CrtFree_5c50aa, info);
            return 1;
        }
    }
    GAME_VAR(uint32_t, 0x5f2010) = info ? info : 0x5f2018;
    CALL(Struct_FreeFields_5c8904, OLD);
    CALL(CrtFree_5c50aa, OLD);
    OLD = info;
    return 0;
}
