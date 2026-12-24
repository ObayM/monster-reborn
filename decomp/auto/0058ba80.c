#include "../decomp.h"

/* Validates flags/device byte, looks up and rebinds an index entry, then advances the state word at +4 */
GAME_FN(0x58ba80, CDECLCALL, uint32_t, sub_58ba80, (uint8_t *p)) {
    uint16_t flags = *(uint16_t *)(p + 4);
    if ((flags & 4) != 0)
        return 0;
    if (GAME_VAR(uint8_t, 0xa55c8a) != 0x80)
        return 0;
    if ((flags & 0xe000) == 0)
        return 0;

    {
        uint32_t idx = (uint32_t)flags >> 13;
        uint32_t w = *(uint16_t *)(p + 4 + idx * 2);
        int32_t v = (int32_t)CALL_CDECL(0x568ad0, (uint32_t)(p[2] & 1), w);
        if (v >= 0) {
            uint32_t r = CALL_CDECL(0x5700f0, (uint32_t)(p[2] & 1), 0xe, (uint32_t)v);
            CALL_CDECL(0x575d50, (uint32_t)(uintptr_t)p, (uint32_t)(p[2] & 1), r);
        }
    }
    {
        uint32_t f = *(uint16_t *)(p + 4);
        *(uint16_t *)(p + 4) = (uint16_t)(((f & 0xe000) - 1) ^ (~f & 0x1fff));
    }
    return 0x80;
}
