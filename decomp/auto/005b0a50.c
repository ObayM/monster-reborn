#include "../decomp.h"

/* per-player slot update loop: clears slot masks/flags from an event stream, returns summed counter */
GAME_FN(0x5b0a50, CDECLCALL, int32_t, sub_5b0a50, (uint32_t param_1)) {
    uint32_t p = param_1 & 1;
    uint32_t base = p * 0xd44;
    int32_t total = 0;

    GAME_VAR(uint16_t, 0xa579aa) = GAME_VAR(uint16_t, 0xa579aa) & 0xffc0;
    FIELD(uint16_t, 0xa55d70, base) = 0;
    if (CALL_CDECL(0x5a0dd0, param_1) == 0)
        return 0;
    if (CALL_CDECL(0x5b0b90, param_1) == 0)
        return 0;
    do {
        uint32_t flags = GAME_VAR(uint32_t, 0xa579a6);
        uint32_t w = GAME_VAR(uint16_t, 0xa579a6);
        uint32_t slot = (w >> 4) & 7;
        FIELD(uint16_t, 0xa55d70, base) = (uint16_t)(FIELD(uint16_t, 0xa55d70, base) | (uint16_t)(1u << (slot & 31)));
        if (flags & 0x400) {
            uint32_t off = 0xa55d74 + slot * 0x90 + base;
            GAME_VAR(uint32_t, off) = GAME_VAR(uint32_t, off) & 0xfffff000;
            {
                uint8_t cl = GAME_VAR(uint8_t, 0xa579aa);
                uint8_t dl = (uint8_t)((uint8_t)(cl + 1) ^ cl);
                GAME_VAR(uint16_t, 0xa579aa) = GAME_VAR(uint16_t, 0xa579aa) ^ (uint16_t)(dl & 7);
            }
        }
        if (flags & 0x800) {
            uint32_t s2 = (w >> 7) & 7;
            uint32_t q = (0xffffffffu - param_1) & 1;
            uint32_t off = 0xa55d74 + s2 * 0x90 + q * 0xd44;
            GAME_VAR(uint32_t, off) = GAME_VAR(uint32_t, off) & 0xfffff000;
            {
                uint8_t al = GAME_VAR(uint8_t, 0xa579aa);
                uint8_t dl = (uint8_t)(((al & 0xf8) + 8) ^ al);
                GAME_VAR(uint16_t, 0xa579aa) = GAME_VAR(uint16_t, 0xa579aa) ^ (uint16_t)(dl & 0x38);
            }
        }
        total += (int32_t)GAME_VAR(int16_t, 0xa579a8);
    } while (CALL_CDECL(0x5b0b90, param_1) != 0);
    return total;
}
