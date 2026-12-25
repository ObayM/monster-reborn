#include "../decomp.h"

/* lazily initialises two global objects (at 0xa52ec0 and 0xa52eb0) if their init flags are zero */
GAME_FN(0x558bc0, CDECLCALL, uint32_t, sub_558bc0, (void)) {
    if (GAME_VAR(uint32_t, 0xa52ec4) == 0) {
        CALL(sub_55bfa0, 0xa52ec0);
    }
    uint32_t v = GAME_VAR(uint32_t, 0xa52eb4);
    if (v == 0) {
        return CALL(sub_55c020, 0xa52eb0);
    }
    return v;
}
