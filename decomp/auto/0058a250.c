#include "../decomp.h"

/* returns 0 (16-bit); if the tag matches the animation table entry, updates flags and posts event 0x3c */
GAME_FN(0x58a250, CDECLCALL, uint16_t, sub_58a250, (uint16_t *param_1)) {
    if ((*((uint8_t *)param_1 + 4) & 4) == 0) {
        uint32_t w = param_1[1];
        uint32_t side = w & 1;
        uint32_t slot = (w >> 1) & 0x1f;
        uint32_t entry = *(uint32_t *)(uintptr_t)(Place_Card + slot * 0x90u + side * 0xd44u);
        if ((entry & 0xfffu) == (uint32_t)param_1[0]) {
            uint32_t r = CALL(Flags_CheckAndUpdate, side, slot, 1, 0);
            uint32_t w2 = param_1[1];
            uint32_t val = (r & 0xffff0000u) | 0xf1u | ((w2 & 1u) << 15);
            CALL(Event_Post_5b9170, val, 0x3c, 0, 0);
        }
    }
    return 0;
}
