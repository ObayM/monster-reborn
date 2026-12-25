#include "../decomp.h"

/* checks a card/unit state table entry and card id; returns 1 when valid */
GAME_FN(0x57b730, CDECLCALL, uint32_t, sub_57b730, (uint32_t param_1, uint32_t param_2)) {
    uint32_t hi = (param_2 >> 8) & 0xff;
    uint32_t lo = param_2 & 0xff;
    uint32_t sel = (uint32_t)*(uint8_t *)(param_1 + 2) & 1;
    uint32_t idx;
    uint32_t id;

    if (CALL(Place_CanTribute, sel, lo, hi) == 0)
        return 0;

    idx = hi * 0x90 + (lo & 1) * 0xd44;
    if ((*(uint8_t *)(Place_Flags + idx) & 2) == 0)
        return 0;

    id = CALL(Card_Kind, (uint32_t)*(uint16_t *)(Place_Card + idx) & 0xfff) & 0xffff;
    if (id != 0x39 && id != 0x76d)
        return 0;
    return 1;
}
