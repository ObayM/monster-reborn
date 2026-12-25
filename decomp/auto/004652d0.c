#include "../decomp.h"

/* resets battle state: clears globals/flags and zeroes field 0x44 of each object in three element lists */
GAME_FN(0x4652d0, THISCALL, void, DeckTable_ClearPicked, (uint32_t this_)) {
    uint32_t p;
    int i;
    DeckTable_SelectedTile = 0;
    FIELD(uint32_t, this_, 0xbf4) = 0;
    FIELD(uint8_t, this_, 0x208) = 0;
    FIELD(uint32_t, this_, 0x1a8) = 0xffffffff;
    FIELD(uint32_t, this_, 0x1a0) = 0xffffffff;
    p = this_ + 0x20;
    for (i = 0; i < 3; i++) {
        int32_t idx = 0;
        for (;;) {
            int32_t cnt;
            uint32_t begin = FIELD(uint32_t, p, 4);
            if (begin == 0) {
                cnt = 0;
            } else {
                cnt = ((int32_t)(FIELD(uint32_t, p, 8) - begin)) >> 4;
            }
            if (idx >= cnt) break;
            {
                uint32_t b = FIELD(uint32_t, p, 4);
                uint32_t obj = FIELD(uint32_t, b, idx * 0x10 + 4);
                idx++;
                FIELD(uint32_t, obj, 0x44) = 0;
            }
        }
        p += 0x10;
    }
}
