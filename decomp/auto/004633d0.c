#include "../decomp.h"

/* clears slot state for index param_2 via helper DeckTable_SortListSimple */
GAME_FN(0x4633d0, THISCALL, void, DeckTable_ResetSort, (uint32_t self, int32_t idx)) {
    if (idx != 3) {
        CALL(DeckTable_SortListSimple, self, idx, 7, 0, 0);
        CALL(DeckTable_SortListSimple, self, idx, 2, 0, 1);
        FIELD(uint32_t, self, 0x100 + idx * 4) = 0;
        return;
    }
    CALL(DeckTable_SortListSimple, self, 3, 1, 0, 0);
}
