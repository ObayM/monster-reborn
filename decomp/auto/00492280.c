#include "../decomp.h"

/* adjustor thunk: rebases `this` using the offset at [this-4] */
GAME_FN(0x492280, THISCALL, int32_t, sub_492280, (uint32_t self, uint32_t buf, uint32_t count)) {
    uint32_t adjusted = self - *(const uint32_t *)(self - 4u);
    return CALL_THIS(0x492290, adjusted, buf, count);
}
