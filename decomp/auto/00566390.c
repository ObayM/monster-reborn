#include "../decomp.h"

/* clears 0x58 vectors of 8-byte entries (byte flag, pointer): releases each flagged entry, then resets end = begin */
GAME_FN(0x566390, THISCALL, void, KeyBindings_Clear, (uint32_t self)) {
    uint32_t p = self + 0x50;
    int32_t n = 0x58;
    do {
        uint32_t begin = FIELD(uint32_t, p, -4);
        uint32_t end = FIELD(uint32_t, p, 0);
        uint32_t cur;
        for (cur = begin; cur != end; cur += 8) {
            if (FIELD(uint8_t, cur, 0) != 0) {
                CALL(Mem_Free, FIELD(uint32_t, cur, 4));
            }
        }
        FIELD(uint32_t, p, 0) = begin;
        p += 0x10;
        n--;
    } while (n != 0);
}
