#include "../decomp.h"

/* checks flag 0x100000 in per-side state, then two sub-checks; returns 1 only if all pass */
GAME_FN(0x570a70, CDECLCALL, uint32_t, sub_570a70, (uint32_t side)) {
    uint32_t flags = GAME_VAR(uint32_t, 0xa56430 + (side & 1) * 0xd44);
    if (flags & 0x100000) {
        return 0;
    }
    if (CALL_CDECL(0x5699a0, side, 0x592) != 0) {
        return 0;
    }
    return CALL_CDECL(0x5699c0, 0x5f6) == 0;
}
