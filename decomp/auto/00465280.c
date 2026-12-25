#include "../types/deck_table.h"

/* counts the tiles being picked up in the main, side and fusion rows: one counts when its card kind (tile field 0x44) is set */
GAME_FN(0x465280, THISCALL, int32_t, DeckTable_CountPicked, (DeckTable *self)) {
    int32_t count = 0;
    Vector *rows = self->rows;
    int32_t left = 3;
    do {
        SharedRef *cards = (SharedRef *)rows->first;
        int32_t i = 0;
        uint32_t offset = 0;
        for (;;) {
            int32_t size = cards ? (int32_t)(rows->last - (uint8_t *)cards) >> 4 : 0;
            if (i >= size) break;
            uint32_t tile = FIELD(uint32_t, (uint8_t *)cards + offset, 4);
            if (FIELD(uint32_t, tile, 0x44) != 0) {
                count++;
            }
            i++;
            offset += 0x10;
        }
        rows++;
        left--;
    } while (left != 0);
    return count;
}
