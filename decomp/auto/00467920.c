#include "../types/deck_table.h"

/* 1 if a card may move between these rows: fusion cards only into fusion or trunk, and the copy limit must hold */
GAME_FN(0x467920, THISCALL, uint32_t, DeckTable_CanMoveCard, (void *self, uint32_t card, uint32_t from_row, uint32_t to_row)) {
    if (from_row == to_row) {
        return from_row & 0xffffff00u;
    }

    if (to_row != DECK_ROW_TRUNK) {
        if ((CALL_THIS(AT_DeckTable_IsDeckRow, self, from_row) & 0xffu) == 0 ||
            (CALL_THIS(AT_DeckTable_IsDeckRow, self, to_row) & 0xffu) == 0) {
            if (CALL(DeckTable_IsUnderCopyLimit, self, card) == 0) {
                return 0;
            }
        }
    }

    uint32_t frame = (CALL(Card_Frame, card) & 0xffffu) - 2u;

    if (frame == 0) {
        if (to_row != DECK_ROW_FUSION && to_row != DECK_ROW_TRUNK) {
            return 0;
        }
    } else if (to_row == DECK_ROW_FUSION) {
        return frame & 0xffffff00u;
    }

    return (frame & 0xffffff00u) | 1u;
}
