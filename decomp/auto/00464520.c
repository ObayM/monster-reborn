#include "../types/deck_table.h"

/* a "new" badge beside the trunk list: where it sits and which line it belongs to */
struct NewBadge {
    uint8_t unknown_00[0xd4];   /* 0x00 */
    int32_t x;                  /* 0xd4 */
    int32_t y;                  /* 0xd8 */
    uint32_t line;              /* 0xdc */
};

/* moves each of the 10 "new" badges to its place beside the trunk list */
GAME_FN(0x464520, THISCALL, void, DeckTable_PlaceNewBadges, (uint32_t self)) {
    DeckTable *table = (DeckTable *)self;
    for (int32_t i = 0; i < 10; i++) {
        SharedRef *entry = &((SharedRef *)table->badges.first)[i];
        struct NewBadge *badge = (struct NewBadge *)entry->obj;
        if (badge != NULL) {
            int32_t list_x = DeckTable_ListOriginX;
            int32_t grid_y = DeckTable_OriginY;
            int32_t slide_x = TrunkPanel_SlideX;
            badge->y = grid_y + 0xf + badge->line * 0x37;
            badge->x = list_x - 3 + slide_x;
        }
    }
}
