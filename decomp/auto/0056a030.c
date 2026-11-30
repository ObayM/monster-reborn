#include "../decomp.h"

/* picks the first index 0..4 for side param that passes the availability check, skipping slots that are in use; falls back to the first available index, else -1 */
GAME_FN(0x56a030, CDECLCALL, uint32_t, sub_56a030_56a030, (uint32_t side)) {
    int32_t i;
    if (GAME_VAR(uint8_t, 0xa577ec) & 1) {
        for (i = 0; i < 5; i++) {
            if (CALL_CDECL(0x569f70, side, (uint32_t)i) != 0) {
                uint32_t v = GAME_VAR(uint32_t, 0xa57840) & 0xffff;
                if (side == (v & 1) && (uint32_t)i == ((v >> 8) & 7) &&
                    (GAME_VAR(uint32_t, 0xa57864) & 0xfff) != 0)
                    continue;
                if (side == ((v >> 1) & 1) && (uint32_t)i == ((v >> 11) & 7) &&
                    (GAME_VAR(uint32_t, 0xa578f4) & 0xfff) != 0)
                    continue;
                return (uint32_t)i;
            }
        }
    }
    for (i = 0; i < 5; i++) {
        if (CALL_CDECL(0x569f70, side, (uint32_t)i) != 0)
            return (uint32_t)i;
    }
    return 0xffffffff;
}
