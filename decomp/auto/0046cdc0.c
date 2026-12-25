#include "../types/trunk_panel.h"

/* the count of 16 byte entries between two pointers of the table's list, as a sign extending shift */
static int32_t EntryCount(uint32_t last, uint32_t first) {
    uint32_t diff = last - first;
    if (diff & 0x80000000u) {
        return (int32_t)((diff >> 4) | 0xF0000000u);
    }
    return (int32_t)(diff >> 4);
}

/* scrolls the trunk table to its selected entry and refreshes the panel's pointed card */
GAME_FN(0x46cdc0, THISCALL, void, TrunkPanel_ScrollToSelection, (TrunkPanel *self, uint32_t flag)) {
    uint8_t *table = (uint8_t *)(uint32_t)self->table;

    if (FIELD(uint32_t, table, 0x54) == 0) {
        return;
    }
    if ((FIELD(uint32_t, table, 0x58) - FIELD(uint32_t, table, 0x54) & 0xfffffff0u) == 0) {
        return;
    }

    if ((flag & 0xffu) != 0) {
        uint32_t target = FIELD(uint32_t, table, 0x1a4);
        uint32_t found = 0;
        int32_t i = 0;
        uint32_t offset = 0;

        for (;;) {
            int32_t count;
            uint32_t start;

            table = (uint8_t *)(uint32_t)self->table;
            start = FIELD(uint32_t, table, 0xe4);
            if (start == 0) {
                count = 0;
            } else {
                count = EntryCount(FIELD(uint32_t, table, 0xe8), start);
            }

            if (i >= count) {
                break;
            }

            uint32_t array = FIELD(uint32_t, table, 0xe4);
            uint32_t entry = FIELD(uint32_t, (uint8_t *)(uint32_t)array, offset + 4);

            if (FIELD(uint32_t, (uint8_t *)(uint32_t)entry, 0) == target) {
                FIELD(uint32_t, table, 0x1a0) = (uint32_t)i;
                FIELD(uint32_t, table, 0x1a8) = 3;
                found = 1;
            }

            i++;
            offset += 0x10;
        }

        if (!found) {
            table = (uint8_t *)(uint32_t)self->table;
            FIELD(uint32_t, table, 0x1a8) = 0xffffffffu;
            FIELD(uint32_t, table, 0x1a0) = 0xffffffffu;
        }
    }

    if (DeckTable_PointedTile != NULL) {
        if (FIELD(uint32_t, DeckTable_PointedTile, 0x18) == 3) {
            CALL(TrunkPanel_UpdatePointedCard, self);
        }
        return;
    }

    table = (uint8_t *)(uint32_t)self->table;
    if (FIELD(uint32_t, table, 0x1a0) == 0xffffffffu) {
        return;
    }
    CALL(TrunkPanel_UpdatePointedCard, self);
}
