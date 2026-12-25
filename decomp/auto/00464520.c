#include "../decomp.h"

/* repositions each of 10 child objects (stride 0x10 in the table at this+0xa6c) from their index and global offsets */
GAME_FN(0x464520, THISCALL, void, DeckTable_PlaceNewBadges, (uint32_t self)) {
    int32_t off;
    for (off = 0; off < 0xa0; off += 0x10) {
        uint32_t tbl = FIELD(uint32_t, self, 0xa6c);
        uint32_t obj = FIELD(uint32_t, tbl + off, 4);
        if (obj != 0) {
            uint32_t d = FIELD(uint32_t, obj, 0xdc);
            uint32_t g694 = GAME_VAR(uint32_t, 0x5db694);
            uint32_t g3a8 = GAME_VAR(uint32_t, ADDR(TrunkPanel_SlideX));
            uint32_t g690 = GAME_VAR(uint32_t, 0x5db690);
            FIELD(uint32_t, obj, 0xd8) = d * 0x37 + 0xf + g694;
            FIELD(uint32_t, obj, 0xd4) = g3a8 + g690 - 3;
        }
    }
}
