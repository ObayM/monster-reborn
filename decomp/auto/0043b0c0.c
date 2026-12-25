#include "../types/duel_list.h"

/* returns 1 if none of the five slot checks reports active, otherwise 0 */
GAME_FN(0x43b0c0, FASTCALL, uint8_t, DuelList_IsIdle, (void *self, uint32_t ctx)) {
    DuelList *list = (DuelList *)self;
    for (int i = 0; i < 5; ++i) {
        void *card = list->slots[i].obj;
        if (card != NULL) {
            uint32_t vtbl = FIELD(uint32_t, card, 0x00);
            uint32_t fn = FIELD(uint32_t, (void *)vtbl, 0x04);
            if ((uint8_t)CALL_FAST(fn, card, ctx) != 0)
                return 0;
        }
    }
    return 1;
}
