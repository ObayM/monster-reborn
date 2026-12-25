#include "../decomp.h"

/* moves each of the 10 "new" badges to its place beside the trunk list */
GAME_FN(0x464520, THISCALL, void, DeckTable_PlaceNewBadges, (uint32_t self)) {
    int32_t off;
    for (off = 0; off < 0xa0; off += 0x10) {
        uint32_t tbl = FIELD(uint32_t, self, 0xa6c);
        uint32_t badge = FIELD(uint32_t, tbl + off, 4);
        if (badge != 0) {
            uint32_t index = FIELD(uint32_t, badge, 0xdc);
            uint32_t base_x = GAME_VAR(uint32_t, ADDR(DeckTable_OriginY));
            uint32_t slide_x = TrunkPanel_SlideX;
            uint32_t base_y = GAME_VAR(uint32_t, ADDR(DeckTable_ListOriginX));
            FIELD(uint32_t, badge, 0xd8) = index * 0x37 + 0xf + base_x;
            FIELD(uint32_t, badge, 0xd4) = slide_x + base_y - 3;
        }
    }
}
