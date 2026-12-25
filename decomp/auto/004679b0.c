#include "../types/deck_table.h"

/* checks whether a row can take count more cards under the limit for the current mode */
GAME_FN(0x4679b0, THISCALL, uint8_t, DeckTable_HasRoom, (DeckTable *self, int32_t row, int32_t count)) {
    if (row == -1) {
        return 0;
    }
    if (row == DECK_ROW_TRUNK) {
        return 1;
    }
    uint8_t *bytes = (uint8_t *)self;
    uint32_t off = ((uint32_t)(row + 2)) << 4;
    uint32_t begin = FIELD(uint32_t, bytes + off, 4);
    int32_t in_row;
    if (begin == 0) {
        in_row = 0;
    } else {
        in_row = (int32_t)(FIELD(uint32_t, bytes + off, 8) - begin) >> 4;
    }
    uint32_t mode = self->mode;
    uint32_t index = mode + ((uint32_t)row + mode * 2);
    uint32_t total = (uint32_t)in_row + (uint32_t)count;
    uint32_t fits = (uint32_t)((int32_t)total <= DeckTable_RowLimits[index]);
    return (total & ~0xffu) | fits;
}
