#include "../decomp.h"

/* checks whether a card slot's id matches param_3 and the slot is in a usable state */
GAME_FN(0x569790, CDECLCALL, uint32_t, sub_569790, (uint32_t side, uint32_t slot, uint32_t id)) {
    uint32_t base = 0xa55d74 + (side & 1) * 0xd44 + slot * 0x90;
    uint32_t r = CALL_CDECL(0x4022e0, (uint32_t)(GAME_VAR(uint16_t, base) & 0xfff));
    if ((r & 0xffff) == id
        && (GAME_VAR(uint8_t, base + 6) & 2) != 0
        && (GAME_VAR(uint8_t, base + 0x8c) & 0x22) == 0) {
        uint32_t v = GAME_VAR(uint32_t, base);
        uint32_t res = CALL_CDECL(0x56b440, v & 0xfff, ((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2);
        if (res == 0) {
            return 1;
        }
    }
    return 0;
}
