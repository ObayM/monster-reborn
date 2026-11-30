#include "../decomp.h"

/* records a block offset (in 16-byte units) relative to a base address into a table under a lock; out-of-range pointers go to the fallback handler instead */
GAME_FN(0x54a2d0, CDECLCALL, void, sub_54a2d0, (int32_t p)) {
    int32_t d = p - GAME_VAR(int32_t, 0xa52e5c);
    uint32_t lock = GAME_VAR(uint32_t, 0xa52e64);
    if (lock != 0) {
        CALL_THIS(0x496670, lock);
        lock = GAME_VAR(uint32_t, 0xa52e64);
    }
    if (d < 0 || d >= 0x10000) {
        if (lock != 0) {
            CALL_THIS(0x496680, lock);
        }
        CALL_CDECL(0x5c50aa, p);
    } else {
        int32_t idx = GAME_VAR(int32_t, 0xa4ee58);
        int32_t v = (d + ((d >> 31) & 0xf)) >> 4;
        FIELD(int32_t, 0xa4ee5c, idx * 4) = v;
        idx++;
        GAME_VAR(int32_t, 0xa4ee58) = idx;
        if (lock != 0) {
            CALL_THIS(0x496680, lock);
        }
    }
}
