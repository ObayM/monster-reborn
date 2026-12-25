#include "../types/card_view.h"

/* Like Field_AnyMoving but skips the four piles of each side. */
GAME_FN(0x41d0c0, THISCALL, uint32_t, CardViews_AnyCardMoving, (uint8_t *self)) {
    for (int side = 0; side < 2; side++) {
        SideViews *views = (SideViews *)self;

        for (int slot = 0; slot < 16; slot++) {
            CardView *view = views->table[slot].obj;
            if (view) {
                uint32_t fn = view->vtbl + 4;
                if ((uint8_t)CALL_THIS(GAME_VAR(uint32_t, fn), view) != 0)
                    return 1;
            }
        }

        for (int slot = 16; slot < 21; slot++) {
            CardView *view = views->table[slot].obj;
            if (view) {
                uint32_t fn = view->vtbl + 4;
                if ((uint8_t)CALL_THIS(GAME_VAR(uint32_t, fn), view) != 0)
                    return 1;
            }
        }

        int32_t index;
        if (views->hand.first == NULL)
            index = 0;
        else
            index = (int32_t)(views->hand.last - views->hand.first) >> 4;
        index = index - 1;
        int32_t offset = index * 0x10;
        while (index >= 0) {
            SharedRef *ref = (SharedRef *)(views->hand.first + offset);
            CardView *card = ref->obj;
            uint32_t fn = card->vtbl + 4;
            if ((uint8_t)CALL_THIS(GAME_VAR(uint32_t, fn), card) != 0)
                return 1;
            index--;
            offset -= 0x10;
        }

        self += 0x460;
    }
    return 0;
}
