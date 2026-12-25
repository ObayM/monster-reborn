#include "../decomp.h"

/* applies the sort order picked in the dialog to the main, side and fusion rows, then notifies the object at this->dialog */
GAME_FN(0x466d80, THISCALL, void, DeckTable_ApplySort, (uint32_t self)) {
    uint32_t dialog = *(uint32_t *)(self + 0xa4c);
    if (*(uint32_t *)(dialog + 0xc4) == 4) {
        uint32_t sort_order = *(uint32_t *)(dialog + 0x668);
        if (sort_order != 0xffffffffu) {
            uint32_t sort_mode = 4;
            switch (sort_order) {
            case 0: sort_mode = 1; break;
            case 1: sort_mode = 2; break;
            case 2: sort_mode = 3; break;
            case 3: break;
            case 4: sort_mode = 5; break;
            case 5: sort_mode = 6; break;
            default: sort_mode = self; break; /* out of range the original keeps the this pointer here */
            }
            for (int row = 0; row < 3; row++) {
                uint32_t *slot = (uint32_t *)(self + 0x100) + row;
                if (sort_mode != *slot) {
                    if (sort_mode == 1) {
                        CALL(DeckTable_SortList, self, row, 1, 0, -1, -1, -1, 1);
                    } else {
                        CALL(DeckTable_SortList, self, row, 7, 0, -1, -1, -1, 1);
                        CALL(DeckTable_SortList, self, row, 1, 0, -2, -1, -1, 0);
                        CALL(DeckTable_SortList, self, row, sort_mode, 0, 7, 0, 6, 0);
                    }
                    *slot = sort_mode;
                    CALL(DeckTable_ArrangeRow, self, row, 0, 1);
                }
            }
        }
        uint32_t vtbl = *(uint32_t *)(self + 0xa48);
        CALL_THIS(*(uint32_t *)(vtbl + 4), self + 0xa48);
    }
}
