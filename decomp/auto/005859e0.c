#include "../decomp.h"

/* looks up a 12-bit table entry for a field and triggers the corresponding game event/flag update */
GAME_FN(0x5859e0, CDECLCALL, uint16_t, sub_5859e0, (uint32_t base)) {
    if ((*(uint8_t *)(base + 4) & 4) != 0)
        return 0;

    uint32_t out = base;
    if (CALL(sub_583470, base, 0, &out) == 0)
        return 0;

    uint32_t lo = out & 0xff;
    uint32_t hi = (out >> 8) & 0xff;
    uint32_t idx = hi * 0x90 + (lo & 1) * 0xd44;

    uint8_t *tbl = (uint8_t *)Place_Card;
    uint32_t val = (uint32_t)(*(uint16_t *)(tbl + idx)) & 0xfff;
    if (val == 0)
        return 0;

    if ((tbl[idx + 6] & 2) != 0) {
        uint32_t r = CALL(Card_Type, val);
        if ((r & 0xffff) == 0x15)
            return 0;
        CALL(Place_DestroyBy, base, lo, hi);
        return 0;
    }

    CALL(sub_575160, lo, hi, 1);
    CALL(Event_ShowFlip, lo, val);
    CALL(Event_Post, (lo != 0) ? 0x80f1 : 0x00f1, 0xf, 0, 0);
    uint32_t r = CALL(Card_Type, val);
    if ((r & 0xffff) != 0x15) {
        CALL(Place_DestroyBy, base, lo, hi);
        return 0;
    }
    CALL(sub_575160, lo, hi, 0);
    return 0;
}
