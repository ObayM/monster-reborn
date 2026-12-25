#include "../types/deck_table.h"

/* rebuild the deck from the editor's rows: every card of the main, side and fusion rows is added to the cleared deck */
GAME_FN(0x467240, THISCALL, uint32_t, DeckTable_StoreDeck, (DeckTable *self)) {
    CALL(Deck_Clear);
    uint32_t row = 0;
    do {
        uint8_t *row_cards = (uint8_t *)self + (row + 2) * 0x10;
        int32_t added = 0;
        uint32_t entry_offset = 0;
        for (;;) {
            uint32_t first = *(uint32_t *)(row_cards + 4);
            int32_t count;
            if (first == 0) {
                count = 0;
            } else {
                count = (int32_t)(*(uint32_t *)(row_cards + 8) - first) >> 4;
            }
            if (added >= count) break;
            if (row == 0) {
                uint32_t tile = *(uint32_t *)(*(uint32_t *)((uint8_t *)self + 0x24) + entry_offset + 4);
                CALL(Deck_AddCard, *(uint32_t *)(tile + 0x50));
            } else if (row == 1) {
                uint32_t tile = *(uint32_t *)(*(uint32_t *)((uint8_t *)self + 0x34) + entry_offset + 4);
                CALL(SideDeck_AddCard, *(uint32_t *)(tile + 0x50));
            } else if (row == 2) {
                uint32_t tile = *(uint32_t *)(*(uint32_t *)((uint8_t *)self + 0x44) + entry_offset + 4);
                CALL(FusionDeck_AddCard, *(uint32_t *)(tile + 0x50));
            }
            added++;
            entry_offset += 0x10;
        }
        row++;
    } while ((int32_t)row < 3);
    return 0;
}
