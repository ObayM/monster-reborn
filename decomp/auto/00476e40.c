#include "../decomp.h"

/* recomputes an index from two stored values (abs(v)-1) for two widgets */
GAME_FN(0x476e40, THISCALL, uint32_t, sub_476e40, (uint8_t *self)) {
    int32_t v;
    int32_t d;

    v = FIELD(int32_t, self, 0x9c);
    d = v >> 31;
    CALL(Widget_SetIndex, self + 0x230, ((v ^ d) - d) - 1);

    v = FIELD(int32_t, self, 0xa0);
    d = v >> 31;
    return CALL(Widget_SetIndex, self + 0x308, ((v ^ d) - d) - 1);
}
