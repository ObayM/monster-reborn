#include "../decomp.h"

/* applies a player-slot index mapping and updates three state slots, then notifies the object at this+0xa48 */
GAME_FN(0x466d80, THISCALL, void, DeckTable_ApplySort, (uint32_t self)) {
    uint32_t mgr = *(uint32_t *)(self + 0xa4c);
    if (*(uint32_t *)(mgr + 0xc4) == 4) {
        uint32_t v = *(uint32_t *)(mgr + 0x668);
        if (v != 0xffffffffu) {
            uint32_t idx = 4;
            switch (v) {
            case 0: idx = 1; break;
            case 1: idx = 2; break;
            case 2: idx = 3; break;
            case 3: break;
            case 4: idx = 5; break;
            case 5: idx = 6; break;
            default: idx = self; break; /* loads the uninitialized stack local (holds entry ecx = this) */
            }
            for (int i = 0; i < 3; i++) {
                uint32_t *slot = (uint32_t *)(self + 0x100) + i;
                if (idx != *slot) {
                    if (idx == 1) {
                        CALL(DeckTable_SortList, self, (uint32_t)i, 1u, 0u, 0xffffffffu, 0xffffffffu, 0xffffffffu, 1u);
                    } else {
                        CALL(DeckTable_SortList, self, (uint32_t)i, 7u, 0u, 0xffffffffu, 0xffffffffu, 0xffffffffu, 1u);
                        CALL(DeckTable_SortList, self, (uint32_t)i, 1u, 0u, 0xfffffffeu, 0xffffffffu, 0xffffffffu, 0u);
                        CALL(DeckTable_SortList, self, (uint32_t)i, idx, 0u, 7u, 0u, 6u, 0u);
                    }
                    *slot = idx;
                    CALL(DeckTable_ArrangeRow, self, (uint32_t)i, 0u, 1u);
                }
            }
        }
        uint32_t vtbl = *(uint32_t *)(self + 0xa48);
        CALL_THIS(*(uint32_t *)(vtbl + 4), self + 0xa48);
    }
}
