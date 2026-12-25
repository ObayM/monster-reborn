#include "../decomp.h"

/* advances a cursor: bumps a pointer by 8 unless two bounds match, always increments a counter */
GAME_FN(0x449830, THISCALL, uint32_t, FieldView_Update, (uint8_t *self)) {
    uint32_t a = FIELD(uint32_t, self, 0x18);
    if (a != FIELD(uint32_t, self, 0x1c)) {
        FIELD(uint32_t, self, 0x10) += 8;
    }
    FIELD(uint32_t, self, 0x14) += 1;
    return a;
}
