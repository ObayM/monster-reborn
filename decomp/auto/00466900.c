#include "../decomp.h"

/* initializes three entries by calling DeckTable_ArrangeRow */
GAME_FN(0x466900, THISCALL, void, DeckTable_LayoutDeckRows, (uint32_t self)) {
    int i = 0;
    do {
        CALL(DeckTable_ArrangeRow, self, i, 0, 0);
        i = i + 1;
    } while (i < 3);
}
