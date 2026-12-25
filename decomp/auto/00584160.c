#include "../decomp.h"

/* processes a packed value from sub_583470 via a table lookup, driving game calls; always returns 0 */
GAME_FN(0x584160, CDECLCALL, uint16_t, sub_584160, (uint8_t *base)) {
    if ((FIELD(uint8_t, base, 4) & 4) != 0)
        return 0;

    uint32_t out = (uint32_t)base;
    if (CALL(sub_583470, base, 0, &out) == 0)
        return 0;

    uint32_t low = out & 0xff;
    uint32_t high = (out >> 8) & 0xff;
    uint32_t idx = high * 0x90u + (low & 1u) * 0xd44u;

    uint32_t val = (uint32_t)*(uint16_t *)(Place_Card + idx) & 0xfffu;
    if (val == 0)
        return 0;

    if ((*(uint8_t *)(Place_Flags + idx) & 2) != 0) {
        uint32_t r = CALL(Card_Type, val);
        if ((uint16_t)r != 0x15)
            return 0;
        CALL(Place_DestroyBy, base, low, high);
        return 0;
    }

    CALL(sub_575160, low, high, 1);
    CALL(Event_ShowFlip, low, val);
    CALL(Event_Post, low != 0 ? 0x80f1u : 0xf1u, 0xf, 0, 0);

    uint32_t r = CALL(Card_Type, val);
    if ((uint16_t)r == 0x15 && (FIELD(uint8_t, base, 4) & 0x10) == 0) {
        CALL(Place_DestroyBy, base, low, high);
        return 0;
    }
    CALL(sub_575160, low, high, 0);
    return 0;
}
