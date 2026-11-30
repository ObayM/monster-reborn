#include "../decomp.h"

/* tries slots from the current index in DAT_00a57800 until one is accepted, then emits an event and advances the index */
GAME_FN(0x5a7940, CDECLCALL, uint32_t, sub_5a7940_5a7940, (uint32_t p)) {
    while ((GAME_VAR(uint32_t, 0xa57800) & 0x7f00) <= 0x400) {
        uint32_t idx = (GAME_VAR(uint32_t, 0xa57800) >> 8) & 0x7f;
        uint32_t base = 0xa55d74 + idx * 0x90 + (p & 1) * 0xd44;
        uint32_t v = GAME_VAR(uint32_t, base) & 0xfff;
        uint32_t r = CALL_CDECL(0x569790, p, idx, 0x2db);
        if (r != 0) {
            uint32_t e = GAME_VAR(uint32_t, base);
            uint32_t a1 = (((idx & 0x1f) | (p << 15) | 0x20) << 16) | (v & 0xffff);
            uint32_t a2 = ((e >> 12) & 1) + ((e >> 24) & 0x7f) * 2;
            CALL_CDECL(0x5ba490, a1, a2, 0);
            {
                uint32_t s = GAME_VAR(uint32_t, 0xa57800);
                uint32_t d = ((((s & 0xff00) + 0x100) ^ s) & 0x7f00);
                GAME_VAR(uint16_t, 0xa57800) ^= (uint16_t)d;
            }
            return 0;
        }
        {
            uint32_t s = GAME_VAR(uint32_t, 0xa57800);
            uint32_t d = ((((s & 0xff00) + 0x100) ^ s) & 0x7f00);
            GAME_VAR(uint16_t, 0xa57800) ^= (uint16_t)d;
        }
    }
    return 1;
}
