#include "../decomp.h"

/* For each slot 5..9 of side (param&1), if the card id is 0x519 and the status bits allow it, call FUN_005b9170 */
GAME_FN(0x59d560, CDECLCALL, void, sub_59d560_59d560, (uint32_t side)) {
    uint32_t p = 0xa560d0 + (side & 1) * 0x351 * 4;
    int32_t i;
    for (i = 5; i < 10; i++) {
        uint32_t id = CALL_CDECL(0x4022e0, FIELD(uint32_t, p, -0x8c) & 0xfff);
        if ((uint16_t)id == 0x519) {
            uint32_t v = FIELD(uint32_t, p, 0);
            uint32_t b = FIELD(uint8_t, p, -0x86);
            if ((((b >> 1) & ~(v >> 5) & ~(v >> 1)) & 1) != 0) {
                uint32_t arg = (side != 0 ? 0x8000u : 0u) | 0x88u;
                CALL_CDECL(0x5b9170, arg, (uint32_t)i, 1, 1);
            }
        }
        p += 0x90;
    }
}
