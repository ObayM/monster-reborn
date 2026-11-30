#include "../decomp.h"

/* checks whether a slot is usable: nonzero low 12 bits of the entry, and (when flagged and index < 5) a check via 0x56f6d0 */
GAME_FN(0x56c510, CDECLCALL, uint32_t, sub_56c510_56c510, (uint32_t side, int32_t idx)) {
    uint32_t off = (side & 1) * 0xd44 + (uint32_t)idx * 0x90;
    if ((GAME_VAR(uint32_t, 0xa55d74 + off) & 0xfff) == 0) {
        return 0;
    }
    if ((GAME_VAR(uint8_t, 0xa55d7a + off) & 2) && idx < 5) {
        if (CALL_CDECL(0x5699c0, 0x2e4) != 0) {
            int16_t r = (int16_t)CALL_CDECL(0x56f6d0, side, (uint32_t)idx);
            return r != 1;
        }
    }
    return 1;
}
