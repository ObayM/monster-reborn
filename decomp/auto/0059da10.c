#include "../decomp.h"

/* checks the 5 cards/entries of the current player's table and posts an event for each matching card that fails validation */
GAME_FN(0x59da10, CDECLCALL, void, sub_59da10_59da10, (uint32_t param_1)) {
    uint32_t i;
    uint8_t *p = (uint8_t *)(0xa55d74 + (param_1 & 1) * 0xd44);
    for (i = 0; i < 5; i++, p += 0x90) {
        uint32_t word = FIELD(uint32_t, p, 0);
        uint32_t idx = word & 0xfff;
        if ((uint16_t)CALL_CDECL(0x4022e0, idx) == 0x59a
            && (FIELD(uint8_t, p, 6) & 2) != 0) {
            uint32_t cnt = ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2;
            if (CALL_CDECL(0x56b440, idx, cnt) == 0) {
                uint32_t ev = (param_1 != 0) ? 0x8088 : 0x88;
                CALL_CDECL(0x5b9170, ev, i, 1, 1);
            }
        }
    }
}
