#include "../decomp.h"

/* whether this very card lies there face up and nothing stops its effect */
GAME_FN(0x569790, CDECLCALL, uint32_t, Place_HasActive, (uint32_t side, uint32_t slot, uint32_t id)) {
    uint32_t base = ADDR(Place_Card) + (side & 1) * 0xd44 + slot * 0x90;
    uint32_t r = CALL(Card_Kind, (uint32_t)(GAME_VAR(uint16_t, base) & 0xfff));
    if ((r & 0xffff) == id
        && (GAME_VAR(uint8_t, base + 6) & 2) != 0
        && (GAME_VAR(uint8_t, base + 0x8c) & 0x22) == 0) {
        uint32_t v = GAME_VAR(uint32_t, base);
        uint32_t res = CALL(Card_IsProhibited, v & 0xfff, ((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2);
        if (res == 0) {
            return 1;
        }
    }
    return 0;
}
