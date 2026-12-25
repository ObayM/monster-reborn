#include "../decomp.h"

/* removes one tile from a row: counts its card down, closes the gap and pops the row's last slot */
GAME_FN(0x464be0, THISCALL, uint32_t, DeckTable_RemoveTile, (uint32_t self, uint32_t tile, int32_t row)) {
    uint32_t card = *(uint32_t *)(*(uint32_t *)(tile + 4) + 0x50);
    CALL(DeckTable_ChangeCount, self, card, (uint32_t)row, 0xffffffffu);

    /* (row + 2) * 0x10 lands on self->rows[row] */
    uint32_t row_vector = (((uint32_t)row + 2) << 4) + self;
    uint32_t end = *(uint32_t *)(row_vector + 8);

    if (tile + 0x10u != end) {
        uint32_t cursor = tile + 0x1cu;
        do {
            uint32_t dst = cursor - 0x1cu;
            uint32_t src = cursor - 0xcu;
            CALL_THIS(*(uint32_t *)(*(uint32_t *)dst + 4), dst);
            if (*(uint32_t *)(src + 8) != 0) {
                *(uint32_t *)(dst + 8) = src;
                *(uint32_t *)(dst + 0xc) = *(uint32_t *)(src + 0xc);
                *(uint32_t *)(*(uint32_t *)(src + 0xc) + 8) = dst;
                *(uint32_t *)(src + 0xc) = dst;
            }
            *(uint32_t *)(dst + 4) = *(uint32_t *)(src + 4);
            cursor += 0x10u;
        } while (cursor - 0xcu != end);
    }

    uint32_t last = *(uint32_t *)(row_vector + 8) - 0x10u;
    CALL_THIS(*(uint32_t *)*(uint32_t *)last, last, 0);

    uint32_t new_end = *(uint32_t *)(row_vector + 8);
    new_end -= 0x10u;
    *(uint32_t *)(row_vector + 8) = new_end;
    return new_end;
}
