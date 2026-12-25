#include "../types/deck_table.h"

/* stands the main, side and fusion rows back up */
GAME_FN(0x466900, THISCALL, void, DeckTable_LayoutDeckRows, (DeckTable *self)) {
    for (int32_t row = 0; row < 3; row++)
        CALL(DeckTable_ArrangeRow, self, row, 0, 0);
}
