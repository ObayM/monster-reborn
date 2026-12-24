#include "../decomp.h"

/* validates a table entry, invokes a parsing callback, then performs a secondary table lookup and dispatch */
GAME_FN(0x5899a0, CDECLCALL, uint32_t, sub_5899a0, (uint8_t *base))
{
    uint32_t w2 = FIELD(uint16_t, base, 2);
    uint32_t field = (w2 >> 1) & 0x1fu;
    uint32_t bit = w2 & 1u;
    uint32_t idx = field * 144u + bit * 3396u;

    if ((uint16_t)(GAME_VAR(uint32_t, 0xa55d74u + idx) & 0xfffu) != FIELD(uint16_t, base, 0))
        return 0;

    uint8_t *argslot = (uint8_t *)guest_frame() + 8;
    if (CALL_CDECL(0x583470u, base, 0, argslot) == 0)
        return 0;

    w2 = FIELD(uint16_t, base, 2);
    uint32_t newval = FIELD(uint32_t, argslot, 0);
    uint32_t low = newval & 0xffu;
    uint32_t high = (newval >> 8) & 0xffu;
    uint32_t bit2 = w2 & 1u;

    if (low == bit2)
        goto fail;

    uint32_t idx2 = high * 144u + (low & 1u) * 3396u;
    if ((GAME_VAR(uint32_t, 0xa55d74u + idx2) & 0xfffu) == 0 ||
        (GAME_VAR(uint8_t, 0xa55d7a + idx2) & 2u) == 0)
        goto fail;

    uint32_t arg2 = (((w2 >> 1) & 0x1fu) << 8) | (w2 & 1u);
    uint32_t arg3 = newval & 0xffffu;
    uint32_t result = CALL_CDECL(0x574990u, bit2, arg2, arg3);
    return result & 0xffff0000u;

fail:
    FIELD(uint8_t, base, 4) |= 8;
    return 0;
}
