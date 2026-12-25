#include "../decomp.h"

/* calls DeckTable_CountCard, then DeckTable_AddToList if the third argument is positive or DeckTable_TakeFromList if it is negative */
GAME_FN(0x4648e0, THISCALL, void, DeckTable_ChangeCount, (uint32_t self, uint32_t a, uint32_t b, int32_t c)) {
    CALL(DeckTable_CountCard, self, a, b, c);
    if (c > 0) {
        CALL(DeckTable_AddToList, self, b, a, 1);
        return;
    }
    if (c < 0) {
        CALL(DeckTable_TakeFromList, self, b, a, 1);
    }
}
