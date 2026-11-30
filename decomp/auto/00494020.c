#include "../decomp.h"

/* returns field 0x1c of the object from helper 0x494680, or 0 if none */
GAME_FN(0x494020, CDECLCALL, uint32_t, sub_494020, (void)) {
    uint32_t obj = CALL_CDECL(0x494680);
    if (obj == 0) {
        return 0;
    }
    return *(uint32_t *)(obj + 0x1c);
}
