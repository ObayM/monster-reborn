#include "../types/field_view.h"

/* Sets each of the ten 3-bit zone fields to nonzero/zero according to the matching bit of the mask */
GAME_FN(0x4497d0, THISCALL, void, FieldView_SetBlockedMask, (FieldView *self, int32_t mask)) {
    for (uint32_t zone = 0; zone < 10; zone++) {
        uint32_t shift = zone * 3;
        uint32_t blocked = self->blocked;
        uint32_t wanted = (mask >> zone) & 1;
        uint32_t is_set = ((blocked >> shift) & 7) != 0;
        if (is_set != wanted) {
            if (wanted)
                self->blocked = blocked | (1u << shift);
            else
                self->blocked = blocked & ~(7u << shift);
        }
    }
}
