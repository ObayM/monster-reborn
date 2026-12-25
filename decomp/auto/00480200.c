#include "../decomp.h"

/* calls vtable slot 0x38 of the object at +4 with two stack output slots, then divides the first slot by the int at +8 */
GAME_FN(0x480200, THISCALL, int32_t, NumberFont_GetDigitWidth, (uint8_t *self)) {
    int32_t out[2] = { 0, 0 };
    uint8_t *obj = FIELD(uint8_t *, self, 4);
    uint32_t *vtbl = FIELD(uint32_t *, obj, 0);

    CALL_THIS(vtbl[0x38 / 4], obj, &out[0], &out[1]);
    return out[0] / FIELD(int32_t, self, 8);
}
